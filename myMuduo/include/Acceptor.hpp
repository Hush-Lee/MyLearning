#pragma once
#include <Classes.hpp>
#include <Channel.hpp>
#include <Socket.hpp>
#include <functional>
class InetAddress;
class EventLoop;
// [读码思考] 前置声明 InetAddress/EventLoop，头文件不直接 include 它们——
// 什么情况下必须前置声明而不是 #include？对编译依赖和编译时间的影响是什么？
// [读码思考] Acceptor 固定挂在传入的 EventLoop（通常是 baseLoop/mainReactor）上——
// 为何 accept 不做多线程负载均衡？多 Acceptor 绑不同 loop 的模式与当前单点瓶颈如何取舍？
class Acceptor:noncopyable{
public:
	using NewConnectionCallback=std::function<void(int sockfd,const InetAddress&)>;
	// [读码思考] 为何不把 sockfd 直接塞进 Socket 再传（unique_ptr<Socket>）？
	// 裸 int 交接迫使上层立刻包装，是否存在 fd 泄漏窗口？
	// [读码思考] 回调把裸 connfd 交给上层（TcpServer）——为何不在 Acceptor 里直接建 TcpConnection？
	// 这个所有权交接点（谁负责 close/包装 connfd）约定不清会怎样？
	Acceptor(EventLoop* loop,const InetAddress&listenAddr,bool reuseport);
	~Acceptor();
	// [读码思考] 析构不 stop/listen 状态复位——若 TcpServer 销毁前忘记 disableListening，
	// 残留的 listen fd 被 close 后客户端连入会得到 RST 还是挂起？
	void setNewConnectionCallback(const NewConnectionCallback&cb){
		newConnectionCallback_=cb;
	}
	// [读码思考] 回调可随时重设——若 handleRead 执行中途回调被换掉（可能吗，同线程？），
	// 新旧回调谁该拿走 connfd？线程安全约定是什么？
	void listen();
	// [读码思考] listening_ 只在 listen() 置真、从不置假——它防的是什么误用？
	// 与 Channel 的 isReading 状态是否重复？
	bool listening(){
		return listening_;
	}

private:
	// [读码思考] 只有 handleRead 一个事件回调，没有 handleWrite/handleError——
	// listen fd 会触发 EPOLLERR 吗？若会，错误如何上报？
	void handleRead();
	// [读码思考] handleRead 是唯一事件入口且无锁——Channel 回调绑定用 std::bind(this) 裸指针，
	// 若 Acceptor 先于 Channel 从 poller 摘除前析构会怎样？disableAll/remove 在析构里的顺序为何关键？
	EventLoop* loop_;
	// [读码思考] loop_ 裸指针不持所有权——EventLoop 先死会留下悬挂 Channel 回调，
	// 生命周期约定（loop 必须活得比 Acceptor 长）写在哪里？
	// 为何 idleFd_ 不也套一层 RAII？它和 listen fd 的生命周期有何不同？
	Socket acceptSocket_;
	// [读码思考] acceptChannel_ 与 acceptSocket_ 生命周期绑定但成员顺序“先 Socket 后 Channel”——
	// C++ 成员析构顺序与声明顺序相反，这个顺序对“先摘 Channel 再关 fd”是否恰好正确？
	Channel acceptChannel_;
	NewConnectionCallback newConnectionCallback_;
	bool listening_;
	// [读码思考] idleFd_ 是一个预先 open("/dev/null") 占住的 fd，它存在的唯一目的是什么？
	// 若没有它，accept 遇到 EMFILE 时事件循环会陷入怎样的恶性循环？
	int idleFd_;
};
