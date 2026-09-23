#include "SocketOps.hpp"
#include "Classes.hpp"
#include "Logging.hpp"
#include "Endian.hpp"
#include <asm-generic/socket.h>
#include <cassert>
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <netinet/in.h>
namespace{
using SA=struct sockaddr;
// [读码思考] 匿名命名空间里的 setNonBlockAndCloseOnExec 只服务 VALGRIND/NO_ACCEPT4 回退路径——
// 生产路径完全用不到它。这份“休眠代码”靠什么保证长期不腐烂（编译通过但语义未测）？
#if VALGRIND|| defined (NO_ACCEPT4)//保证原子性,防止accept和fcntl之间exec
void setNonBlockAndCloseOnExec(int sockfd){
	// [读码思考] 回退路径用 fcntl 分别设 O_NONBLOCK 和 FD_CLOEXEC——
	// 这两步之间若发生 exec/fork，fd 会以何种状态泄漏给子进程？
	// 另外 FD_CLOEXEC 应该用 F_SETFD 还是 F_SETFL？这里是否用对了命令？
	int flags=::fcntl(sockfd,F_GETFL,0);
	flags|=O_NONBLOCKING;
	int ret=::fcntl(sockfd,F_SETFL,flags);

	flags=::fcntl(sockfd,F_GETFL,0);
	flags|=FD_CLOEXEC;
	ret=::fcntl(sockfd,F_SETFL,flags);
	(void)res;
	// [读码思考] ret 两次赋值却只 (void)res 消掉一个未命名变量——这里是否本来想 (void)ret？
	// FD_CLOEXEC 配 F_SETFL 是否本应 F_SETFD？编译器/运行时为何没把问题暴露出来？
}
//确保sockfd不会被子进程继承,当exec时直接关闭

#endif
}
const struct sockaddr* sockets::sockaddr_cast(const struct sockaddr_in6* addr)
{
  return static_cast<const struct sockaddr*>(implicit_cast<const void*>(addr));
}

struct sockaddr* sockets::sockaddr_cast(struct sockaddr_in6* addr)
{
  return static_cast<struct sockaddr*>(implicit_cast<void*>(addr));
}

const struct sockaddr* sockets::sockaddr_cast(const struct sockaddr_in* addr)
{
  // [读码思考] 只有 in6 的 cast 提供非 const 版本，in 的没有——
  // 是刻意限制“只允许写 in6”还是遗漏？谁真的需要可写 sockaddr*？
  return static_cast<const struct sockaddr*>(implicit_cast<const void*>(addr));
}

const struct sockaddr_in* sockets::sockaddr_in_cast(const struct sockaddr* addr)
{
  return static_cast<const struct sockaddr_in*>(implicit_cast<const void*>(addr));
}

const struct sockaddr_in6* sockets::sockaddr_in6_cast(const struct sockaddr* addr)
{
  return static_cast<const struct sockaddr_in6*>(implicit_cast<const void*>(addr));
}



int sockets::createNonblockingOrDie(sa_family_t family){
	// [读码思考] 为何优先用 SOCK_NONBLOCK|SOCK_CLOEXEC 在 socket() 时原子设置，
	// 而不是先建 fd 再用 fcntl 分两步？两步做法在多线程/exec 场景下会留下什么窗口？
#if(VALGRIND)
	int sockfd=::socket(family,SOCK_STREAM,IPPROTO_TCP);
	if(sockfd<0){
		LOG_SYSFATAL<<"createNonblockingOrDie()";
	}
	setNonBlockAndCloseOnExec(sockfd);
#else
	int sockfd=::socket(family,SOCK_STREAM|SOCK_NONBLOCK|SOCK_CLOEXEC,IPPROTO_TCP);
	if(sockfd<0){
		LOG_SYSFATAL<<"createNonblockingOrDie()";
	}
#endif
	return sockfd;
	// [读码思考] family 参数透传给 socket()——IPv6 socket 是否也能 accept IPv4 映射地址（v4-mapped）？
	// 若 listenAddr 是 v4 而 create 用了 AF_INET6，bind 会不会失败？
}

