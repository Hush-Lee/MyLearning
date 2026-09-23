#include <http/HttpResponse.hpp>
#include <Buffer.hpp>
#include <cstdio>

void HttpResponse::appendToBuffer(Buffer* output)const{
	char buf[32];
	// [读码思考] 响应行永远声称 HTTP/1.1，而请求版本可能是 HTTP/1.0：
	// 对只按 1.0 语义解析的客户端（尤其 Connection / Content-Length 的处理）有什么影响？
	// 真正对齐请求版本时，状态行与连接头应如何联动？
	snprintf(buf,sizeof buf,"HTTP/1.1 %d ",statusCode_);
	output->append(buf);
	output->append(statusMessage_);
	output->append("\r\n");

	if(closeConnection_){
		// [读码思考] 短连接分支故意不写 Content-Length，只靠 TCP FIN 作为报文结束符：
		// HTTP/1.1 客户端在读到 EOF 之前如何知道 body 已完整？
		// 为什么 keep-alive 分支反而必须写 Content-Length（或 Transfer-Encoding）？
		output->append("Connection: close\r\n");
	}else{
		// [读码思考] body_.size() 是无符号 size_t，格式符却是有符号 %zd：
		// 这在 LP64 上碰巧成立，但是否可移植？body 超过 LONG_MAX 时会打印成什么？
		snprintf(buf,sizeof buf,"Content-Length: %zd\r\n",body_.size());
		output->append(buf);
		output->append("Connection: Keep-Alive\r\n");
	}
	for(const auto& header : headers_){
		output->append(header.first);
		output->append(": ");
		output->append(header.second);
		output->append("\r\n");
	}
	// [读码思考] 整份报文没有 Date 头（项目里的 Date/TimeZone 组件只被日志用到）：
	// 缓存与代理靠 Date 做新鲜度/寿命计算，省略它在教学库与生产库里的代价分别是什么？
	// 若要补上，放在 HttpResponse::appendToBuffer、HttpServer::onRequest，还是独立的
	// 「每秒刷新缓存字符串」单例更合适？
	output->append("\r\n");
	output->append(body_);
}
