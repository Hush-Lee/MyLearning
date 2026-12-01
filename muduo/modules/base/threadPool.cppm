// =============================================================================
// module: muduo.base.threadPool
// file:   modules/base/threadPool.cppm
//
// 作用:
//   固定大小线程池，作为原版 muduo/base/ThreadPool.h 的现代替代。
//
// 计划导出:
//   class ThreadPool;
//     - explicit ThreadPool(std::size_t threadCount,
//                           std::string name = "muduo")
//     - start() / stop()
//     - run(std::function<void()> task)
//     - queueSize()
//
// 依赖:
//   muduo.base.blockingQueue
//   muduo.base.currentThread
//   C++ 标准库：<thread>、<functional>、<vector>、<string>、<atomic>
//
// 实现说明:
//   - 工作线程从 BlockingQueue 取任务。
//   - stop 时唤醒所有线程并 join。
//   - 可复用于计算任务，也可作为 EventLoopThreadPool 的基础。
//
// TODO:
//   补全 ThreadPool 类声明。
// =============================================================================

export module muduo.base.threadPool;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
