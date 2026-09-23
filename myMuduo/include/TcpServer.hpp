#pragma once
#include "Callback.hpp"
#include <Classes.hpp>
#include <TcpConnection.hpp>
#include <atomic>
#include <functional>
#include <map>
#include <memory>
#include <string>
class Acceptor;
class EventLoop;
class EventLoopThreadPool;

class TcpServer : noncopyable{
public:
	
	using ThreadInitCallback=std::function<void(EventLoop*)>;
	enum Option{
		kNoReusePort,
		kReusePort,
	};
	// [读码思考] kReusePort 对应 SO_REUSEPORT，多进程/多实例绑定同一端口时它解决什么问题？默认 kNoReusePort 的风险是什么？

	TcpServer(EventLoop* loop, const InetAddress& listenAddr,
			const std::string& nameArg,Option option = kNoReusePort);
	~TcpServer();
	
	const std::string& ipPort()const{return ipPort_;}
	const std::string& name()const{return name_;}
	EventLoop* getLoop() const { return loop_;}

	void setThreadNum(int numThreads);
	void setThreadInitCallback(const ThreadInitCallback& cb){threadInitCallback_=cb;}
	std::shared_ptr<EventLoopThreadPool>threadPool(){return threadPool_;}

	void start();
	void setConnectionCallback(const ConnectionCallback&cb){
		connectionCallback_ =cb;
	}
	void setMessageCallback(const MessageCallback&cb){
		messageCallback_=cb;
	}
	void setWriteCompleteCallback(const WriteCompleteCallback& cb){
		writeCompleteCallback_=cb;
	}
private:
	
	void newConnection(int sockfd,const InetAddress& peerAddr);
	void removeConnection(const TcpConnectionPtr&conn);
	void removeConnectionInLoop(const TcpConnectionPtr&conn);
	
	using ConnectionMap=std::map<std::string,TcpConnectionPtr>;
	EventLoop* loop_;
	const std::string ipPort_;
	const std::string name_;
	std::unique_ptr<Acceptor>acceptor_;
	// [读码思考] threadPool_ 为何用 shared_ptr 而不是 unique_ptr？它可能被谁额外持有？和 TcpServer 的析构顺序有什么关系？
	std::shared_ptr<EventLoopThreadPool>threadPool_;
	ConnectionCallback connectionCallback_;
	MessageCallback messageCallback_;
	WriteCompleteCallback writeCompleteCallback_;
	ThreadInitCallback threadInitCallback_;
	//std::atomic_uint32_t started_;
	std::atomic<std::int32_t> started_;
	int nextConnId_;
	// [读码思考] connections_ 为何用 name 做 key 而不是 fd 或 sockfd？name 的构成方式如何保证唯一性？这个 map 只能被哪个线程访问？
	ConnectionMap connections_;
};

