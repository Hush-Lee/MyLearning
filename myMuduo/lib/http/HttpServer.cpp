#include <any>
#include<http/HttpServer.hpp>
#include<Logging.hpp>
#include<http/HttpContext.hpp>
#include<http/HttpRequest.hpp>
#include<http/HttpResponse.hpp>
#include <functional>

// Modified by Hush-Lee @ 2026-09-11
// 本库的 HTTP 模块只用于验证网络库（EventLoop / Buffer / TcpServer）能否跑通，
// 不实现完整 HTTP 语义。因此入站请求采取"最小可用 + 最小风险"策略：
//   * POST / PUT 这类带请求体的方法：直接 405；
//   * 任何方法只要声明了 Content-Length > 0：直接 413；
//   * 解析失败：400。
// 以上三种情况一律短连接（回完就关），请求体永远不会被读进 inputBuffer。

void defaultHttpCallback(const HttpRequest&,HttpResponse*resp){
	resp->setStatusCode(HttpResponse::k404NotFound);
	resp->setStatusMessage("Not found");
	resp->setCloseConnection(true);
}

HttpServer::HttpServer(EventLoop* loop,const InetAddress& listenAddr,
			const std::string& name,TcpServer::Option option)
		:server_(loop,listenAddr,name,option),
		 httpCallback_(defaultHttpCallback){
	server_.setConnectionCallback(std::bind(&HttpServer::onConnection,this,std::placeholders::_1));
	server_.setMessageCallback(std::bind(&HttpServer::onMessage,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3));

}
void HttpServer::start(){
	LOG_WARN<<"HttpServer["<<server_.name()<<"] starts listening on "<<server_.ipPort();
	server_.start();
}

void HttpServer::onConnection(const TcpConnectionPtr& conn){
	if(conn->connected()){
		// [读码思考] 只在 connected() 时 setContext，断开分支什么也不做：
		// HttpContext 的析构最终由谁触发（TcpConnection 成员析构 / any 析构 / shared_ptr 计数）？
		// 为什么这里不需要「断开时手动 reset 或 erase context」来防泄漏或防状态串扰？
		conn->setContext(HttpContext());
	}
}

void HttpServer::onMessage(const TcpConnectionPtr&conn,Buffer* buf, Timestamp receiveTime){
	// [读码思考] any_cast 的模板参数是 HttpContext，而实参是 std::any*：
	// 实际选中的是「取指针」重载还是「取值」重载？返回的指针在类型不匹配 / any 为空时是什么？
	// 下面没有任何空指针检查——这个安全性是由哪几条调用路径共同保证的？
	HttpContext* context = std::any_cast<HttpContext>(conn->getMutableContext());
	if(!context->parseRequest(buf,receiveTime)){
		// [Hush-Lee] 原实现这里漏了 return：回完 400 还会继续往下走到 gotAll() 判断。
		// 顺带把状态行补全 —— 原来 "HTTP/1.1 400 Request" 少了 reason phrase，
		// 也没有 Content-Length / Connection 头，严格点的客户端会挂住等 body。
		conn->send("HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
		conn->shutdown();
		return;
	}
	if(context->gotAll()){
		onRequest(conn,context->request());
		context->reset();
		// [读码思考] 一个请求处理完就 reset()，却不回头再 parse 剩余字节：
		// 若两个完整请求挤在同一次 onMessage 的 buf 里（pipeline），第二个请求何时才会被解析？
		// 什么情况下它可能永远停在 buffer 里？这算特性还是缺陷？
	}
}

void HttpServer::onRequest(const TcpConnectionPtr& conn,const HttpRequest& req){
	// ------------------------------------------------------------------
	// [Hush-Lee] 入站准入检查：本库不支持请求体，带体的请求一律拒绝。
	// [读码思考] 为什么「方法本身带体」和「任意方法声明了 Content-Length」要拆成 405 与 413，
	// 而不是一个统一的 400？若哪天真要支持小 body，状态机的哪些不变量会被打破？
	//
	// 这是刻意的取舍，不是偷懒。一旦开始"等 body 收完"，就意味着 inputBuffer
	// 要替这一个连接缓存任意大小的数据。而 Buffer::readFd 用 readv 双缓冲
	// （第二块是 64KB 栈上 extrabuf）恒把内核接收缓冲抽干，读不完的部分会走
	// append -> ensureWritableBytes -> makeSpace -> vector::resize 自动扩容。
	// 结果不是"buffer 满了读不进"，而是 vector 一路涨到 OOM；同时因为内核缓冲
	// 一直被抽干，TCP 接收窗口一直开着，客户端可以无限灌。
	// 头部一解析完就拒绝并关闭连接，数据根本没机会堆积。
	// ------------------------------------------------------------------
	int rejectCode = 0;
	const char* rejectMsg = nullptr;
	if(req.method() == HttpRequest::kPost || req.method() == HttpRequest::kPut){
		// 入站直接禁止 POST（PUT 同理，都是语义上带请求体的方法）
		rejectCode = HttpResponse::k405MethodNotAllowed;
		rejectMsg = "Method Not Allowed";
	}else if(req.contentLength() > 0){
		// 其它方法却声明了请求体，同样不支持
		rejectCode = HttpResponse::k413PayloadTooLarge;
		rejectMsg = "Request Body Not Supported";
	}
	if(rejectCode != 0){
		LOG_WARN<<"HttpServer reject "<<req.methodString()<<" "<<req.path()<<" -> "<<rejectCode;
		// [Hush-Lee] 这里必须是 true（短连接）：那些 body 字节还留在 inputBuffer 里没被消费，
		// 如果保持连接，reset() 之后它们会被当成下一条请求的请求行去解析，必然出错。
		HttpResponse response(true);
		response.setStatusCode(static_cast<HttpResponse::HttpStatusCode>(rejectCode));
		response.setStatusMessage(rejectMsg);
		response.setContentType("text/plain");
		response.setBody(rejectMsg);
		Buffer buf;
		response.appendToBuffer(&buf);
		conn->send(&buf);
		conn->shutdown();
		return;
	}

	const std::string connection = req.getHeaders("Connection");
	// [Hush-Lee] 原变量名拼成了 closte，这里改回 close。
	// [读码思考] Connection 字段值用 == 精确匹配 "close" / "Keep-Alive"，
	// 与 getHeaders 的头名大小写不敏感查找放在同一条链上看：头值的大小写规则统一吗？
	// 客户端发 "Close" 或 "keep-alive" 时，实际会走长连接还是短连接？
	bool close = connection == "close" || 
		(req.getVersion() == HttpRequest::kHttp10&&
		 connection != "Keep-Alive");
	// [Hush-Lee] 原实现是 HttpResponse response(sockets::close);
	// sockets::close 是 void close(int) 这个函数，函数指针转成 bool 恒为 true，
	// 导致每一个响应都被当成"处理完就关闭连接"，长连接等于没生效。
	// 这里改回使用上面算出来的局部变量。
	HttpResponse response(close);
	httpCallback_(req,&response);
	Buffer buf;
	response.appendToBuffer(&buf);
	conn->send(&buf);
	if(response.closeConnection()){
		conn->shutdown();
	}
}
