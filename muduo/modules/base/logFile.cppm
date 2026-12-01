// =============================================================================
// module: muduo.base.logFile
// file:   modules/base/logFile.cppm
//
// 作用:
//   日志文件后端，作为原版 muduo/base/LogFile.h 的现代替代。
//
// 计划导出:
//   class LogFile;
//     - LogFile(std::string basename, std::size_t rollSize,
//               bool threadSafe = true, int flushInterval = 3)
//     - append(const char* data, std::size_t len)
//     - flush()
//     - rollSize() / basename()
//
// 依赖:
//   muduo.base.timestamp
//   muduo.base.fileUtil
//   muduo.platform.posix.processInfo
//   C++ 标准库：<fstream>、<mutex>、<string>、<chrono>
//
// 实现说明:
//   - 文件按大小滚动。
//   - 文件名建议包含时间、hostname、pid。
//   - 可被 AsyncLogging 调用。
//   - 线程安全版本内部使用 std::mutex。
//
// TODO:
//   补全 LogFile 类声明。
// =============================================================================

export module muduo.base.logFile;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。
class LogFile {};

} // namespace muduo
