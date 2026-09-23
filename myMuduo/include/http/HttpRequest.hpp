#pragma once

// Modified by Hush-Lee @ 2026-09-11
// 本文件的定位：只保存"解析出来即可验证"的最小字段集合（方法 / 版本 / 路径 / 查询串 / 头部）。
// 请求体（body）一律不解析 —— 本项目的 HTTP 模块是为了验证网络库
// （EventLoop / Buffer / TcpServer）能否跑通，不是要实现完整 HTTP 语义。
// 带请求体的请求在 HttpServer::onRequest 里被直接拒绝，详见那里。
//
// 本次改动（2026-09-11）：
//   1. 新增 contentLength_ 字段与访问器（供 HttpServer 做准入判断）；
//   2. getHeaders() 改为忽略大小写查找 —— 原来 "content-length" 这种全小写
//      写法会查不到，从而绕过 Content-Length 检查；
//   3. addHeader() 里的 isspace 补上 static_cast<unsigned char>，消除 UB；
//   4. 补上原本缺失的 <cctype> 头文件。

#include <Timestamp.hpp>
#include <Classes.hpp>
#include <cassert>
#include <cctype>
#include <cstddef>
#include <map>
#include <string>

class HttpRequest{
public:
	enum Method{
		kInvalid,
		kGet,
		kPost,
		kHead,
		kPut,
		kDelete
	};
	enum Version{
		kUnknown,
		kHttp10,
		kHttp11
	};
	HttpRequest():method_(kInvalid),version_(kUnknown){}
	void setVersion(Version v){
		version_=v;
	}
	Version getVersion()const{
		return version_;
	}
	bool setMethod(const char* start,const char* end){
		// [读码思考] assert(method_==kInvalid) 暗示了怎样的复用契约？
		// 若同一个 HttpRequest 对象在未 reset 时被再次 setMethod，Debug/Release 下分别会发生什么？
		assert(method_==kInvalid);
		std::string m(start,end);
		if(m == "GET"){
			method_=kGet;
		}else if(m == "POST"){
			method_=kPost;
		}else if(m=="HEAD"){
			method_=kHead;
		}else if(m == "PUT"){
			method_=kPut;
		}else if(m == "DELETE"){
			method_=kDelete;
		}else{
			method_=kInvalid;
		}
		return method_ != kInvalid;
	}
	Method method()const{
		return method_;
	}
	const char * methodString()const{
		const char * result = "UNKNOWN";
		switch(method_){
			case kGet:
				result = "GET";
				break;
			case kPost:
				result = "POST";
				break;
			case kHead:
				result = "HEAD";
				break;
			case kPut:
				result = "PUT";
				break;
			case kDelete:
				result = "DELETE";
				break;
			default:
				break;
		}
		return result;
	}

	void setPath(const char* start, const char* end){
		path_.assign(start,end);
	}
	const std::string & path()const{
		return path_;
	}
	void setQuery(const char * start,const char * end){
		// [读码思考] 调用处传入的 start 指向 '?' 本身而不是 '?' 的下一位：
		// query_ 约定到底是「原始查询串」还是「含 ? 的 URI 后缀」？
		// path/query 里的 %XX 又该由本类、状态机还是业务回调负责 URL decode？
		query_.assign(start,end);
	}
	const std::string & query()const{
		return query_;
	}
	void setReceiveTime(Timestamp t){
		receiveTime_ = t;
	}
	Timestamp receiveTime()const{
		return receiveTime_;
	}
	// [Hush-Lee] 头部里声明的 Content-Length（没有该头部时为 0）。
	// 本库不解析请求体，这个值只用于让 HttpServer 判断"要不要拒绝这个请求"。
	void setContentLength(size_t n){
		contentLength_=n;
	}
	size_t contentLength()const{
		return contentLength_;
	}
	void addHeader(const char * start ,const char * colon,const char * end){
		std::string field(start , colon);
		++colon;
		// [Hush-Lee] 原来写的是 isspace(*colon)。char 可能是负值（UTF-8 头部的字节），
		// 把负值直接传给 isspace 是未定义行为（某些 libc 会数组越界）。
		// 必须显式转成 unsigned char。
		while (colon <end&& isspace(static_cast<unsigned char>(*colon))){
			++colon;
		}
		std::string value(colon,end);
		while(!value.empty()&&isspace(static_cast<unsigned char>(value[value.size()-1]))){
			value.resize(value.size()-1);
		}
		// [读码思考] 同名头字段重复出现时（例如两个 Cookie），map 的 [] 赋值会留下哪一个？
		// HTTP 对多值头 / 列表型头（Set-Cookie、Via）的语义要求和这里一致吗？
		headers_[field]=value;
	}
	// [Hush-Lee] HTTP 头部字段名是大小写不敏感的（RFC 9110 §5.1）。
	// 但 headers_ 是 std::map<std::string,...> + 精确 find，
	// 于是客户端写 "content-length: 5"（全小写）就查不到 ->
	// resolveContentLength() 拿到空串 -> contentLength_=0 -> 413 被绕过。
	// 修法：查找时忽略大小写。头部数量是个位数，线性扫一遍没有性能问题。
	static bool iequals(const std::string& a,const std::string& b){
		if(a.size()!=b.size()){
			return false;
		}
		for(size_t i=0;i<a.size();++i){
			const unsigned char ca=static_cast<unsigned char>(a[i]);
			const unsigned char cb=static_cast<unsigned char>(b[i]);
			if(std::tolower(ca)!=std::tolower(cb)){
				return false;
			}
		}
		return true;
	}
	std::string getHeaders(const std::string & field )const {
		// [读码思考] 字段名查找已忽略大小写，但返回的字段值仍是原始字节：
		// HttpServer 里 `connection == "close"` 这类比较是否也该忽略大小写？
		// 头名与头值的规范化规则不统一会导致哪类漏洞？
		for(const auto& kv:headers_){
			if(iequals(kv.first,field)){
				return kv.second;
			}
		}
		return std::string();
	}
	const std::map<std::string , std::string>&headers()const{
		return headers_;
	}
	// [Hush-Lee] 注意：这里故意没有交换 query_。
	// 原因：query_ 只是用来验证"查询串确实能被解析出来"，而 reset() 走的是
	// `HttpRequest dummy; request_.swap(dummy);` 这条路，不交换反而更方便观察解析结果。
	// 如果哪天要把这个模块用于实际场景，这里必须补上 query_.swap(that.query_)。
	// （contentLength_ 是新加的，必须交换，否则会在连接复用时串值。）
	void swap(HttpRequest&that){
		std::swap(method_,that.method_);
		std::swap(version_,that.version_);
		path_.swap(that.path_);
		receiveTime_.swap(that.receiveTime_);
		headers_.swap(that.headers_);
		// [Hush-Lee] contentLength_ 必须参与交换：reset() 走的是 dummy.swap 这条路，
		// 不交换的话旧请求的 Content-Length 会串到同一个连接上的下一个请求。
		std::swap(contentLength_,that.contentLength_);
	}


private:
	Method method_;
	Version version_;
	std::string path_;
	std::string query_;
	Timestamp receiveTime_;
	std::map<std::string,std::string> headers_;
	size_t contentLength_=0;	// [Hush-Lee]
};
