#pragma once
#include <TcpConnection.hpp>
#include <atomic>
#include <memory>
#include<Classes.hpp>
#include <mutex>
#include <string>


class Connector;
using ConnectorPtr=std::shared_ptr<Connector>;
class TcpClient : noncopyable{
	public:
		TcpClient(EventLoop* loop,const InetAddress&serverAddr,const std::string&nameArg);
		~TcpClient();
		void connect();
		void disconnect();
		void stop();
		// [读码思考] connection() 在锁内拷贝 shared_ptr 再返回，而不是返回引用——这保证了什么？调用方持有的这份拷贝对 TcpClient 析构时的 unique 判断有何影响？
		TcpConnectionPtr connection()const{
			std::lock_guard<std::mutex> lock(mutex_);
			return connection_;
		}
		EventLoop* getLoop()const{return loop_;}
		bool retry()const{return retry_;}
		void enableRetry(){retry_=true;}
		const std::string& name()const{return name_;}

		void setConnectionCallback(ConnectionCallback cb){
			connectionCallback_=std::move(cb);
		}
		void setMessageCallback(MessageCallback cb){
			messageCallback_=std::move(cb);
		}
		void setWriteCompleteCallback(WriteCompleteCallback cb){
			writeCompleteCallback_=std::move(cb);
		}
	private:
		void newConnection(int sockfd);
		void removeConnection(const TcpConnectionPtr&conn);
		EventLoop* loop_;
		// [读码思考] TcpClient 用组合持有 Connector，连接建立/重连的职责如何在两者间划分？若把「重试」逻辑塞进 TcpConnection 会破坏什么单一职责？
		ConnectorPtr connector_;
		const std::string name_;
		ConnectionCallback connectionCallback_;
		MessageCallback messageCallback_;
		WriteCompleteCallback writeCompleteCallback_;
		std::atomic_bool retry_;
		// [读码思考] retry_ 和 connect_ 都是 atomic，二者语义有何不同？为什么断开重连要同时满足 retry_ && connect_，只判一个够不够？
		std::atomic_bool connect_;
		int nextConnId_;
		// [读码思考] connection_ 为何必须配 mutex 保护，而 TcpServer 的 connections_ 却不需要？两者的使用线程模型差在哪里？
		mutable std::mutex mutex_;
		TcpConnectionPtr connection_;
};