void sockets::bindOrDie(int sockfd,const struct sockaddr* addr){
	// [读码思考] bind 的长度参数写死 sizeof(*addr)（即 sizeof(sockaddr)=16）——
	// 传入 sockaddr_in6* 时实际需要 sizeof(sockaddr_in6)=28，长度从哪来才对？
	// 和 InetAddress::getSockAddr 的统一转出方式是否一致？
	int ret=::bind(sockfd, addr, sizeof(*addr));
	if(ret<0){
		LOG_SYSFATAL<<"bindOrDie()";
	}
}

void sockets::listenOrDie(int sockfd){
	// [读码思考] backlog 固定传 SOMAXCONN（128）——过大/过小分别有什么后果？
	// 高并发短连接场景下，这个值应不应该暴露成可配置？
	int ret=::listen(sockfd,SOMAXCONN);
	if(ret<0){
		LOG_SYSFATAL<<"listenOrDie()";
	}
}

int sockets::accept(int sockfd, struct sockaddr_in6 *addr){
	socklen_t len=static_cast<socklen_t>(sizeof(*addr));
#if VALGRIND||defined (NO_ACCEPT4)
	int connfd=::accept(sockfd,sockaddr_cast(addr),&len);
	setNonBlockAndCloseOnExec(sockfd);
#else
	int connfd=::accept4(sockfd,sockaddr_cast(addr),&len,SOCK_NONBLOCK|SOCK_CLOEXEC);
	// [读码思考] accept4 一步设置 NONBLOCK|CLOEXEC——和 createNonblockingOrDie 是同一类原子性考虑。
	// 若退回 accept()+fcntl，在高并发 accept 窗口里可能泄漏什么状态到 fork/exec？
#endif
	if(connfd<0){
		int savedErrno=errno;
		LOG_SYSFATAL<<"accept()";
		// [读码思考] 失败先 LOG_SYSFATAL �进 switch——若 FATAL 真的 abort，后面分类恢复的代码是死码？
		// 日志宏在“fatal”级别是否只打日志不退出？命名是否误导？
		switch (savedErrno) {
			// [读码思考] 为何 EAGAIN/ECONNABORTED/EINTR/EPERM/EMFILE 被归为“可恢复、只还原 errno 不 abort”？
			// 调用方（Acceptor）拿到这些错误后应分别如何处理？EMFILE 为何特殊？
			case EAGAIN:	
			case ECONNABORTED:
			case EINTR:
			case EPERM:
			case EMFILE:
				errno=savedErrno;
				break;
			// [读码思考] EINTR 被列为可恢复但上层 handleRead 不循环重试 accept——
			// 信号打断 accept 后这个连接会不会被永久丢弃？正确的重试责任在谁？
			case EBADF:
			case EFAULT:
			case EINVAL:
			case ENFILE:
			case ENOBUFS:
			case ENOMEM:
			case ENOTSOCK:
			case EOPNOTSUPP:
				LOG_FATAL<<"unexpect Error of accept()";
				break;
			default:
				LOG_FATAL<<"unknown error of accept()";
				break;
		}
	}
	return connfd;
}


int sockets::connect(int sockfd, const struct sockaddr *addr){
	// [读码思考] 这里 sizeof(*addr) 按 sockaddr（16 字节）传长度——
	// 若实际是 IPv6 地址（sockaddr_in6 更大），内核会不会截断？谁来保证传进来的指针真实类型与长度匹配？
	return ::connect(sockfd,addr,implicit_cast<socklen_t>(sizeof(*addr)));
}

ssize_t sockets::read(int sockfd, void *buf, size_t acount){
	return ::read(sockfd, buf, acount);
}

ssize_t sockets::readv(int sockfd, const struct iovec *iov, int iovcnt){
	return ::readv(sockfd, iov, iovcnt);
}

ssize_t sockets::write(int sockfd, const void *buf, size_t count){
	return ::write(sockfd,buf, count);
}

void sockets::close(int sockfd){
	// [读码思考] close 失败也 LOG_SYSFATAL——但 EINTR 时 fd 状态在 Linux 上是“已关闭”还是“未关闭”？
	// 二次 close 同一 fd 会不会误关后来被复用的 fd？错误处理会不会比错误本身更危险？
	if(::close(sockfd)<0){
		LOG_SYSFATAL<<"close()";
	}
}

