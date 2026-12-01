// =============================================================================
// module: muduo.base.boundedBlockingQueue
// file:   modules/base/boundedBlockingQueue.cppm
//
// 作用:
//   有界阻塞队列，作为原版 muduo/base/BoundedBlockingQueue.h 的现代替代。
//
// 计划导出:
//   template <typename T>
//   class BoundedBlockingQueue;
//     - put(T)       // 满时阻塞
//     - take()       // 空时阻塞
//     - tryPut(T) / tryTake(T&)
//     - size() / capacity() / empty() / full()
//     - wakeAll()
//
// 依赖:
//   C++ 标准库：<deque>、<mutex>、<condition_variable>、<cstddef>
//
// 实现说明:
//   - 使用 notEmpty 和 notFull 两个条件变量。
//   - 容量在构造时指定。
//   - 可用于 AsyncLogging 的后端缓冲和 ThreadPool 的任务队列。
//
// TODO:
//   补全模板类声明。
// =============================================================================

export module muduo.base.boundedBlockingQueue;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
