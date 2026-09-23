// Modified by Hush-Lee @ 2026-09-11
// 改动点：
//   1. 头部结束时解析并记录 Content-Length（原来只是无脑置 kGotAll）；
//   2. kExpectBody 分支补上 hasMore=false，消除死循环隐患；
//   3. 关键分支补注释。请求体依然不解析（定位是验证网络库，不是完整 HTTP 实现）。
#include <Buffer.hpp>
#include <http/HttpContext.hpp>
#include <algorithm>
#include <cstdlib>
#include <cerrno>
#include <string>

// [Hush-Lee] 请求行形如：GET /index.html?a=1 HTTP/1.1
// begin ~ end 是 Buffer 中不含 CRLF 的一整行。
bool HttpContext::processRequestLine(const char* begin,const char* end){
	bool succeed=false;
	const char * start = begin;
	// [读码思考] 用单个 ' ' 切请求行：连续空格、Tab 分隔、或绝对 URI
	// （GET http://host/p?q=1 HTTP/1.1）各会解析出什么？
	// 这和 RFC 9112 对 request-target 的几种合法形式差在哪里？
	const char * space = std::find(start,end,' ');
	if(space != end && request_.setMethod(start,space)){//the first char to space is Http method:put、get、post、、、etc
		start = space + 1;
		space = std::find(start,end,' ');
		if(space != end){
			const char * question = std::find(start,space,'?');
			if(question != space){//if the path contain '?' ,path is the string before '?',the others are query
				request_.setPath(start,question);
				// [读码思考] question 指向 '?' 本身，从它开始截取会让 query_ 多存一个 '?' 吗？
				// 若业务层按「query 不含 ?」的惯例解析 key=value，这里是否埋了一颗雷？
				request_.setQuery(question,space);
			}else{
				request_.setPath(start,space);
			}
			start = space+1;
			// [Hush-Lee] "HTTP/1." 是 7 个字符，再加一位版本号正好 8 个，
			// 所以这里先卡死长度、再比对前缀，最后单独判版本位是 '1' 还是 '0'。
			// 注意 end 指向的是行尾 CRLF 的 '\r'，所以版本号那一位是 *(end-1)。
			succeed=end - start==8 && std::equal(start,end - 1,"HTTP/1.");//pharse Http contract
			if(succeed){
				if(*(end -1)=='1'){
					request_.setVersion(HttpRequest::kHttp11);
				}else if(*(end - 1)=='0'){
					request_.setVersion(HttpRequest::kHttp10);
				}else{
					succeed=false;
				}
			}
		}
	}
	return succeed;
}


// [Hush-Lee] 从已解析的头部里取出 Content-Length，结果放进 contentLength_。
// 返回 false 表示这个值非法（不是纯十进制数字 / 为负 / 溢出），调用方按坏请求处理。
bool HttpContext::resolveContentLength(){
	request_.setContentLength(0);
	const std::string value = request_.getHeaders("Content-Length");
	if(value.empty()){
		return true;	// 没有这个头部，按"无请求体"处理
	}
	// 必须是纯数字，"12abc" 这种一律不认（防止 strtoll 悄悄截断）
	if(value.find_first_not_of("0123456789") != std::string::npos){
		return false;
	}
	errno=0;
	char* end=nullptr;
	const long long n = std::strtoll(value.c_str(),&end,10);
	if(errno==ERANGE || n<0){
		return false;
	}
	request_.setContentLength(static_cast<size_t>(n));
	return true;
}


bool HttpContext::parseRequest(Buffer*buf,Timestamp receiveTime){
	// [读码思考] 半包时（findCRLF 返回空）函数照样返回 true，只是 state 保持不变、数据留在 buf。
	// 「解析出错」与「还没收全」在返回值上无法区分——上层究竟靠哪个信号决定继续等还是回 400？
	// 如果把返回值改成三态（ok / error / need_more），HttpServer::onMessage 要怎么改？
	bool ok = true;
	bool hasMore = true;
	while(hasMore){
		if (state_ == kExpectRequestLine){
			const char* crlf = buf->findCRLF();
			if (crlf){
				ok = processRequestLine(buf->peek(), crlf);
				if (ok){
					request_.setReceiveTime(receiveTime);
					buf->retrieveUntil(crlf + 2);
					state_ = kExpectHeaders;
				}else{
					hasMore = false;
				}
			}else{
				hasMore = false;
			}
		}else if (state_ == kExpectHeaders){
			const char* crlf = buf->findCRLF();
			if (crlf){
				const char* colon = std::find(buf->peek(), crlf, ':');
				if (colon != crlf){
					request_.addHeader(buf->peek(), colon, crlf);
			}else{
				// empty line, end of header
				// [Hush-Lee] 头部到此结束。原来这里只是无脑置 kGotAll，
				// 现在先把 Content-Length 解析出来记下，交给上层决定怎么处理。
				if (!resolveContentLength()){
					// Content-Length 不是合法的十进制数 -> 坏请求
					ok = false;
				}else{
					// [Hush-Lee] 即便声明了请求体，这里也照样置 kGotAll。
					// 本库不读 body，那些字节就留在 inputBuffer 里不动，
					// HttpServer 会据此回 405/413 并关闭连接，
					// 所以不会出现"为了等 body 而让 buffer 无限增长"的情况。
					//
					// 注意这里有个强约束：带请求体的请求，上层【必须】关闭连接。
					// 否则 onMessage 里 context->reset() 之后，残留的 body 字节
					// 会被当成下一条请求的请求行去解析，必然解析失败（400）。
					// 换句话说：本库不支持 keep-alive + 请求体，也不支持 pipeline。
					// [读码思考] 头部一结束就 kGotAll，body 与「同一 TCP 分片里的下一个请求」
					// 都原样留在 inputBuffer：reset() 之后这些字节会被当成什么解析？
					// 为什么当前架构只能靠「拒绝并关闭连接」兜底，而不能只 retrieve 掉 body 字节？
					state_ = kGotAll;
				}
				hasMore = false;
			}
			buf->retrieveUntil(crlf + 2);
		}else{
			hasMore = false;
		}
	}else if (state_ == kExpectBody){
		// [读码思考] while 里只有 requestLine / headers / body 三个分支，
		// kGotAll 没有任何分支会把 hasMore 置 false。
		// 若调用方在 state_==kGotAll 时忘了 reset() 就再次进入 parseRequest，这个 while 会怎样退出？
		// 这个不变量目前靠 HttpServer::onMessage 的哪个动作在维持？
		// [Hush-Lee] 目前永远不会进来 —— 没有任何地方会把 state_ 置成 kExpectBody。
		// 但原来这个分支是空的：一旦将来接上请求体解析，while 循环会因为
		// hasMore 始终保持 true 而直接死循环。这里先补上保底。
		hasMore = false;
	}
}
	return ok;
}
