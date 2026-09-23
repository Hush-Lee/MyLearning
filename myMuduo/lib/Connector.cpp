#include "Connector.hpp"
#include "EventLoop.hpp"
#include "InetAddress.hpp"
#include "SocketOps.hpp"
#include "Logging.hpp"
#include "Channel.hpp"
#include <algorithm>
#include <cassert>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <sys/socket.h>
#include <memory>
#include <TimerId.hpp>
// [读码思考] 重试用 runAfter 定时器却不保存 TimerId.hpp 里的句柄——
// include 了 TimerId 却不存对象，stop/restart 无法 cancel 已排定的重试，是设计取舍还是未完成？
const int Connector::kMaxRetryDelayMs;

Connector::Connector(EventLoop*loop,const InetAddress& serverAddr):loop_(loop),
	serverAddr_(serverAddr),
	connect_(false),
	state_(kDisConnected),
	retryDelayMs_(kInitRetryDelayMs){
		LOG_DEBUG<<"ctor["<<this<<"]";
}
Connector::~Connector(){
	LOG_DEBUG<<"dror["<<this<<"]";
	// [读码思考] assert(!channel_) 说明“connecting 中不能直接析构”——
	// 若 TcpClient 析构时刚好在重连定时器等待期（state 已 Disconnected、无 channel），
	// 已入队的 startInLoop 定时器回调靠 shared_from_this 延长谁的寿命？
	assert(!channel_);
}

void Connector::start(){
	// [读码思考] start() 把 connect_ 置 false 再 queueInLoop——这和 startInLoop 里
	// “if(connect_) 才连”连起来看，首次启动不是永远不连吗？是不是漏了把 connect_=true？
	// 这个布尔量的语义到底是“允许连接”还是“已发起连接”？
	connect_=false;
	loop_->queueInLoop(std::bind(&Connector::startInLoop,this));
	// [读码思考] start 与 stop 都 queueInLoop 但绑 this 不绑 shared_from_this——
	// 对象在两次 queue 之间析构会 UAF。为何 retry 用了 shared_from_this，这里却裸 this？
}
void Connector::startInLoop(){
	loop_->assertInLoopThread();
	assert(state_==kDisConnected);
	// [读码思考] kConnecting/kConnected 时再 startInLoop 直接 assert——
	// 重试定时器触发时 state 已是 kDisConnected，但用户同时调 start 会不会撞车？//如果连接建立了,那么就停止
	// [读码思考] 注释写“连接建立了就停止”，但代码是 assert 崩溃——
	// 语义应是“忽略”还是“定义为未定义行为”？对调用方文档化了吗？
	// [读码思考] 这里 assert(state_==kDisConnected) 会在“重复 start”时直接断言崩溃——
	// 为何不做成幂等（已连接就忽略）？对 TcpClient 的 start 接口契约有何要求？
	if(connect_){//还没连接就继续继续连接
		connect();
	}else{
		LOG_DEBUG<<"do not connect";
	}
}

void Connector::stop(){
	connect_=false;
	// [读码思考] stop 用 queueInLoop 而非直接 stopInLoop——跨线程 stop 时若正卡在 connect 系统调用，
	// 这个延迟会不会导致 stop 不及时？能否把 connect_ 换成 atomic 提前打断？
	loop_->queueInLoop(std::bind(&Connector::stopInLoop,this));
}

void Connector::stopInLoop(){
	loop_->assertInLoopThread();
	// [读码思考] stop 只处理 kConnecting，kConnected 不关 fd——
	// 连接已建立后 stop 的语义是“停止重连”还是“断开连接”？谁负责关 connfd？
	if(state_==kConnecting){
		// [读码思考] stop 时若正在 connecting，为何走 retry() 而不是直接静默放弃？
		// retry 里会判 connect_==false 才不再调度——这里的清理路径是否把 connect_ 置回 false 了？
		setState(kDisConnected);
		int sockfd=removeAndResetChannel();
		retry(sockfd);
	}
}

void Connector::connect(){
	int sockfd=sockets::createNonblockingOrDie(serverAddr_.family());
	int ret=sockets::connect(sockfd,serverAddr_.getSockAddr());
	int savedError=(ret==0)?0:errno;
	// [读码思考] connect 立即成功（ret==0，本机回环常见）与 EINPROGRESS 走同一 connecting()——
	// 本地立即成功时注册 EPOLLOUT 是否多余？handleWrite 对已连接 fd 再触发一次有什么影响？
	switch (savedError) {
		case 0:
		// [读码思考] 非阻塞 connect 返回 EINPROGRESS 为何算“正常在途”而不是失败？
		// 后续靠什么事件（EPOLLOUT/EPOLLERR）判定连接建立成功或失败？
		case EINPROGRESS:
		case EINTR:
		case EISCONN:
			connecting(sockfd);
			break;
		// [读码思考] EINTR 也走 connecting() 而不是直接重试 connect——
		// 被信号打断时内核是否仍在完成连接？此时注册 EPOLLOUT 是否一定有结果？
		case EAGAIN:
		// [读码思考] ECONNREFUSED/ENETUNREACH 等“可重试”错误统一走指数退避——
		// 和 EACCES/EPERM 等“配置类致命”错误分开处理的判据是什么？误分类的代价是什么？
		case EADDRINUSE:
		case EADDRNOTAVAIL:
		case ECONNREFUSED:
		case ENETUNREACH:
			retry(sockfd);
			break;
		case EACCES:
		case EPERM:
		case EAFNOSUPPORT:
		case EALREADY:
		case EBADF:
		case EFAULT:
		case ENOTSOCK:
			LOG_SYSERR<<"connect error in Connector::startLoop "<<savedError;
			sockets::close(sockfd);
			break;
		default:
			LOG_SYSERR<<"connect error in Connector::startLoop "<<savedError;
			sockets::close(sockfd);
			break;

	}
}


