// =============================================================================
// module: muduo.net.socket
// file:   modules/net/socket.cppm
//
// 作用:
//   socket 文件描述符的 RAII 拥有者，封装 bind / listen / accept 以及常见
//   socket 选项，供 Acceptor 和 TcpConnection 使用。
//
// 计划导出:
//   class Socket;
//     - explicit Socket(int fd)
//     - 析构关闭 fd；可移动、不可复制
//     - bindAddress(const InetAddress&)
//     - listen()
//     - accept(InetAddress* peerAddr)
//     - shutdownWrite()
//     - setTcpNoDelay / setReuseAddr / setReusePort / setKeepAlive
//     - localAddress() / peerAddress()
//
// 依赖:
//   muduo.net.inetAddress
//   muduo.platform.posix.socketOps
//   muduo.platform.posix.systemOps
//
// 实现说明:
//   - 所有系统调用都委托给 platform 模块。
//   - 移动语义用于把 accept 得到的 fd 交给 TcpConnection 管理。
//
// TODO:
//   补全类声明和移动语义声明。
// =============================================================================

export module muduo.net.socket;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
