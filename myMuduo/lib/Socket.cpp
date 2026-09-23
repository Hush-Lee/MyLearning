#include "Socket.hpp"
#include "Classes.hpp"
#include "SocketOps.hpp"
// [读码思考] Socket.cpp 同时依赖 SocketOps 与 inet_ntop 级系统头——
// 为何 setsockopt 直接 :: 调用而不进 SocketOps？“薄封装”边界在这份文件里一致吗？
#include "InetAddress.hpp"
#include "Logging.hpp"
#include <asm-generic/socket.h>
#include <cstdio>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netinet/tcp.h>
// [读码思考] setsockopt 一族返回值全部忽略（setTcpNoDelay/ReuseAddr/KeepAlive）——
// 与 setReusePort 的 LOG_SYSERR 对比，错误处理标准为何不统一？生产环境排查选项失效时够用吗？

Socket::~Socket(){
	// [读码思考] 析构无条件 close——若 fd 已被 shutdownWrite 或外部手动 close 会怎样？
	// 为何这里不把 sockfd_ 置为 -1 做防重入？和 fd 的独占所有权假设有什么关系？
	sockets::close(sockfd_);
}

bool Socket::getTcpInfo(struct tcp_info* tcpi)const{
	// [读码思考] 为何要 memZero 再 getsockopt，并且用 len==0 判断成功而不是看返回值字符串？
	// TCP_INFO 是 Linux 特有扩展——跨平台移植时这个接口该怎么隔离？
	socklen_t len=sizeof(*tcpi);
	memZero(tcpi,len);
	return ::getsockopt(sockfd_,SOL_TCP, TCP_INFO, tcpi, &len)==0;
}
bool Socket::getTcpInfoString(char *buf,int len)const{
	// [读码思考] len 过小时 snprintf 截断、仍返回 ok——调用方如何知道字符串不完整？
	// 为何不返回实际需要的长度（snprintf 的返回值）？
	struct tcp_info tcpi;
	bool ok=getTcpInfo(&tcpi);
	if(ok){
		// [读码思考] 只导出重传/RTT/cwnd 等一部分字段，且硬编码进 snprintf 格式——
		// 新增字段要改这个函数，是否违背开闭？返回 bool+调用方 buffer 又是 C 风格，为何不直接返回 string？
		snprintf(buf,len,"unrecovered=%u  rto=%u ato=%u snd_mss=%u rcv_mss=%u"
			// [读码思考] 格式串字段与实参顺序是否一一对应（retransmits 起头但字面 unrecovered）？
			// 运维靠这行日志判断重传/拥塞时，错位一个参数会怎样误导？
				"lost=%u retrans=%u rtt=%u rttvar=%u ssthresh=%u cwnd=%u total_retrans=%u",
				tcpi.tcpi_retransmits,
				tcpi.tcpi_rto,
				tcpi.tcpi_ato,
				tcpi.tcpi_snd_mss,
				tcpi.tcpi_rcv_mss,
				tcpi.tcpi_lost,
				tcpi.tcpi_retrans,
				tcpi.tcpi_rtt,
				tcpi.tcpi_rttvar,
				tcpi.tcpi_snd_ssthresh,
				tcpi.tcpi_snd_cwnd,
				tcpi.tcpi_total_retrans);
	}
	return ok;
}

void Socket::bindAddress(const InetAddress& addr){
	// [读码思考] bind 失败直接 OrDie 进程退出——对一个网络库来说是否过激？
	// 端口占用是运维期常见错误，调用方有没有机会感知并换端口/报错给用户？
	sockets::bindOrDie(sockfd_,addr.getSockAddr());
}

void Socket::listen(){
	// [读码思考] listen() 无参数、backlog 写死在 SocketOps——
	// 想调大 backlog 只能改库代码，是否违背“Socket 是 fd 的可配置包装”？
	sockets::listenOrDie(sockfd_);
}

int Socket::accept(InetAddress*peeraddr){
	// [读码思考] 这里无条件用 sockaddr_in6 接对端地址——IPv4 连接进来时内核写的是什么？
	// 为何不按 listen socket 的 family 分别用 sockaddr_in / sockaddr_in6？
	struct sockaddr_in6 addr;
	memZero(&addr, sizeof(addr));
	int connfd=sockets::accept(sockfd_, &addr);
	if(connfd>=0){
		peeraddr->setSockAddrInet6(addr);
	}
	return connfd;
	// [读码思考] 失败时 peeraddr 不被写入、保持调用方原值——
	// 出参“部分写入”的约定如何文档化？调用方误读旧值会怎样？
}

void Socket::shutdownWrite(){
	// [读码思考] shutdownWrite 成功后 sockfd_ 仍可读/可写（已关写）——
	// 析构仍会 close。半关闭状态再 shutdownWrite/close 一次会怎样？接口幂等吗？
	sockets::shutdownWrite(sockfd_);
}

void Socket::setTcpNoDelay(bool on){
	// [读码思考] TCP_NODELAY 关闭 Nagle 算法——对交互式小包（如聊天/游戏）是优化，
	// 对大量小写合并成大包的场景是否反而变差？该在何种连接上开启？
	int optval = on? 1 : 0;
	::setsockopt(sockfd_,IPPROTO_TCP,TCP_NODELAY, &optval,static_cast<socklen_t>(sizeof(optval)));
}

void Socket::setReuseAddr(bool on){
	// [读码思考] SO_REUSEADDR 允许 bind 处于 TIME_WAIT 的地址——重启服务时为何几乎必开？
	// 它会不会带来安全副作用（如劫持知名端口）？和 SO_REUSEPORT 的语义边界在哪？
	int optval = on? 1 : 0;
	::setsockopt(sockfd_, SOL_SOCKET, SO_REUSEADDR, &optval,static_cast<socklen_t>(sizeof(optval)));
}

void Socket::setReusePort(bool on){
	// [读码思考] SO_REUSEADDR 与 SO_REUSEPort 分别解决什么问题？
	// 多进程/多线程同时 bind 同一端口做负载均衡时，只开 REUSEADDR 够不够？
#ifdef SO_REUSEPORT
	int optval = on ? 1 : 0;
	int ret = ::setsockopt(sockfd_, SOL_SOCKET,SO_REUSEPORT, &optval,static_cast<socklen_t>(sizeof(optval)));

	if(ret<0&&on){
		LOG_SYSERR<<"SO_REUSEPORT failed";
	}
#else
	if(on){
		LOG_ERROR<<"SO_REUSEPORT is not supported";
	}
#endif
}

void Socket::setKeepAlive(bool on){
	// [读码思考] 不配置 keepalive 的 idle/intvl/cnt（需改 /proc 或 TCP_KEEPIDLE 等）——
	// 仅开开关对长连接保活几乎无感，是否应封装三个参数？
	// [读码思考] SO_KEEPALIVE 只是打开内核探测开关（默认 2h 周期）——
	// 对需要快速感知死连接的应用够用吗？应用层心跳和它各有什么优劣？
	int optval = on ? 1 : 0 ;
	::setsockopt(sockfd_,SOL_SOCKET,SO_KEEPALIVE, &optval, static_cast<socklen_t>(sizeof(optval)));

}


