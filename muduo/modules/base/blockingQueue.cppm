// =============================================================================
// module: muduo.base.blockingQueue
// file:   modules/base/blockingQueue.cppm
//
// 作用:
//   无界阻塞队列，作为原版 muduo/base/BlockingQueue.h 的现代替代，
//   基于 std::deque + std::mutex + std::condition_variable。
//
// 计划导出:
//   template <typename T>
//   class BlockingQueue;
//     - put(T)
//     - take() -> T
//     - tryTake(T&) -> bool
//     - size() / empty()
//     - wakeAll()
//
// 依赖:
//   C++ 标准库：<deque>、<mutex>、<condition_variable>、<cstddef>
//
// 实现说明:
//   - 队列无容量上限。
//   - take 在队列空时阻塞。
//   - wakeAll 用于线程池退出时唤醒所有等待者。
//
// TODO:
//   补全模板类声明。
// =============================================================================

export module muduo.base.blockingQueue;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
