// =============================================================================
// module: muduo.net.eventLoopThread
// file:   modules/net/eventLoopThread.cppm
//
// 作用:
//   创建一个线程，并在该线程内部构造和运行 EventLoop。
//
// 计划导出:
//   class EventLoopThread;
//     - using ThreadInitCallback = std::function<void(EventLoop*)>
//     - startLoop() -> EventLoop*
//     - 析构时 quit + join
//
// 依赖:
//   muduo.net.eventLoop
//   C++ 标准库：<thread>、<mutex>、<condition_variable>、<functional>
//
// 实现说明:
//   - EventLoop 必须在目标线程构造，因此不能作为普通成员提前构造。
//   - startLoop 通过 promise/condition_variable 等待 loop 就绪后返回指针。
//   - 当前 HTTP server 可以单 EventLoop；该模块为后续多 IO 线程预留。
//
// TODO:
//   补全类声明与线程同步成员。
// =============================================================================

export module muduo.net.eventLoopThread;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
