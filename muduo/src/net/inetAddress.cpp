// =============================================================================
// file: src/net/inetAddress.cpp
// module implementation: muduo.net.inetAddress
//
// 作用:
//   实现 InetAddress 的构造、地址转换和端口读取。
//
// 计划实现:
//   - 从 ip/port 构造不透明 sockaddr 存储
//   - fromSockAddr
//   - toIp / toIpPort / port / isIpv6
//   - 地址长度和存储边界检查
//
// TODO:
//   在此文件补全 InetAddress 的实现。
// =============================================================================

module muduo.net.inetAddress;
