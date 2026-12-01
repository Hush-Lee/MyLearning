// =============================================================================
// file: src/net/acceptor.cpp
// module implementation: muduo.net.acceptor
//
// 作用:
//   实现监听 socket 的创建、bind/listen、accept 循环和回调分发。
//
// 计划实现:
//   - 创建非阻塞监听 socket 并设置 SO_REUSEADDR / SO_REUSEPORT
//   - 注册 acceptChannel 读事件
//   - handleRead：循环 accept，处理 EAGAIN / EINTR
//   - listen / stop
//
// TODO:
//   在此文件补全 Acceptor 的实现。
// =============================================================================

module muduo.net.acceptor;
