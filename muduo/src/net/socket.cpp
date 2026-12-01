// =============================================================================
// file: src/net/socket.cpp
// module implementation: muduo.net.socket
//
// 作用:
//   实现 Socket 的 fd 生命周期、bind/listen/accept、shutdown 和 socket 选项。
//
// 计划实现:
//   - 析构关闭 fd
//   - 移动构造 / 移动赋值
//   - bindAddress / listen / accept
//   - shutdownWrite
//   - setTcpNoDelay / setReuseAddr / setReusePort / setKeepAlive
//   - localAddress / peerAddress
//
// TODO:
//   在此文件补全 Socket 的实现。
// =============================================================================

module muduo.net.socket;
