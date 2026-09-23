#pragma once
#include <cstdint>
#include <netinet/in.h>	
#include <sys/socket.h>
#include <string_view>
#include<SocketOps.hpp>

const struct sockaddr* sockaddr_cast(const struct sockaddr_in6* addr);
// [读码思考] 头文件里又单独声明了一个全局 sockaddr_cast——与 sockets::sockaddr_cast 同名不同命名空间，
// 调用点会不会解析到错误的重载？为何要重复声明？

class InetAddress{
public:
	// [读码思考] 整个类是值语义、可拷贝——与 Socket（独占 fd）的所有权模型形成对比。
	// 为何地址对象适合共享拷贝，而 fd 包装必须独占？
	explicit InetAddress(uint16_t port=0,bool loopbackOnly=false,bool ipv6=false);
	// [读码思考] 第一个构造用 port+标志位生成“通配/回环”监听地址，第二个用 ip 字符串——
	// 为何不提供统一的 factory（any/loopback/fromIp）？默认参数 port=0 的隐式 InetAddress{} 可能被误用吗？
	InetAddress(std::string_view ip,uint16_t port,bool ipv6=false);
	explicit InetAddress(struct sockaddr_in addr):addr_(addr){}
	explicit InetAddress(struct sockaddr_in6 addr):addr6_(addr){}
	// [读码思考] 从 sockaddr_in/in6 构造时直接拷进 union 对应成员——
	// 若 sockaddr_in 实际只写了 16 字节而 union 按 in6 布局读，未初始化的尾部会被谁读到？
	// 构造前是否需要 memZero？

	// [读码思考] family() 固定读 addr_.sin_family（v4 视角）——union 里两个 family 字段偏移相同才能这么写。
	// 若对象实际是 IPv6，这个读法靠什么保证不错位？
	sa_family_t family()const{return addr_.sin_family;}
	uint16_t port()const;
	std::string toIp()const;
	std::string toIpPort()const;
	// [读码思考] 没有 operator== / hash——连接表按地址去重、ACL 匹配怎么做？
	// 值语义对象却不可比较，是否限制了容器使用？
	// [读码思考] 没有 setPort/ip 修改接口（只 setSockAddrInet6/setScopeId）——
	// “构造后地址不可变”是有意的值对象设计吗？要复用对象改端口为何只能整体替换？
	// [读码思考] 无论实际是 IPv4 还是 IPv6，getSockAddr 一律按 sockaddr_in6* 转出——
	// 依赖了怎样的内存布局前提？内核拿到这个指针后如何正确区分 v4/v6？
	const struct sockaddr* getSockAddr()const{return sockets::sockaddr_cast(&addr6_);}
	// [读码思考] 只提供 const sockaddr*——bind/connect 需要的却是 const，但某些 API 要可写，
	// 为何不暴露非 const 版本？接口最小化 vs 调用方再 cast 的风险？
	void setSockAddrInet6(const struct sockaddr_in6&addr){addr6_=addr;}

	uint32_t ipv4NetEndian()const;
	// [读码思考] 只有 ipv4NetEndian，没有 ipv6NetEndian() 返回 in6_addr——
	// v6 一致性接口缺失是“当前只需 v4 比较”还是设计缺口？
	// [读码思考] portNetEndian 直接返回 addr_.sin_port（网络字节序），port() 再转主机序——
	// 为何接口要暴露“两种字节序”的版本？混用会埋下什么 bug？
	uint16_t portNetEndian()const{return addr_.sin_port;}
	static bool resolve(std::string_view hostname,InetAddress*out);
	// [读码思考] resolve 返回 bool+出参，而不是返回 optional<InetAddress>——
	// 这个 C 风格接口在现代 C++ 里换 optional/expected 会更安全吗？调用方最常见的误用是什么？


	void setScopeId(uint32_t scope_id);
private:
	// [读码思考] 用 union 同时容纳 sockaddr_in / sockaddr_in6，而不是只存 sockaddr_storage——
	// 这样写省了什么、又把哪些不变量交给调用方保证？写错 family 会发生什么？
	union{
		struct sockaddr_in addr_;
		struct sockaddr_in6 addr6_;
	};
};
