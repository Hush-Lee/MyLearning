// =============================================================================
// file: src/net/eventLoop.cpp
// module implementation: muduo.net.eventLoop
//
// 作用:
//   实现反应堆循环、跨线程任务队列、唤醒 fd 和定时器驱动。
//
// 计划实现:
//   - 构造 Poller、TimerQueue、wakeup channel
//   - loop：poll -> 分发 Channel -> 执行到期定时器 -> 执行 pending functors
//   - runInLoop / queueInLoop
//   - runAt / runAfter / runEvery / cancel
//   - updateChannel / removeChannel / hasChannel
//   - 线程局部 EventLoop 指针
//
// TODO:
//   在此文件补全 EventLoop 的实现。
// =============================================================================

module muduo.net.eventLoop;
