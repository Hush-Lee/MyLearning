#pragma once 
// Modified by Hush-Lee @ 2026-09-11
// HttpContext 是"每个连接一个"的解析状态机，挂在 TcpConnection 的 context_ 上
// （见 HttpServer::onConnection）。它把 inputBuffer 里的字节流逐步解析成 HttpRequest。
//
// 设计前提：本库不解析请求体。头部一结束就置 kGotAll，并把 Content-Length 的值
// 记进 request_ 供上层决策（见 HttpRequest::contentLength），kExpectBody 保留但不启用。
// 这样做的直接好处是 inputBuffer 永远不需要为某个连接缓存大量数据，
// 从根上避免了"body 把 buffer 撑爆"的问题。
#include <http/HttpRequest.hpp>
#include <Timestamp.hpp>
#include <Buffer.hpp>
#include <cstddef>

class HttpContext{
	public:
		enum HttpRequestParseState{
			kExpectRequestLine,
			kExpectHeaders,
			// [读码思考] 为什么保留一个永远转入不了的 kExpectBody，而不是直接删掉这个枚举值？
			// 删掉会让「不解析 body」这个设计决策在类型上不可见吗？
			kExpectBody,	// [Hush-Lee] 目前是死状态：本库不解析请求体，没有任何地方会转入它
			kGotAll,
		};
		HttpContext():state_(kExpectRequestLine){}
		bool parseRequest(Buffer* buf,Timestamp receiveTime);
		// [读码思考] parseRequest 只有 true/false 两态：半包（CRLF 还没到）和「已完整解析」
		// 都可能走 true。调用方真正该看的是返回值还是 gotAll()？这个契约写在哪句接口约定里？
		bool gotAll()const {
			return state_==kGotAll;
		}
		// [读码思考] 清空为什么用「swap 一个栈上 dummy」而不是 request_ = HttpRequest{}？
		// 两种写法在自定义类型、异常安全、以及字段遗漏（如 query_ 不参与 swap）上有什么差别？
		void reset(){
			state_=kExpectRequestLine;
			HttpRequest dummy;
			request_.swap(dummy);
		}
		const HttpRequest & request()const{
			return request_;
		}
		HttpRequest & request(){
			return request_;
		}

	private:
		bool processRequestLine(const char * begin,const char* end);
		// [Hush-Lee] 从已解析的头部里取出 Content-Length，写进 request_；
		// 值非法（非纯数字 / 负数 / 溢出）时返回 false。
		bool resolveContentLength();

		HttpRequestParseState state_;
		HttpRequest request_;
};
