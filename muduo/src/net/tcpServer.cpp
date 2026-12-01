// =============================================================================
// file: src/net/tcpServer.cpp
// module implementation: muduo.net.tcpServer
//
// 作用:
//   实现 Acceptor、TcpConnection 和连接表的组装。
//
// 计划实现:
//   - 构造 Acceptor 并注册新连接回调
//   - newConnection：创建 TcpConnection、设置回调、加入连接表
//   - removeConnection：从连接表移除并销毁连接
//   - start / stop
//   - 连接名生成：name + id + peerAddr
//
// TODO:
//   在此文件补全 TcpServer 的实现。
// =============================================================================

module muduo.net.tcpServer;
