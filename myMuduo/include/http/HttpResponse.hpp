#pragma once
#include<map>
#include <http/HttpRequest.hpp>
#include <Buffer.hpp>
#include<Classes.hpp>
class HttpResponse{
	public:
		enum HttpStatusCode{
			kUnknown,
			k200ok = 200,
			k301MovedPermanently = 301,
			k400BadRequest = 400,
			k404NotFound = 404,
			// [读码思考] 「本库不支持请求体」为什么要拆成 405 与 413 两个码，
			// 而不是统一 400 或 501？两种拒绝的语义边界画在哪里？
			// 也想一想：语义上更贴近「服务器不想实现该方法/该负载」的码还有哪些候选？
			// [Hush-Lee] 本库不支持请求体，相关拒绝码：
			k405MethodNotAllowed = 405,	// 入站请求使用了 POST / PUT 这类带体的方法
			k413PayloadTooLarge = 413,	// 请求声明了 Content-Length > 0（有请求体）
		};
		// [读码思考] 构造时就必须传入 close，而不是「回完再决定」：
		// 这把「连接开关由谁拍板」的责任固定到了哪一层？
		// 若业务回调运行到一半才知道要关闭（例如鉴权失败），现有接口够用吗？
		explicit HttpResponse(bool close):statusCode_(kUnknown),closeConnection_(close){

		}
		  void setStatusCode(HttpStatusCode code) {
			  statusCode_ = code;
		  }

		  void setStatusMessage(const std::string& message){ 
			  statusMessage_ = message; 
		  }

		  void setCloseConnection(bool on){ 
			  closeConnection_ = on; 
		  }

		  bool closeConnection() const{ 
			  return closeConnection_;
		  }

		  void setContentType(const std::string& contentType){ 
			  // [读码思考] 这只是 addHeader 的别名，不会根据 body_ 自动推断 MIME：
			  // 若用户 setBody 了 HTML 却忘了 setContentType，报文会缺哪个头？
			  // 客户端/浏览器此时会按什么规则猜测类型？教学库把这层责任推给用户是否合理？
			  addHeader("Content-Type", contentType); 
		  }

		  // FIXME: replace string with StringPiece
		  void addHeader(const std::string& key, const std::string& value){
			  headers_[key] = value; 
		  }

		  void setBody(const std::string& body){
			  body_ = body; 
		  }

		  void appendToBuffer(Buffer* output) const;

	
	private:
		std::map<std::string,std::string> headers_;
		HttpStatusCode statusCode_;
		std::string statusMessage_;
		bool closeConnection_;
		std::string body_;
};
