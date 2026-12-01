// =============================================================================
// module: muduo.net.eventLoop
// file:   modules/net/eventLoop.cppm
//
// 作用:
//   反应堆（Reactor）核心。负责驱动 Poller、分发 Channel 事件、执行跨线程
//   任务队列、运行定时器，并通过 eventfd 实现跨线程唤醒。
//
// 计划导出:
//   class EventLoop;
//     - loop() / quit()
//     - runInLoop(Functor) / queueInLoop(Functor)
//     - runAt / runAfter / runEvery / cancel(TimerId)
//     - wakeup()
//     - updateChannel / removeChannel / hasChannel
//     - assertInLoopThread / isInLoopThread
//     - static getEventLoopOfCurrentThread()
//
// 依赖:
//   muduo.net.poller
//   muduo.net.poller.factory
//   muduo.net.timerQueue
//   muduo.net.channel
//   muduo.platform.posix.systemOps
//   C++ 标准库：<atomic>、<thread>、<mutex>、<vector>、<functional>
//
// 实现说明:
//   - 一个 EventLoop 绑定一个线程，创建后只能在该线程执行 loop()。
//   - poll 超时由 TimerQueue::timeUntilNext() 决定。
//   - 每次循环顺序：poll -> 分发 active channels -> 执行到期定时器
//     -> 执行 pending functors。
//   - 唤醒 fd 使用 eventfd，保证跨线程 quit/queueInLoop 能立即生效。
//
// TODO:
//   补全类声明、线程局部指针和成员布局。
// =============================================================================

export module muduo.net.eventLoop;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
