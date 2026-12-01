// =============================================================================
// file: src/base/logFile.cpp
// module implementation: muduo.base.logFile
//
// 作用:
//   实现日志文件追加、flush、按大小滚动和文件名生成。
//
// 计划实现:
//   - open/close 文件流
//   - append：写入并累计大小，超过 rollSize 时滚动
//   - flush：定期刷盘
//   - 文件名包含时间、hostname、pid
//   - 线程安全版本使用 std::mutex
//
// TODO:
//   在此文件补全 LogFile 的实现。
// =============================================================================

module muduo.base.logFile;
