// =============================================================================
// module: muduo.net.timerQueue
// file:   modules/net/timerQueue.cppm
//
// 作用:
//   定时器容器，负责按到期时间排序、执行到期回调、维护重复定时器，并向
//   EventLoop 报告下一次 poll 的超时时间。
//
// 计划导出:
//   class TimerQueue;   // 内部模块，不直接暴露给库使用者
//     - addTimer(callback, when, interval) -> TimerId
//     - cancel(TimerId)
//     - timeUntilNext() -> int
//     - runExpired()
//
// 依赖:
//   muduo.base.timestamp
//   muduo.net.timerId
//   EventLoop 前置声明
//   C++ 标准库：<map>、<unordered_map>、<mutex>、<functional>
//
// 实现说明:
//   - 用 multimap / map 按 Timestamp 排序。
//   - 添加和取消可能来自其他线程，需要互斥保护并唤醒 EventLoop。
//   - 重复定时器在回调执行前重新插入，保证回调内可以 cancel。
//
// TODO:
//   补全类声明与内部 Timer 结构。
// =============================================================================

export module muduo.net.timerQueue;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
