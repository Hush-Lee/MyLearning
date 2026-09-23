#pragma once

// [读码思考] SocketOps 是纯自由函数集、无类状态——与 Socket（RAII 管 fd）并存时，
// 职责边界如何划分？哪些操作必须挂在对象上，哪些只该是底层工具？
#include <cstddef>
#include <cstdint>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>
namespace sockets {
// [读码思考] 全部是 C 风格出参/返回值，没有 RAII、没有 expected/optional——
// 作为与内核的“最外层边界”，薄而稳定是否比现代封装更重要？
// [读码思考] 为何把 bind/listen/accept/connect 等系统调用单独抽到 sockets 命名空间，
// 而不是全部写进 Socket 类？这样分层对比“一个类包打天下”好在哪里、差在哪里？

// [读码思考] 函数名里的 OrDie（bindOrDie/listenOrDie/createNonblockingOrDie）暗示了怎样的错误处理策略？
// 哪些失败适合“直接致命退出”，哪些必须向上返回错误码？边界怎么划？
int createNonblockingOrDie(sa_family_t family);
int connect(int sockfd, const struct sockaddr *addr);
// [读码思考] connect 不处理非阻塞语义（不区分 EINPROGRESS），完全透传返回值——
// 为何这层不封装“非阻塞 connect 状态机”，而交给 Connector？分层的依据是什么？
void bindOrDie(int sockfd,const struct sockaddr* addr);
void listenOrDie(int sockfd);
// [读码思考] 命名 OrDie 的三个函数失败即 LOG_SYSFATAL——库代码替调用方决定“进程不可继续”，
// 对嵌入到大服务里的场景是否过激？muduo 原版是否也如此？
// [读码思考] accept 唯一用 sockaddr_in6 出参、其余接口用 sockaddr*——
// 接口不统一是刻意（总是给 in6 让调用方 setSockAddrInet6）还是疏漏？
int accept(int sockfd,struct sockaddr_in6* addr);
ssize_t read(int sockfd,void *buf,size_t acount);
ssize_t readv(int sockfd,const struct iovec *iov,int iovcnt);
ssize_t write(int sockfd,const void *buf,size_t count);
// [读码思考] write 不循环写完短写——发送大包时上层 TcpConnection 如何配合 outputBuffer 重试？
// 短写责任划在 SocketOps 还是上层？
// [读码思考] read/readv/write 在这里几乎是一层透传，没有统一重试 EINTR、也不处理短写——
// 这些“脏活”本该在哪一层做？SocketOps 保持薄封装、把语义留给上层是刻意的吗？
void close(int sockfd);
void shutdownWrite(int sockfd);

void toIpPort(char*buf,size_t size,const struct sockaddr* addr);
// [读码思考] 未提供 toIpPort(std::string&) 的重载——InetAddress::toIpPort 自己开 64 字节栈缓冲，
// 若未来有超长 IPv6+scope 的可读形式，64 够不够？容量契约写在哪？

void toIp(char* buf,size_t size,const struct sockaddr* addr);
// [读码思考] toIp 只转地址、toIpPort 带端口，二者都要求调用方自备缓冲区——
// 缓冲区过小会截断还是 assert 失败？接口为何不返回 std::string 管生命周期？

void fromIpPort(const char*ip,uint16_t port,struct sockaddr_in* addr);
void fromIpPort(const char*ip,uint16_t port,struct sockaddr_in6* addr);
// [读码思考] fromIpPort 只认数字点分/冒号十六进制，不做域名解析——
// resolve 与 fromIpPort 职责拆开，调用方最常见的“host 或 IP”输入该走哪条路径组合？

// [读码思考] getSocketError 读 SO_ERROR——它和 connect/accept 的返回 errno 是什么关系？
// 何时必须走 SO_ERROR 才能拿到真实错误，而不是信 syscall 返回值？
int getSocketError(int sockfd);

const struct sockaddr* sockaddr_cast(const struct sockaddr_in* addr);
const struct sockaddr* sockaddr_cast(const struct sockaddr_in6* addr);
struct sockaddr* sockaddr_cast(struct sockaddr_in6*addr);
const struct sockaddr_in* sockaddr_in_cast(const struct sockaddr* addr);
const struct sockaddr_in6* sockaddr_in6_cast(const struct sockaddr* addr);
// [读码思考] 一组 sockaddr_cast 重载做“安全”类型擦除——和裸 reinterpret_cast 比，
// 这里用 implicit_cast<void*> 中转一层防住了什么误用？又防不住什么？

struct sockaddr_in6 getLocalAddr(int sockfd);
struct sockaddr_in6 getPeerAddr(int sockfd);
// [读码思考] 返回值类型写死 sockaddr_in6（按值返回大结构）——
// 为何不用 InetAddress 或 optional 包装？与“v4 也塞进 in6 壳”的策略是否一致？
// [读码思考] isSlefConnect（自连接检测）会在什么异常场景下被触发？
// 为何主动关闭连接的路径上需要专门识别“自己连自己”？
bool isSlefConnect(int sockfd);
}
// [读码思考] 整个 sockets 命名空间是“可测试的系统调用间接层”吗？
// 若要 mock 网络错误（EMFILE/EINPROGRESS）做单元测试，当前设计缺什么？
