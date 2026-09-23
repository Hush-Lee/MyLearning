#include "InetAddress.hpp"
#include "Classes.hpp"
#include "Endian.hpp"
#include <SocketOps.hpp>
#include "Logging.hpp"
#include <netdb.h>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <netinet/in.h>
#include <string>
#include <string_view>
#include <sys/socket.h>
#include <SocketOps.hpp>

// [读码思考] 头文件声明了全局 sockaddr_cast，实现却只有 sockets:: 内的版本——
// 那条全局声明是否从未定义？链接器不会报错是因为无人调用吗？
#pragma GCC diagnostic ignored "-Wold-style-cast"//这段代码告诉编译器后面出现c风格转换不再报错
static const in_addr_t kInaddrAny= INADDR_ANY;
static const in_addr_t kInaddrLoopback = INADDR_LOOPBACK;
#pragma GCC diagnostic error "-Wold-style-cast"//这段代码告诉编译器再出现c风格转换不是警告而是直接报错
// [读码思考] 为何这两行静态常量要临时关掉 -Wold-style-cast，而项目其他地方要求隐式转换风格？
// INADDR_ANY/INADDR_LOOPBACK 的宏展开里有什么让编译器不满意？

// [读码思考] sizeof(InetAddress)==sizeof(sockaddr_in6)——多出来的尾部空间 IPv4 时是否未初始化？
// 跨网络 send 整个 addr6 会不会把栈上脏字节发出去？
static_assert(sizeof(InetAddress)==sizeof(struct sockaddr_in6),"InetAddress is same size as sockaddr_in");
static_assert(offsetof(sockaddr_in,sin_family)==0,"sin_family offset 0");
static_assert(offsetof(sockaddr_in6,sin6_family)==0,"sin6_family offset 0" );
static_assert(offsetof(sockaddr_in,sin_port)==2,"sin_port offset 2");
static_assert(offsetof(sockaddr_in6,sin6_port)==2,"sin6_port offset 2");

InetAddress::InetAddress(uint16_t portArg,bool loopbackOnly,bool ipv6){
	static_assert(offsetof(InetAddress,addr_)==0,"addr_ offset 0" );
	static_assert(offsetof(InetAddress, addr6_)==0,"addr6_ offset 0" );
	if(ipv6){
		memZero(&addr6_,sizeof(addr6_));
		addr6_.sin6_family = AF_INET6;
		addr6_.sin6_port = hostToNetwork16(portArg);
		// [读码思考] 不写 sin6_scope_id，默认 0——绑定链路本地地址（fe80::）会失败，
		// 为何构造函数不预留 scope 参数？setScopeId 事后补是否足够？
		in6_addr ip=loopbackOnly?in6addr_loopback:in6addr_any;
		// [读码思考] IPv6 分支用 in6addr_any/loopback 全局常量，IPv4 分支用 hostToNetwork32(INADDR_ANY)——
		// 为何不统一？INADDR_ANY=0 时字节序转换是否是空操作、还有没有必要转？
		addr6_.sin6_addr = ip;
		// [读码思考] IPv6 通配是 in6addr_any，是否开启双栈（v4-mapped）由 IPV6_V6ONLY 决定——
		// 网络库该默认 V6ONLY=1 还是 =0？这里完全不碰该选项，谁负责？
	}else{
		memZero(&addr_, sizeof(addr_));
		addr_.sin_family=AF_INET;
		// [读码思考] 不设置 sin_zero——memset 已覆盖，为何标准示例仍常显式置零？
		// 这与 fromIpPort 不 memZero 的差异是否暴露了不一致？
		// [读码思考] 端口和 IP 写入前都做了 host→network 转换——若漏掉会怎样？
		// 为什么“几乎所有 socket 地址字段”都要求网络字节序，而我们内存里的 port() 又要转回来？
		addr_.sin_port=hostToNetwork16(portArg);
		in_addr_t ip=loopbackOnly?kInaddrLoopback:kInaddrAny;
		addr_.sin_addr.s_addr=hostToNetwork32(ip);
		// [读码思考] INADDR_ANY/LOOPBACK 常量本身已是网络序宏，再 hostToNetwork32 是否双重转换？
		// 小端/大端机器上结果都对吗，还是“碰巧对”？
	}
}

