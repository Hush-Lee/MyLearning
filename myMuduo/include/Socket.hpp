#pragma once
#include "Classes.hpp"
struct tcp_info;
class InetAddress;


// [读码思考] Socket 只包 fd，不包协议族/地址——它和 InetAddress、SocketOps 三者的职责分界
// 是“对象-值-自由函数”这样的分层吗？对比 asio::ip::tcp::socket 一体式设计有何利弊？
class Socket:noncopyable{
public:
	// [读码思考] 构造函数直接接管裸 fd 的所有权，析构里 close——若允许拷贝会发生什么？
	// 为何用 noncopyable 而不是支持移动语义（move）？什么场景下移动会更合适？
	explicit Socket(int sockfd):sockfd_(sockfd){}
	// [读码思考] explicit 只防“int 隐式转 Socket”，但 valid fd 与 -1 都能构造——
	// 为何不校验 sockfd>=0？失败的 accept 返回 -1 时若误包一层会怎样？
	// [读码思考] explicit 只防“int 隐式转 Socket”，但 valid fd 与 -1 都能构造——
	// 为何不校验 sockfd>=0？失败的 accept 返回 -1 时若误包一层会怎样？
	~Socket();
	int fd(){return sockfd_;}
	// [读码思考] fd() 把受保护的 sockfd_ 直接暴露——调用方拿到裸 fd 后可以任意 ::close/setsockopt，
	// RAII 封装是否被架空？对比只给 const fd 访问的利弊？
	bool getTcpInfo(struct tcp_info*)const;
	bool getTcpInfoString(char* buf,int len)const;
	void bindAddress(const InetAddress& localAddr);
	void listen();
	// [读码思考] accept 为何把对端地址写到出参指针里，而不是直接返回 InetAddress？
	// 返回值只给 connfd、地址走 out-param，和返回 pair/optional 比有何利弊？
	int accept(InetAddress*peerAddr);
	void shutdownWrite();
	// [读码思考] shutdownWrite 只关写半关（SHUT_WR）而不 close——
	// 半关闭在“发完请求等响应”协议里为何比直接 close 更正确？直接 close 会丢什么？
	void setTcpNoDelay(bool on);
	void setReuseAddr(bool on);
	void setReusePort(bool on);
	void setKeepAlive(bool on);
	// [读码思考] 四个 set* 全是“设置 socket 选项”的重复样板（setsockopt+int on）——
	// 为何不抽一个 setOption(level,name,bool)？现在这样对可读性/可扩展性各有什么影响？
private:
	const int sockfd_;
};
