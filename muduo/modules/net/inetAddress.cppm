// =============================================================================
// module: muduo.net.inetAddress
// file:   modules/net/inetAddress.cppm
//
// 作用:
//   封装 IPv4 / IPv6 地址和端口，向上层提供与平台无关的地址类型。
//
// 计划导出:
//   class InetAddress;
//     - InetAddress(std::string_view ip, uint16_t port, bool ipv6 = false)
//     - static fromSockAddr(const void* addr, uint32_t len)
//     - toIp() / toIpPort() / port() / isIpv6() / valid()
//     - sockaddr() / sockaddrLength()   // 不透明视图，仅供平台模块使用
//
// 依赖:
//   C++ 标准库：<array>、<string>、<string_view>、<cstdint>
//   平台模块：muduo.platform.posix.socketOps（内部实现使用）
//
// 实现说明:
//   - 成员只保存不透明 sockaddr_storage 字节数组与长度，
//     公共模块不包含 <netinet/in.h>。
//   - TcpServer / Acceptor 使用它描述监听地址和客户端地址。
//
// TODO:
//   补全类声明与不透明存储布局。
// =============================================================================

export module muduo.net.inetAddress;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
