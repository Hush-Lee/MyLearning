// =============================================================================
// file: src/base/logger.cpp
// module implementation: muduo.base.logger
//
// 作用:
//   实现日志级别管理、线程安全输出、格式化行拼接和 FATAL 终止行为。
//
// 计划实现:
//   - Logger::setLevel / level / enabled
//   - Logger::write
//   - 内部函数级 static 保存 atomic 级别，避免静态初始化顺序问题
//   - 输出到 stderr；FATAL 输出后 abort
//
// TODO:
//   在此文件补全 Logger 的实现。
// =============================================================================

module muduo.base.logger;
