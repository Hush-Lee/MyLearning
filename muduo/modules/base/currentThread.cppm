// =============================================================================
// module: muduo.base.currentThread
// file:   modules/base/currentThread.cppm
//
// 作用:
//   提供当前线程相关的查询和操作，作为原版 muduo/base/CurrentThread.h 的
//   现代化替代。
//
// 计划导出:
//   namespace CurrentThread {
//     int tid();                              // Linux tid，用于日志
//     std::string_view name();                // 当前线程名
//     void setName(std::string_view name);    // 设置线程名
//     void sleepFor(std::chrono::milliseconds);
//     void yield();
//   }
//
// 依赖:
//   muduo.platform.posix.threadOps
//   C++ 标准库：<chrono>、<string_view>、<thread>
//
// 实现说明:
//   - tid 使用 thread_local 缓存，避免每次日志都做系统调用。
//   - 线程名通过平台模块设置/读取。
//   - sleep/yield 直接使用 std::this_thread。
//
// TODO:
//   补全 CurrentThread 命名空间和函数声明。
// =============================================================================

export module muduo.base.currentThread;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
