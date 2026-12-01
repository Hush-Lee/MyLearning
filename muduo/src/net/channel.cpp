// =============================================================================
// file: src/net/channel.cpp
// module implementation: muduo.net.channel
//
// 作用:
//   实现 Channel 的事件注册、事件分发和生命周期保护。
//
// 计划实现:
//   - 取消/注册读、写、错误、关闭事件
//   - handleEvent：tie 加锁后分发回调
//   - update：通知 EventLoop 更新 Poller
//   - remove：从 EventLoop/Poller 移除
//   - eventsToString 调试输出
//
// TODO:
//   在此文件补全 Channel 的实现。
// =============================================================================

module muduo.net.channel;
