// =============================================================================
// file: src/net/tcpConnection.cpp
// module implementation: muduo.net.tcpConnection
//
// 作用:
//   实现单条 TCP 连接的完整生命周期和收发逻辑。
//
// 计划实现:
//   - 状态机 Connecting / Connected / Disconnecting / Disconnected
//   - handleRead / handleWrite / handleClose / handleError
//   - send / sendInLoop：尝试直接写，剩余数据进入 outputBuffer
//   - shutdown / shutdownInLoop / forceClose
//   - connectEstablished / connectDestroyed
//   - Channel tie(shared_from_this()) 生命周期保护
//
// TODO:
//   在此文件补全 TcpConnection 的实现。
// =============================================================================

module muduo.net.tcpConnection;
