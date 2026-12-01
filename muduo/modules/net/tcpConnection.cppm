// =============================================================================
// module: muduo.net.tcpConnection
// file:   modules/net/tcpConnection.cppm
//
// 作用:
//   表示一条已建立的 TCP 连接，管理连接状态、读写缓冲区、回调分发、
//   发送队列和关闭流程。
//
// 计划导出:
//   class TcpConnection;
//     - setConnectionCallback / setMessageCallback
//     - setWriteCompleteCallback / setCloseCallback
//     - send(string_view) / send(const void*, size_t) / send(Buffer*)
//     - shutdown() / forceClose()
//     - startRead() / stopRead()
//     - connectEstablished() / connectDestroyed()
//     - name / localAddress / peerAddress / connected / getLoop
//
// 依赖:
//   muduo.net.socket
//   muduo.net.channel
//   muduo.net.buffer
//   muduo.net.inetAddress
//   muduo.net.callbacks
//   muduo.net.eventLoop
//   C++ 标准库：<memory>、<atomic>、<string>
//
// 实现说明:
//   - 用 shared_ptr 管理，Channel::tie(shared_from_this()) 防止回调期间析构。
//   - 状态机：Connecting -> Connected -> Disconnecting -> Disconnected。
//   - 跨线程 send 通过 EventLoop::queueInLoop 切回 IO 线程。
//   - 输出缓冲区未写完时注册写事件，写完后再 shutdown。
//
// TODO:
//   补全类声明、状态枚举和成员布局。
// =============================================================================

export module muduo.net.tcpConnection;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
