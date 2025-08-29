#include<TcpServer.hpp>
#include<EventLoop.hpp>
#include<http/HttpContext.hpp>
#include<http/HttpRequest.hpp>
#include<http/HttpResponse.hpp>
#include<any>
//#include<Router.hpp>

class HttpApp{ 
	public:
		HttpApp(EventLoop*loop,const InetAddress&addr):server_(loop,addr,"HttpApp"){
			server_.setConnectionCallback([this](const TcpConnectionPtr& conn){
					if(conn->connected()){
						conn->setContext(std::any{HttpContext()});
					}
				});
			server_.setMessageCallback([this](const TcpConnectionPtr& conn,Buffer* buf, Timestamp ts){
			    auto ctx = std::any_cast<HttpContext>(conn->getMutableContext());
			    if (!ctx->parseRequest(buf, ts)) { // 解析错误
				conn->send("HTTP/1.1 400 Bad Request\r\nConnection: close\r\n\r\n");
				conn->shutdown();
				return;
			    }
			    if (ctx->gotAll()) {
				handleRequest(conn, ctx->request());
				ctx->reset();
			    }
			});
		}
		void listen(){server_.start();}
		
	private:
		void handleRequest(const TcpConnectionPtr& conn,const HttpRequest&req){
			HttpResponse resp(req.getVersion()==HttpRequest::kHttp11);
		//	router_.route(req,resp);
			Buffer out;
			resp.appendToBuffer(&out);
			conn->send(&out);
			if(resp.closeConnection()){
				conn->shutdown();
			}
		}
		TcpServer server_;
		//Router router_;
};
int main(){
	EventLoop loop;
	InetAddress addr(8080);
	HttpApp app(&loop,addr);
	app.listen();
	loop.loop();
}
