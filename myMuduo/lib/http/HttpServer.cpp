#include <any>
#include<http/HttpServer.hpp>
#include<Logging.hpp>
#include<http/HttpContext.hpp>
#include<http/HttpRequest.hpp>
#include<http/HttpResponse.hpp>
#include <functional>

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
		conn->setContext(HttpContext());
	}
}

void HttpServer::onMessage(const TcpConnectionPtr&conn,Buffer* buf, Timestamp receiveTime){
	HttpContext* context = std::any_cast<HttpContext>(conn->getMutableContext());
	if(!context->parseRequest(buf,receiveTime)){
		conn->send("HTTP/1.1 400 Request\r\n\r\n");
		conn->shutdown();
	}
	if(context->gotAll()){
		onRequest(conn,context->request());
		context->reset();
	}
}

void HttpServer::onRequest(const TcpConnectionPtr& conn,const HttpRequest& req){
	const std::string& connection = req.getHeaders("Connection");
	bool closte = connection == "close" || 
		(req.getVersion() == HttpRequest::kHttp10&&
		 connection != "Keep-Alive");
	HttpResponse response(close);
	httpCallback_(req,&response);
	Buffer buf;
	response.appendToBuffer(&buf);
	conn->send(&buf);
	if(response.closeConnection()){
		conn->shutdown();
	}
}
