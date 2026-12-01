// =============================================================================
// file: compat/muduo/base/logging.hpp
//
// 作用:
//   Logger 的宏兼容层。C++ 模块不能导出宏，因此如果希望继续使用
//   LOG_INFO / LOG_DEBUG / LOG_WARN 等传统写法，宏必须放在普通头文件里。
//
// 使用方式:
//   import muduo.base.logger;
//   #include "muduo/base/logging.hpp"
//
//   必须先 import 日志模块，再包含本头文件；本头文件本身不写 import，
//   避免在模块接口单元或 global module fragment 中产生非法 import。
//
// 计划提供的宏:
//   LOG_TRACE(...)
//   LOG_DEBUG(...)
//   LOG_INFO(...)
//   LOG_WARN(...)
//   LOG_ERROR(...)
//   LOG_FATAL(...)
//   MUDUO_LOG(level, ...)      // 通用入口
//
// 计划行为:
//   1. 先用 Logger::enabled(level) 判断级别。
//   2. 级别关闭时，格式化参数完全不求值。
//   3. 级别开启时调用 std::format，并传入 std::source_location::current()。
//   4. 通过 muduo.base.logger 导出的 write/enabled 接口输出。
//
// 说明:
//   本文件只负责“宏语法糖 + 惰性求值”，不持有日志状态，也不包含实现。
//   真正实现仍然在 modules/base/logger.cppm 和 src/base/logger.cpp 中。
//
// 计划中的宏形态（实现阶段启用）:
//
//   #define MUDUO_LOG(level, ...)                                      \
//       do {                                                           \
//           if (::muduo::Logger::enabled(::muduo::LogLevel::level)) {  \
//               ::muduo::Logger::write(                                \
//                   ::muduo::LogLevel::level,                          \
//                   std::format(__VA_ARGS__),                          \
//                   std::source_location::current());                  \
//           }                                                          \
//       } while (false)
//
//   #define LOG_INFO(...)  MUDUO_LOG(Info, __VA_ARGS__)
//   #define LOG_DEBUG(...) MUDUO_LOG(Debug, __VA_ARGS__)
//   ...
//
// TODO:
//   实现 Logger 后，取消上面的注释并补全所有级别宏。
// =============================================================================

#pragma once
