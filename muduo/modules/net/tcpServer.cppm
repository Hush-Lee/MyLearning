// =============================================================================
// module: muduo.net.tcpServer
// file:   modules/net/tcpServer.cppm
//
// 作用:
//   把 Acceptor、TcpConnection 和连接表组装成一个可用的 TCP 服务器。
//
// 计划导出:
//   class TcpServer;
//     - TcpServer(EventLoop*, const InetAddress& listenAddr, string name)
//     - setConnectionCallback / setMessageCallback / setWriteCompleteCallback
//     - start() / stop()
//     - getLoop() / name()
//
// 依赖:
//   muduo.net.acceptor
//   muduo.net.tcpConnection
//   muduo.net.callbacks
//   muduo.net.inetAddress
//   muduo.net.eventLoop
//   C++ 标准库：<unordered_map>、<memory>、<string>
//
// 实现说明:
//   - 当前版本只使用一个 EventLoop。
//   - 新连接创建 TcpConnection，设置回调后放入 connections_。
//   - 连接关闭时从表中移除；连接名建议为 name + id + peerAddr。
//   - 后续可增加 EventLoopThreadPool 支持多 IO 线程。
//
// TODO:
//   补全类声明和连接表成员。
// =============================================================================

export module muduo.net.tcpServer;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
