// =============================================================================
// file: src/net/poller/factory.cpp
// module implementation: muduo.net.poller.factory
//
// 作用:
//   实现具体 Poller 后端的编译期选择。
//
// 计划实现:
//   - 根据 MUDUO_POLLER_EPOLL / MUDUO_POLLER_POLL / MUDUO_POLLER_SELECT
//     条件 import 对应后端模块
//   - createPoller：返回 std::unique_ptr<Poller>
//   - 默认后端为 epoll
//
// TODO:
//   在此文件补全工厂实现。
// =============================================================================

module muduo.net.poller.factory;
