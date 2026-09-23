#include<TcpServer.hpp>
#include<EventLoop.hpp>
#include<http/HttpContext.hpp>
#include<http/HttpRequest.hpp>
#include<http/HttpResponse.hpp>
#include<any>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <string>
//#include<Router.hpp>

class HttpApp{ 
	public:
		HttpApp(EventLoop*loop,const InetAddress&addr):server_(loop,addr,"HttpApp"){
			// [读码思考] 为什么用 std::any 把 HttpContext 挂在每条 TcpConnection 上，而不是 HttpApp 自己维护 map<conn,ctx>？这和"TCP 分包时解析状态必须跨多次 onMessage 保持"有什么关系？
			server_.setConnectionCallback([this](const TcpConnectionPtr& conn){
					if(conn->connected()){
						conn->setContext(std::any{HttpContext()});
					}
				});
			// [读码思考] 本文件直接组合 TcpServer + HttpContext 自己写 onMessage，而不是用库里的 HttpServer::setHttpCallback —— 库与业务的分界线画在哪里？两边各写一遍解析/回包逻辑，代价和收益分别是什么？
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
		void setThreadNum(int n){server_.setThreadNum(n);}
		void listen(){server_.start();}
		
	private:
		void handleRequest(const TcpConnectionPtr& conn,const HttpRequest&req){
			// [读码思考] 为什么 HTTP/1.1 默认 keep-alive、HTTP/1.0 默认 close？Connection 头为何要先 tolower 再精确比 "close"？若客户端同时写了 "keep-alive, close" 或大小写混用，当前逻辑会做出什么决定？
			// HTTP/1.1 默认 keep-alive；HTTP/1.0 且未带 Connection: keep-alive 才 close
			bool close = req.getVersion()==HttpRequest::kHttp10;
			if(!close){
				std::string connHeader = req.getHeaders("Connection");
				std::transform(connHeader.begin(),connHeader.end(),connHeader.begin(),
						[](unsigned char c){return static_cast<char>(std::tolower(c));});
				if(connHeader=="close"){
					close=true;
				}
			}
			HttpResponse resp(close);
			resp.setStatusCode(HttpResponse::k200ok);
			resp.setStatusMessage("OK");
			resp.setContentType("text/plain");
			std::string body="Hello from myMuduo! path="+req.path()+"\n";
			resp.setBody(body);
			Buffer out;//缓冲区
			resp.appendToBuffer(&out);
			conn->send(&out);
			if(resp.closeConnection()){
				conn->shutdown();
			}
		}
		TcpServer server_;//服务器
		//Router router_;
};
int main(int argc,char**argv){
	// [读码思考] threadNum=0 与 >0 分别对应什么线程模型（单 Reactor / one loop per thread）？listen() 内部实际调的是 start()，命名为何不一致？这里没有任何信号处理（SIGINT 优雅退出 / SIGPIPE），在生产或压测时会分别暴露什么问题？
	int threadNum = argc>1?std::atoi(argv[1]):0;
	EventLoop loop;
	InetAddress addr(8080);
	HttpApp app(&loop,addr);
	if(threadNum>0){
		app.setThreadNum(threadNum);
	}
	app.listen();
	loop.loop();
}
