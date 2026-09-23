#pragma once
#include "Classes.hpp"
#include "InetAddress.hpp"
#include <memory>
#include <functional>

class Channel;
class InetAddress;
class EventLoop;
// [读码思考] Connector 被设计为“只能在 EventLoop 线程操作，跨线程靠 queueInLoop 转发”——
// 与直接给方法加锁相比，这种线程模型对调用方的约束更松还是更紧？
// [读码思考] Connector 为何继承 enable_shared_from_this，而不是像 Acceptor 一样做普通对象？
// 重连定时器回调里若捕获裸 this，对象提前析构会怎样？
class Connector : noncopyable,
		public std::enable_shared_from_this<Connector>{
public:
	using NewConnectionCallback=std::function<void(int sockfd)>;
	// [读码思考] 与 Acceptor::NewConnectionCallback 同名不同签名——
	// 用 using 别名分散定义，跨组件回调误绑定能否在编译期发现？
	Connector(EventLoop*loop,const InetAddress&serverAddr);
	// [读码思考] 析构函数 assert(!channel_)——为何要求外部必须先 stop()/等到 channel 清空？
	// 若在 connecting 中途直接销毁 Connector（未 stop），谁来关那个 fd？
	~Connector();
	void setNewConnectionCallback(const NewConnectionCallback& cb){
		newConnectionCallback_=std::move(cb);
	}
	// [读码思考] 回调签名只给 sockfd、不给 InetAddress——
	// 上层 TcpClient 如何知道对端是谁？与 Acceptor 的 (sockfd, addr) 不对称是有意设计吗？
	void start();
	void restart();
	// [读码思考] start() 内部 connect_=false 却命名 start——真实置 true 的只有 restart()，
	// TcpClient 首次连接到底该调哪个？这个布尔初值是不是写反了？
	// [读码思考] Connector 只被 TcpClient 使用、不服务端 Acceptor 路径——
	// 为何客户端建连要单独一套状态机+定时器，而服务端 accept 是同步一次完成的？
	// 这种不对称的根源是 TCP 客户端 connect 的什么语义？
	void stop();
	const InetAddress& serverAddress()const{return serverAddr_;}
	// [读码思考] 只读暴露 serverAddr_ 引用，却不能中途改目标地址——
	// 要换服务器只能新建 Connector？对连接池/故障转移场景够用吗？
private:
	// [读码思考] 三态状态机（kDisConnected/kConnecting/kConnected）各自允许哪些事件？
	// 若去掉状态字段、只靠 channel_ 是否为空来判断，会在哪些竞态下误判？
	enum States{kDisConnected,kConnecting,kConnected};
	static const int kMaxRetryDelayMs=30*1000;
	static const int kInitRetryDelayMs=500;
	// [读码思考] 重试间隔 500ms 起步、翻倍封顶 30s——为何不立即重试？
	// 对“服务端短暂重启”与“永久宕机”两种故障，这套退避各要多久才恢复/才放弃？
	void setState(States s){state_=s;}
	// [读码思考] setState 无迁移合法性校验——能否用断言挡掉 kConnected→kConnecting 等非法跳转？
	// [读码思考] setState 无合法性校验（任意跳转都允许）——状态机靠“写代码的人自觉”维持，
	// 能否用断言或转移表把 kConnected→kConnecting 这类非法迁移挡在编译期/调试期？
	void startInLoop();
	void stopInLoop();
	void connect();
	void connecting(int sockfd);
	void handleWrite();
	void handleError();
	void retry(int sockfd);
	// [读码思考] 没有 timeout 定时器兜住“一直 EINPROGRESS 却无事件”的黑洞连接——
	// 弱网下 connecting 挂死如何超时失败？当前是否完全依赖内核 TCP 定时器？
	int removeAndResetChannel();
	// [读码思考] resetChannel 单独拆出来且只被 queueInLoop 调用——
	// 为何销毁 Channel 必须延迟到当前事件回调栈之外？与 Channel 被 poller 持有指针有何关系？
	void resetChannel();

	EventLoop *loop_;
	InetAddress serverAddr_;
	// [读码思考] 同时存在 connect_（用户意愿）和 state_（实际状态）两个字段——
	// 能否合并成一个？区分“想不想连”和“连到哪一步”对 stop/restart 的语义为何重要？
	bool connect_;
	States state_;
	std::unique_ptr<Channel>channel_;
	NewConnectionCallback newConnectionCallback_;
	// [读码思考] retryDelayMs_ 不做随机抖动（jitter）——大量客户端同时重连会不会踩出惊群？
	// 退避曲线与抖动如何配合才更适合真实网络？
	int retryDelayMs_;

};
