
// Modified by Hush-Lee @ 2026-09-11
// HttpServer 只是 TcpServer 的一层薄封装：
//   onConnection -> 给每条连接挂一个 HttpContext（per-connection 解析状态机）
//   onMessage    -> 拿 HttpContext 解析 inputBuffer，解析完整了再交给 onRequest
//   onRequest    -> 准入检查（拒绝请求体）之后才回调用户的 httpCallback_
// 每个连接一个 HttpContext，挂在 TcpConnection 的 context_ 上，所以解析状态
// 可以跨 TCP 分包保持 —— 这是"数据没到齐就先退出、下次再解析"能成立的前提。
#include <TcpServer.hpp>
class HttpRequest;
class HttpResponse;
class HttpServer{
	public:
		// [读码思考] 回调用出参 HttpResponse* 填结果，而不是返回 HttpResponse：
		// 对「默认 404」「中途短路」「只改头不改体」这几种写法，两种签名各会变成什么样？
		// 出参形式把「响应对象由谁构造、谁负责置 close」的约定藏在哪里了？
		using HttpCallback=std::function<void(const HttpRequest&,HttpResponse*)>;
		HttpServer(EventLoop* loop,const InetAddress& listenAddr,
				const std::string& name,
				TcpServer::Option option=TcpServer::kNoReusePort);
		EventLoop* getLoop()const{return server_.getLoop();}
		void setHttpCallback(const HttpCallback&cb){
			httpCallback_=cb;
		}
		void setThreadNum(int numThreads){
			server_.setThreadNum(numThreads);
		}
		void start();

	private:
		// [读码思考] 这里是组合 TcpServer 而不是继承它：
		// 若改成 public 继承，用户会多看到哪些不该碰的接口（setMessageCallback / setConnectionCallback 等）？
		// 组合又让 HttpServer 失去了什么能力（例如自定义 Acceptor / 重写 onConnection）？
		TcpServer server_;
		HttpCallback httpCallback_;

		void onConnection(const TcpConnectionPtr&conn);
		void onMessage(const TcpConnectionPtr&conn ,Buffer*buf,Timestamp receiveTime);
		void onRequest(const TcpConnectionPtr&,const HttpRequest&);

};