void sockets::shutdownWrite(int sockfd){
	// [读码思考] shutdown 失败只 LOG_SYSERR 不 abort，和 close 的 OR_DIE 策略不同——
	// 为何半关闭失败可以吞掉，而 close 失败却要致命？对连接生命周期的影响差在哪？
	if(::shutdown(sockfd,SHUT_WR)<0){
		LOG_SYSERR<<"shutdownWrite()";
	}
}

void sockets::toIp(char *buf, size_t size, const struct sockaddr *addr){
	// [读码思考] 只判断 AF_INET 与否，把 AF_INET6 与“其它一切”都塞进 else——
	// 与 toIpPort 的分支风格相反（那里先看 AF_INET6）。两处约定是否应统一成“先判 v6”？
	if(addr->sa_family==AF_INET){
		assert(size>=INET_ADDRSTRLEN);
		const struct sockaddr_in*addr4=sockaddr_in_cast(addr);
		::inet_ntop(AF_INET,&addr4->sin_addr,buf,static_cast<socklen_t>(size));
		// [读码思考] inet_ntop 的 size 是缓冲区大小，返回写入长度或 nullptr——
		// 这里既不判断 nullptr 也不判断截断，toIp 的调用方如何知道 buf 可信？
	}else{
		assert(size>=INET6_ADDRSTRLEN);
		const struct sockaddr_in6* addr6=sockaddr_in6_cast(addr);
		::inet_ntop(AF_INET6,&addr6->sin6_addr,buf, static_cast<socklen_t>(size));
	}
	// [读码思考] else 分支默认当 IPv6 处理，没有对未知 sa_family 报错——
	// 传入 AF_UNIX 等其它族时会静默输出什么？调用方如何察觉？
}

void sockets::toIpPort(char *buf, size_t size, const struct sockaddr *addr){
	// [读码思考] IPv6 地址字符串本身含冒号，拼端口时为何要加 [] 包起来？
	// 若不加括号，toIpPort 的输出在解析回 host:port 时会出现什么歧义？
	if(addr->sa_family==AF_INET6){
		buf[0]='[';
		toIp(buf+1, size-1, addr);
		size_t end=::strlen(buf);
		const struct sockaddr_in6* addr6=sockaddr_in6_cast(addr);
		uint16_t port=networkToHost16(addr6->sin6_port);
		assert(size>end);
		snprintf(buf+end,size-end,"]:%u",port);
		return;
	}
	// [读码思考] IPv6 分支提前 return，IPv4 分支共享尾部代码——
	// 两种路径拼出的字符串格式不同（[v6]:port vs v4:port），上层日志/匹配逻辑如何兼容？
	toIp(buf, size, addr);
	size_t end=::strlen(buf);
	const struct sockaddr_in*addr4=sockaddr_in_cast(addr);
	uint16_t port=networkToHost16(addr4->sin_port);
	assert(size>end);
	snprintf(buf+end,size-end,":%u",port);

	// [读码思考] 先 toIp 再 strlen 找尾部拼端口——两次扫描、依赖 NUL 结尾，
	// 为何不直接一次 snprintf？assert(size>end) 在 NDEBUG 下失效后 snprintf 会不会截断？
}


void sockets::fromIpPort(const char*ip,uint16_t port,struct sockaddr_in*addr){
	// [读码思考] 不清零 sin_zero[8] 也几乎不影响 bind/connect——但严格来说该不该 memZero？
	// 哈希/比较整个 sockaddr_in 时未清零的 padding 会造成什么诡异差异？
	addr->sin_family=AF_INET;
	// [读码思考] inet_pton 失败只打日志不中止——和 bindOrDie 的“失败即死”策略为何不一致？
	// 地址解析失败对调用方来说是可恢复错误吗？
	addr->sin_port=hostToNetwork16(port);
	if(::inet_pton(AF_INET,ip,&addr->sin_addr)<=0){
		LOG_SYSERR<<"fromIpPort()";
	}
}
void sockets::fromIpPort(const char *ip, uint16_t port, struct sockaddr_in6 *addr){
	addr->sin6_family=AF_INET6;
	addr->sin6_port=hostToNetwork16(port);
	if(::inet_pton(AF_INET6,ip,&addr->sin6_addr)<=0){
		LOG_SYSERR<<"fromIpPort()"; 
	}
}

