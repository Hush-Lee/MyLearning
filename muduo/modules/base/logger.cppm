// =============================================================================
// module: muduo.base.logger
// file:   modules/base/logger.cppm
//
// 作用:
//   轻量日志门面，提供 TRACE / DEBUG / INFO / WARN / ERROR / FATAL 级别输出。
//
// 计划导出:
//   enum class LogLevel;
//   class Logger;
//     - setLevel(LogLevel) / level() / enabled(LogLevel)
//     - log(LogLevel, std::string_view, std::source_location)
//     - 可选的格式化日志函数模板
//
// 依赖:
//   C++ 标准库：<format>、<source_location>、<atomic>、<string_view>
//
// 实现说明:
//   - 输出目标为 stderr，保证日志不会混入 HTTP 响应。
//   - 日志行包含时间、线程 id、文件名、行号和级别。
//   - FATAL 输出后终止进程。
//   - 模块不能导出宏，因此实现阶段用函数/函数模板替代传统 LOG_* 宏。
//
// TODO:
//   补全 LogLevel、Logger 和格式化入口声明。
// =============================================================================

export module muduo.base.logger;
// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。
enum class LogLevel { TRACE, DEBUG, INFO, WARN, ERROR, FATAL };
enum class Logger {

};

} // namespace muduo
