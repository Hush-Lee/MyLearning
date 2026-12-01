// =============================================================================
// file: platform/posix/socketOps.cpp
// module implementation: muduo.platform.posix.socketOps
//
// 作用:
//   实现 socketOps.cppm 中声明的 socket 系统调用封装。
//
// 计划实现:
//   - createNonblockingSocket / bindOrDie / listenOrDie / accept / connect
//   - read / write / readv / shutdownWrite
//   - setTcpNoDelay / setReuseAddr / setReusePort / setKeepAlive
//   - getSocketError / isSelfConnect / getLocalAddr / getPeerAddr
//   - makeAddress / addressToIp / addressToIpPort / addressPort / addressIsIpv6
//
// 注意:
//   这是整个库中允许直接包含 <sys/socket.h>、<netinet/in.h>、
//   <arpa/inet.h> 的实现文件之一。
//
// TODO:
//   在此文件补全系统调用实现。
// =============================================================================

module muduo.platform.posix.socketOps;
