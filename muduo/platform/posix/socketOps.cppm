// =============================================================================
// module: muduo.platform.posix.socketOps
// file:   platform/posix/socketOps.cppm
//
// 作用:
//   封装 socket 相关 POSIX 系统调用，是整个库中允许直接接触
//   <sys/socket.h>、<netinet/in.h>、<arpa/inet.h> 的模块之一。
//
// 计划导出:
//   - createNonblockingSocket(bool ipv6)
//   - bindOrDie(int fd, const void* addr, std::uint32_t len)
//   - listenOrDie(int fd)
//   - accept(int fd, void* addr, std::uint32_t* len)
//   - connect(int fd, const void* addr, std::uint32_t len)
//   - read / write / readv
//   - shutdownWrite(int fd)
//   - setTcpNoDelay / setReuseAddr / setReusePort / setKeepAlive
//   - getSocketError / isSelfConnect / getLocalAddr / getPeerAddr
//   - makeAddress / addressToIp / addressToIpPort / addressPort / addressIsIpv6
//
// 依赖:
//   POSIX socket API；标准库 <cstdint>、<string>、<string_view>、<span>
//
// 实现说明:
//   - 地址统一用不透明的 sockaddr_storage + 长度表示，避免上层模块接触
//     sockaddr_in / sockaddr_in6。
//   - 返回错误时优先用 std::expected 或 errno，不抛异常的地方要明确注释。
//   - 非阻塞、CLOEXEC 在创建 socket/accept 时一次性设置。
//
// TODO:
//   补全上述函数声明；具体系统调用与错误处理留给实现阶段。
// =============================================================================

export module muduo.platform.posix.socketOps;

// 平台内部 API 统一放在 namespace muduo::platform 中。
export namespace muduo::platform {

// TODO: 在此声明并导出本模块的平台接口。

}  // namespace muduo::platform
