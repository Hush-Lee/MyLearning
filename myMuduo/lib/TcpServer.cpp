#include<TcpServer.hpp>
#include<Logging.hpp>
#include<TcpConnection.hpp>
#include<Acceptor.hpp>
#include<EventLoop.hpp>
#include<EventLoopThreadPool.hpp>
#include<SocketOps.hpp>
#include <cassert>
#include <cstdio>
#include <functional>

TcpServer::TcpServer(EventLoop*loop,const InetAddress& listenAddr,const std::string& nameArg,Option option)
	:loop_(CHECK_NOTNULL(loop)),
	ipPort_(listenAddr.toIpPort()),
	name_(nameArg),
	acceptor_(new Acceptor(loop,listenAddr,option==kReusePort)),
	threadPool_(new EventLoopThreadPool(loop,name_)),
	connectionCallback_(muduo::defaultConnectionCallback),
	messageCallback_(muduo::defaultMessageCallback),
	nextConnId_(1)
		{
			acceptor_->setNewConnectionCallback(std::bind(&TcpServer::newConnection,this,std::placeholders::_1,std::placeholders::_2));

		}

TcpServer::~TcpServer(){
	//ensure in Loopthread
	loop_->assertInLoopThread();
	LOG_TRACE << "TcpServer::~TcpServer ["<< name_<<"] destructing";
	// [读码思考] 析构时为何先 item.second.reset() 再把 connectDestroyed 投给 ioLoop？若直接在 baseLoop 里调 conn 的析构/close(fd)，会破坏哪条线程约定？
	for(auto &item:connections_){
		TcpConnectionPtr conn(item.second);
		item.second.reset();
		conn->getLoop()->runInLoop(std::bind(&TcpConnection::connectDestroyed,conn));
	}
}
void TcpServer::setThreadNum(int numThreads){
	assert(0<= numThreads);
	threadPool_->setThreadNum(numThreads);
}

void TcpServer::start(){
	if(started_.exchange(1)==0){
		threadPool_->start(threadInitCallback_);
		assert(!acceptor_->listening());
		loop_->runInLoop(std::bind(&Acceptor::listen,acceptor_.get()));
	}
}
void TcpServer::newConnection(int sockfd,const InetAddress& peerAddr){
	loop_->assertInLoopThread();
	EventLoop* ioLoop=threadPool_->getNextLoop();
	char buf[64];
	snprintf(buf,sizeof buf,"-%s#%d",ipPort_.c_str(),nextConnId_);
	++nextConnId_;
	std::string connName = name_ + buf;
	LOG_INFO<<"TcpServer::newConnection ["<<name_
		<<"] - new  connection [" << connName
		<<"] from "<<peerAddr.toIpPort();
	InetAddress localAddr(sockets::getLocalAddr(sockfd));
	// [读码思考] newConnection 在 baseLoop 中创建 TcpConnection，却把 connectEstablished 投给 ioLoop——连接对象的归属线程由构造参数 loop 决定，这和 Channel/EventLoop 的线程亲和性有何关系？
	TcpConnectionPtr conn(new TcpConnection(ioLoop,connName,sockfd,localAddr,peerAddr));
	connections_[connName] =conn;
	conn->setConnectionCallback(connectionCallback_);
	conn->setMessageCallback(messageCallback_);
	conn->setWriteCompleteCallback(writeCompleteCallback_);
	// [读码思考] closeCallback 为何绑到 TcpServer::removeConnection 而不是直接销毁 conn？这个回调会在哪个线程被调用，又要再跨回哪个线程？
	conn->setCloseCallback(std::bind(&TcpServer::removeConnection,this,std::placeholders::_1));
	ioLoop->runInLoop(std::bind(&TcpConnection::connectEstablished,conn));
}


void TcpServer::removeConnection(const TcpConnectionPtr& conn){
	loop_->runInLoop(std::bind(&TcpServer::removeConnectionInLoop,this,conn));
}
void TcpServer::removeConnectionInLoop(const TcpConnectionPtr& conn){
	// [读码思考] removeConnection 为何用 queueInLoop 把 connectDestroyed 投回 ioLoop，而不是 runInLoop 同步执行？此刻 conn 的 shared_ptr 还被谁持有，若同步析构会怎样？
	loop_->assertInLoopThread();
	LOG_INFO<<"TcpServer::removeConnectionInLoop ["<<name_
		<<"] - connection "<<conn->name();
	size_t n = connections_.erase(conn->name());
	(void)n;
	assert(n==1);
	EventLoop* ioLoop=conn->getLoop();
	ioLoop->queueInLoop(std::bind(&TcpConnection::connectDestroyed,conn));
}
