// =============================================================================
// module: muduo.net.acceptor
// file:   modules/net/acceptor.cppm
//
// 作用:
//   监听 socket 的封装：创建监听 fd、注册读事件、循环 accept 新连接，
//   并把新 fd 交给 TcpServer。
//
// 计划导出:
//   class Acceptor;
//     - Acceptor(EventLoop*, const InetAddress& listenAddr, bool reusePort)
//     - setNewConnectionCallback(NewConnectionCallback)
//     - listen() / stop()
//     - listening()
//
// 依赖:
//   muduo.net.socket
//   muduo.net.channel
//   muduo.net.callbacks
//   muduo.net.inetAddress
//   muduo.net.eventLoop
//
// 实现说明:
//   - 只负责接受连接，不创建 TcpConnection。
//   - accept 循环需要处理 EAGAIN / EINTR。
//   - 新连接回调由 TcpServer 设置。
//
// TODO:
//   补全类声明和 accept 回调成员。
// =============================================================================

export module muduo.net.acceptor;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