int sockets::getSocketError(int sockfd){
	// [读码思考] SO_ERROR 读取后内核会把错误状态清掉——为何 connect 结果判定要靠它，
	// 而不是看 connect() 的返回值？两次读 SO_ERROR 结果会不会不同？
	int optval;
	socklen_t optlen=static_cast<socklen_t>(sizeof(optval));
	if(::getsockopt(sockfd,SOL_SOCKET,SO_ERROR,&optval,&optlen)<0){
		return errno;
	}else{
		return optval;
	}
	// [读码思考] 读 SO_ERROR 不 clear，第二次读是否仍返回同一错误？
	// 非阻塞 connect 流程里若 handleWrite/handleError 都读一次，谁看到真实错误、谁看到 0？
	// [读码思考] getsockopt 失败返回 errno、成功返回内核错误码 optval——两种“错误”语义挤在返回值里，
	// 调用方怎么区分“查询失败”和“连接失败”？返回 0 又代表什么？
}

struct sockaddr_in6 sockets::getLocalAddr(int sockfd){
	// [读码思考] 无论 v4/v6 一律用 sockaddr_in6 接收 getsockname 结果——
	// IPv4 时内核只写 sockaddr_in 长度，剩余字节靠 memZero 清零保证安全吗？
	// 调用方再按 family 重解释时，哪几个字段可信？
	struct sockaddr_in6 localAddr;
	memZero(&localAddr, sizeof(localAddr));
	socklen_t addrlen=static_cast<socklen_t>(sizeof(localAddr));
	if(::getsockname(sockfd,sockaddr_cast(&localAddr),&addrlen)<0){
		LOG_SYSERR<<"getLocalAddr()";
	}
	return localAddr;
}

struct sockaddr_in6 sockets::getPeerAddr(int sockfd){
	// [读码思考] 失败时返回全零 sockaddr_in6 且只打日志——调用方能否与“真的 0.0.0.0:0”区分？
	// 返回 optional 或错误码是否更诚实？
	struct sockaddr_in6 peerAddr;
	memZero(&peerAddr,sizeof(peerAddr));
	socklen_t addrlen=static_cast<socklen_t>(sizeof(peerAddr));
	if(::getpeername(sockfd,sockaddr_cast(&peerAddr),&addrlen)<0){
		LOG_SYSERR<<"getPeerAddr()";
	}

	return peerAddr;
}

bool sockets::isSlefConnect(int sockfd){
	// [读码思考] 自连接（self-connect）具体是怎么发生的（源端口/目的端口碰撞）？
	// 为何不能把这种连接当作正常连接继续用，而要关掉重试？
	struct sockaddr_in6 localaddr=getLocalAddr(sockfd);
	struct sockaddr_in6 peeraddr=getPeerAddr(sockfd);
	// [读码思考] 这里判断 localaddr.sin6_family==AF_INET 却把内存当 sockaddr_in 重解释——
	// getLocalAddr 返回的是 sockaddr_in6 壳，真正的 v4 信息落在哪个偏移？靠什么保证没错位？
	if(localaddr.sin6_family==AF_INET){
		struct sockaddr_in* localaddr4=reinterpret_cast<struct sockaddr_in*>(&localaddr);
		struct sockaddr_in* peeraddr4=reinterpret_cast<struct sockaddr_in*>(&peeraddr);
		return localaddr4->sin_port==peeraddr4->sin_port&&localaddr4->sin_addr.s_addr==peeraddr4->sin_addr.s_addr;
	}else if(localaddr.sin6_family==AF_INET6){
		return localaddr.sin6_port==peeraddr.sin6_port&&
			memcmp(&localaddr.sin6_addr,&peeraddr.sin6_addr, sizeof(localaddr.sin6_addr))==0;
	}else{
		return false;
	}
}

