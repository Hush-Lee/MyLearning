#include<TcpClient.hpp>
#include <Logging.hpp>
#include <Connector.hpp>
#include <EventLoop.hpp>
#include <SocketOps.hpp>
#include <functional>
#include <mutex>
#include <string>
#include <stdio.h>
#include <TimerId.hpp>
namespace rm{
void removeConnection(EventLoop* loop, const TcpConnectionPtr& conn)
{
  loop->queueInLoop(std::bind(&TcpConnection::connectDestroyed, conn));
}

void removeConnector(const ConnectorPtr& connector)
{
  //connector->
}
}

TcpClient::TcpClient(EventLoop* loop,
                     const InetAddress& serverAddr,
                     const std::string& nameArg)
  : loop_(CHECK_NOTNULL(loop)),
    connector_(new Connector(loop, serverAddr)),
    name_(nameArg),
    connectionCallback_(muduo::defaultConnectionCallback),
    messageCallback_(muduo::defaultMessageCallback),
    retry_(false),
    connect_(true),
    nextConnId_(1)
{
  connector_->setNewConnectionCallback(
      std::bind(&TcpClient::newConnection, this, _1));
  // FIXME setConnectFailedCallback
  LOG_INFO << "TcpClient::TcpClient[" << name_
           << "] - connector " <<connector_.get();
}

TcpClient::~TcpClient()
{
  LOG_INFO << "TcpClient::~TcpClient[" << name_
           << "] - connector " <<connector_.get();
  TcpConnectionPtr conn;
  bool unique = false;
  {
	  std::lock_guard<std::mutex>lock(mutex_);
    unique = connection_.unique();
    conn = connection_;
  }
  if (conn)
  {
    assert(loop_ == conn->getLoop());
    // FIXME: not 100% safe, if we are in different thread
    CloseCallback cb = std::bind(&rm::removeConnection, loop_,std::placeholders::_1);
    // [读码思考] 析构里为何要把 closeCallback 改绑到 rm::removeConnection？若不改绑，回调里残留的 this（TcpClient）指针在 TcpClient 已析构后会怎样？
    loop_->runInLoop(
        std::bind(&TcpConnection::setCloseCallback, conn, cb));
    // [读码思考] 为何只有 unique（唯一引用）时才 forceClose？若用户还持有 connection() 返回的 shared_ptr，此刻强关会不会打断用户正在使用的连接？
    if (unique)
    {
      conn->forceClose();
    }
  }
  else
  {
    connector_->stop();
    // FIXME: HACK
    loop_->runAfter(1, std::bind(&rm::removeConnector, connector_));
  }
}

void TcpClient::connect()
{
  // FIXME: check state
  LOG_INFO << "TcpClient::connect[" << name_ << "] - connecting to "
           << connector_->serverAddress().toIpPort();
  connect_ = true;
  connector_->start();
}

void TcpClient::disconnect()
{
  connect_ = false;

  {
	  std::lock_guard<std::mutex>lock(mutex_);
    if (connection_)
    {
      connection_->shutdown();
    }
  }
}

void TcpClient::stop()
{
  connect_ = false;
  connector_->stop();
}

void TcpClient::newConnection(int sockfd)
{
  loop_->assertInLoopThread();
  InetAddress peerAddr(sockets::getPeerAddr(sockfd));
  char buf[32];
  snprintf(buf, sizeof buf, ":%s#%d", peerAddr.toIpPort().c_str(), nextConnId_);
  ++nextConnId_;
  std::string connName = name_ + buf;

  InetAddress localAddr(sockets::getLocalAddr(sockfd));
  // FIXME poll with zero timeout to double confirm the new connection
  // FIXME use make_shared if necessary
  TcpConnectionPtr conn(new TcpConnection(loop_,
                                          connName,
                                          sockfd,
                                          localAddr,
                                          peerAddr));

  conn->setConnectionCallback(connectionCallback_);
  conn->setMessageCallback(messageCallback_);
  conn->setWriteCompleteCallback(writeCompleteCallback_);
  conn->setCloseCallback(
      std::bind(&TcpClient::removeConnection, this, _1)); // FIXME: unsafe
  // [读码思考] setCloseCallback 绑定了裸 this，注释标了 unsafe——若 TcpClient 先于 TcpConnection 析构，谁来保证这个回调不再被调用？（对照析构里的重绑逻辑）
  {
	  std::lock_guard<std::mutex>lock(mutex_);
    connection_ = conn;
  }
  conn->connectEstablished();
}

void TcpClient::removeConnection(const TcpConnectionPtr& conn)
{
  loop_->assertInLoopThread();
  assert(loop_ == conn->getLoop());

  {
	  std::lock_guard<std::mutex>lock(mutex_);
    assert(connection_ == conn);
    // [读码思考] 这里 connection_.reset() 之后 conn 还安全吗？若这是最后一份引用，connectDestroyed 为何还要 queueInLoop 延后执行而不是立刻做？
    connection_.reset();
  }

  loop_->queueInLoop(std::bind(&TcpConnection::connectDestroyed, conn));
  // [读码思考] retry_ && connect_ 才 connector_->restart()——用户调用 stop() 或 disconnect() 后，这个分支被跳过的意义是什么？restart 会立刻重连还是重新走 Connector 的退避？
  if (retry_ && connect_)
  {
    LOG_INFO << "TcpClient::connect[" << name_ << "] - Reconnecting to "
             << connector_->serverAddress().toIpPort();
    connector_->restart();
  }
}