void Connector::restart(){
	// [读码思考] restart 会重置 retryDelayMs_ 再立刻 startInLoop——
	// 若此时已有 pending 的重试定时器在队列里，会不会导致并发双连？
	// 定时器句柄（TimerId）为何没被保存下来用于取消？
	// [读码思考] restart 要求 assertInLoopThread，而 start() 自己 queueInLoop——
	// 同一套 Connector 对外接口线程约束不一致，调用方最容易在哪用错？
	loop_->assertInLoopThread();
	setState(kDisConnected);
	retryDelayMs_=kInitRetryDelayMs;
	connect_=true;
	startInLoop();
}

void Connector::connecting(int sockfd){
	setState(kConnecting);
	assert(!channel_);
	// [读码思考] connecting 用 unique_ptr<Channel> 独占——为何不让 Channel 是值成员？
	// 连接成功/失败都必须 removeAndResetChannel，这种“短命 Channel”设计在防什么？
	channel_.reset(new Channel(loop_,sockfd));
	channel_->setWriteCallback(std::bind(&Connector::handleWrite,this));
	channel_->setErrorCallback(std::bind(&Connector::handleError,this));
	// [读码思考] 连接在途只注册可写事件（enableWriting），不注册可读——
	// 若服务器发来 RST 触发 EPOLLERR/EPOLLHUP，靠 errorCallback 兜住是否足够？
	channel_->enableWriting();
}

int Connector::removeAndResetChannel(){
	// [读码思考] 无条件 disableAll/remove，若 channel_ 已空会崩溃——
	// 调用点是否都保证 kConnecting 时 channel_ 必在？assert 够不够？
	channel_->disableAll();
	channel_->remove();
	int sockfd=channel_->fd();
	// [读码思考] 为何不立刻 channel_.reset()，而要 queueInLoop 延到下一轮再 reset？
	// 若在 Channel::handleEvent 栈帧内直接销毁 channel，会踩到什么问题？
	loop_->queueInLoop(std::bind(&Connector::resetChannel,this));
	return sockfd;;
}

void Connector::resetChannel(){
	channel_.reset();
}

void Connector::handleWrite(){
	LOG_TRACE<<"Connector::handleWrite "<<state_;
	// [读码思考] kConnected/kDisConnected 时 handleWrite 仍可能被调吗？
	// else 分支 assert(kDisConnected) 把 kConnected 当何物？状态与事件订阅如何同步清理？
	if(state_==kConnecting){
		int sockfd=removeAndResetChannel();
		int err=sockets::getSocketError(sockfd);
		if(err){
			LOG_WARN<<"Connector::handleWrite - SO_ERROR = "<<err<<strerror(err);
			retry(sockfd);
		}else if(sockets::isSlefConnect(sockfd)){
			// [读码思考] 连接“写就绪”后还要查 SO_ERROR 和 isSlefConnect 两道关卡——
			// 为什么 EPOLLOUT 不能直接当成“连接成功”？自连接为何必须 retry 而不是当成功上交？
			LOG_WARN<<"Connector::handleWrite - Self connect";
			retry(sockfd);
		}else{
			setState(kConnected);
			if(connect_){
				newConnectionCallback_(sockfd);
			}else{
				// [读码思考] 连接已建立但 connect_ 已被 stop() 置假——
				// 为何仍要 close？“握手成功后立刻扔掉”会不会造成服务端看到奇怪的短连接？
				sockets::close(sockfd);
			}
		}
	}else{
		assert(state_==kDisConnected);
	}
		
}
void Connector::handleError(){
	LOG_ERROR<<"Connector::handleError state = "<<state_;
	if(state_==kConnecting){
		// [读码思考] handleError 无条件 retry，不像 handleWrite 那样区分“致命/可重试”错误——
		// 对端端口不存在（ECONNREFUSED）和网线被拔（ENETUNREACH）都靠退避重试合适吗？
		int sockfd=removeAndResetChannel();
		int err=sockets::getSocketError(sockfd);
		LOG_TRACE<<"SO_ERROR = "<<err<<strerror(err);
		retry(sockfd);
	}
}

void Connector::retry(int sockfd){
	sockets::close(sockfd);
	setState(kDisConnected);
	if(connect_){
		LOG_INFO<<"Connector::retry - Retrying to "<<serverAddr_.toIpPort()<<" in "<<retryDelayMs_<<" milliseconds.";
		// [读码思考] 重试延迟 500ms 起指数退避、封顶 30s——定时器回调为何绑 shared_from_this() 而不是 this？
		// 若 stop() 后对象已析构，这个已入队的定时器靠什么避免悬空调用？
		loop_->runAfter(retryDelayMs_/1000.0, 
				std::bind(&Connector::startInLoop ,shared_from_this()));
		retryDelayMs_=std::min(retryDelayMs_*2,kMaxRetryDelayMs);
		// [读码思考] 只保存“下次延迟”不保存 TimerId——stop() 后旧定时器仍会触发 startInLoop，
		// 靠 connect_==false 的再检查兜住。若把 TimerId 缓存下来 cancel 是否更干净？
	}else{
		LOG_DEBUG<<"do not connect";
	}
}
