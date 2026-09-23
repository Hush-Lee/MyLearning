#include <Acceptor.hpp>
#include <EventLoop.hpp>
#include <InetAddress.hpp>
#include <Socket.hpp>
#include <SocketOps.hpp>
#include <Logging.hpp>
#include <cassert>
#include <cerrno>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
// [读码思考] Acceptor 直接 open/fcntl/close 底层 fd（idleFd_），而不走 sockets:: 封装——
// 为何这条路径例外？/dev/null 的 fd 不是 socket，套进 Socket RAII 是否合适？

Acceptor::Acceptor(EventLoop*loop,const InetAddress&listenaddr,bool reuseport):
	// [读码思考] 构造函数里完成 open/create/bind，失败直接 LOG_SYSFATAL——
	// 构造期抛出/退出 vs 返回错误码，网络库构造器该怎么选？TcpServer 能否优雅降级提示端口占用？
	loop_(loop),
	// [读码思考] listen fd 为何必须建成 nonblocking？若用阻塞 fd，handleRead 在什么情况下会卡住整个 loop？
	acceptSocket_(sockets::createNonblockingOrDie(listenaddr.family())),
	acceptChannel_(loop, acceptSocket_.fd()),
	listening_(false),
	// [读码思考] 构造时就 open("/dev/null") 占住 idleFd_，而不是等 EMFILE 再想办法——
	// 为何要“提前占坑”？等到出错再 open 还来得及吗？
	idleFd_(::open("/dev/null",O_RDONLY|O_CLOEXEC)){
		assert(idleFd_>=0);
		acceptSocket_.setReuseAddr(true);
		acceptSocket_.setReusePort(reuseport);
		acceptSocket_.bindAddress(listenaddr);
		acceptChannel_.setReadCallback(std::bind(&Acceptor::handleRead,this));
	// [读码思考] 用 std::bind(this) 裸指针绑定——Acceptor 不是 enable_shared_from_this，
	// 若被栈上对象管理，生命周期必须严格覆盖 Channel。为何不 weak_ptr 防悬空？
}

Acceptor::~Acceptor(){
	// [读码思考] 析构顺序：先摘 Channel 再 close idleFd_——若先关 idleFd_ 再摘 Channel，
	// 或者根本忘了 disableAll，EventLoop 里可能残留什么风险？
	acceptChannel_.disableAll();
	acceptChannel_.remove();
	::close(idleFd_);
}

void Acceptor::listen(){
	// [读码思考] 为何先 listen() 再 enableReading()，而不是反过来？
	// 若 acceptChannel 先注册进 poller、此时 listen 还未调用，来了连接事件会怎样？
	loop_->assertInLoopThread();
	listening_=true;
	acceptSocket_.listen();
	acceptChannel_.enableReading();
}

void Acceptor::handleRead(){
	// [读码思考] 没有 try/catch 也没有连接数上限——恶意/过载时 accept 风暴会把上层 TcpServer 打爆，
	// 背压（backpressure）应该在 Acceptor 做还是 TcpServer 做？
	// [读码思考] handleRead 为何 assertInLoopThread 并固定在 baseLoop（main Reactor）里跑，
	// 而不是丢给 subLoop？listen fd 的可读事件被多个线程同时处理会怎样？
	loop_->assertInLoopThread();
	InetAddress peerAddr;
	int connfd=acceptSocket_.accept(&peerAddr);
	// [读码思考] connfd==0 是否可能（fd 0 可用时）？只判 >0 会不会把合法 fd 0 丢弃？
	if(connfd>0){
			if(newConnectionCallback_){
			newConnectionCallback_(connfd,peerAddr);
		}else{
			::close(connfd);
		}
	}else{
		LOG_SYSERR<<"in Acceptor::handleRead";
		if(errno==EMFILE){
			// [读码思考] 只拦 EMFILE（进程 fd 耗尽），ENFILE（系统级）没有对称处理——
			// 两者症状相似但 idleFd 技巧只对 EMFILE 有效，为何 ENFILE 帮不上？
			// [读码思考] EMFILE 时“close(idleFd)→accept→close(connfd)→再 open 占坑”这一串，
			// 每一步为何都不可缺少？少掉 accept 或少掉重新 open 会分别出什么问题？
			::close(idleFd_);
			idleFd_=::accept(acceptSocket_.fd(),nullptr,nullptr);
			::close(idleFd_);
			idleFd_=::open("/dev/null",O_RDONLY|O_CLOEXEC);
				}
	}
}