InetAddress::InetAddress(std::string_view ip,uint16_t portArg,bool ipv6){
	// [读码思考] 靠字符串里有没有 ':' 自动猜 IPv4/IPv6——这种启发式在什么输入下会误判？
	// 与显式 ipv6 参数并存时，两者意图冲突谁优先？
	if(ipv6||strchr(ip.data(),':')){
		memZero(&addr6_,sizeof(addr6_));
		sockets::fromIpPort(ip.data(),portArg,&addr6_);
		// [读码思考] ip.data() 要求 NUL 结尾的 C 串，参数却是 string_view——
		// 若传入的 view 不以 0 结尾，fromIpPort/inet_pton 会不会越界读？契约如何强制？
	}else{
		memZero(&addr_, sizeof(addr_));
		sockets::fromIpPort(ip.data(),portArg,&addr_);
	}
}

std::string InetAddress::toIpPort()const{
	char buf[64];
	sockets::toIpPort(buf, sizeof(buf),getSockAddr());
	return buf;
}

std::string InetAddress::toIp()const{
	char buf[64];
	sockets::toIp(buf,sizeof(buf),getSockAddr());
	return buf;
}

uint32_t InetAddress::ipv4NetEndian()const{
	// [读码思考] 返回网络字节序 s_addr——调用方用于 map key 时跨主机可比吗？
	// 同机多进程比较“是否同一地址”该用 net 还是 host 字节序？
	assert(addr_.sin_family==AF_INET);
	return addr_.sin_addr.s_addr;
}

uint16_t InetAddress::port()const{
	// [读码思考] port() 转主机序、portNetEndian() 保网络序——
	// 同名近义两个接口，调用点选错只会让端口在日志里“看起来怪”，这类隐患如何用类型系统防住？
	return networkToHost16(portNetEndian());
}

// [读码思考] resolve 缓冲区为何是 thread_local 的 64KB，而不是栈上临时数组或堆分配？
// gethostbyname_r 的可重入性靠哪些参数共同保证？直接用 gethostbyname 会有什么竞态？
static thread_local char t_resolveBuffer[64 * 1024];
// [读码思考] 64KB thread_local 每线程一份——线程数很多时内存代价如何？
// 为何不每次 resolve 用栈/堆临时缓冲，或直接换 getaddrinfo？

bool InetAddress::resolve(std::string_view hostname, InetAddress *out){
	assert(out!=nullptr);
	// [读码思考] resolve 只支持 AF_INET（assert h_addrtype==AF_INET）——
	// 为何这里主动放弃 IPv6 域名解析？和构造函数里“看起来支持 IPv6”是否矛盾？
	struct hostent hent;
	struct hostent* he=nullptr;
	int herrno=0;
	memZero(&hent, sizeof(hent));
	int ret=gethostbyname_r(hostname.data(),&hent,t_resolveBuffer,sizeof(t_resolveBuffer), &he, &herrno);
	if(ret==0&&he!=nullptr){
		assert(he->h_addrtype==AF_INET&&he->h_length==sizeof(uint32_t));
		// [读码思考] resolve 成功后不填 port/family——out->addr_ 的 sin_family 等仍是调用方旧值，
		// 为何 resolve 语义是“只补 IP”？可否返回完整可用的 InetAddress？
		out->addr_.sin_addr=*reinterpret_cast<struct in_addr*>(he->h_addr);
		// [读码思考] resolve 只填 sin_addr、不改 sin_family/port——
		// 调用方若传入未构造好的 *out，resolve 后 family 可能是垃圾值，谁负责先初始化？
		return true;
	}else{
		if(ret){
			LOG_SYSERR<<"resolve()";
		}
		return false;
	}
}

void InetAddress::setScopeId(uint32_t scope_id){
	// [读码思考] scope_id 只对 IPv6 链路本地地址有意义——这里 IPv4 分支静默忽略、
	// 不报错也不日志，调用方传错 family 时如何察觉？
	if(family()==AF_INET6){
		addr6_.sin6_scope_id=scope_id;
	}
}
