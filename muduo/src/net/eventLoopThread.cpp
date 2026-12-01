// =============================================================================
// file: src/net/eventLoopThread.cpp
// module implementation: muduo.net.eventLoopThread
//
// 作用:
//   实现“在独立线程中创建并运行 EventLoop”的生命周期管理。
//
// 计划实现:
//   - startLoop：启动线程，等待 EventLoop 就绪后返回指针
//   - threadFunc：线程内构造 EventLoop、执行 initCallback、进入 loop
//   - 析构：quit + join
//   - condition_variable 同步 loop 就绪状态
//
// TODO:
//   在此文件补全 EventLoopThread 的实现。
// =============================================================================

module muduo.net.eventLoopThread;
