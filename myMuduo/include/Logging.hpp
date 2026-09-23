// Use of this source code is governed by a BSD-style license
// that can be found in the License file.
//
// Author: Shuo Chen (chenshuo at chenshuo dot com)

#ifndef MUDUO_BASE_LOGGING_H
#define MUDUO_BASE_LOGGING_H

#include <LogStream.hpp>
#include <Timestamp.hpp>
class TimeZone;
class Logger{
public:
	enum LogLevel{
		// [读码思考] 四件套里 TRACE/DEBUG 会打函数名，INFO 不打。级别与字段集合绑死，而不是“级别阈值 + 独立开关”，对线上排障的灵活性有何影响？本工程没有 AsyncLogging，同步写日志在高 QPS 下瓶颈会在哪？
		TRACE,
		DEBUG,
		INFO,
		WARN,
		ERROR,
		FATAL,
		NUM_LOG_LEVELS,
  	};

  // compile time calculation of basename of source file
	class SourceFile{
	public:
		template<int N>
		SourceFile(const char (&arr)[N])
		      : data_(arr),
			size_(N-1){
		      // [读码思考] 用引用数组长度 N 在编译期拿文件名长度，再手动截 basename。相比运行时 strlen+strrchr，省在哪？只截 '/' 不截 '\\'，Windows 路径会怎样？
		      const char* slash = strrchr(data_, '/'); // builtin function
		      if (slash){
			data_ = slash + 1;
			size_ -= static_cast<int>(data_ - arr);
		      }
		}

		explicit SourceFile(const char* filename)
		      : data_(filename){
		      const char* slash = strrchr(filename, '/');
		      if (slash) {
			data_ = slash + 1;
		      }
		      size_ = static_cast<int>(strlen(data_));
		}

	    const char* data_;
	    int size_;
	};

  Logger(SourceFile file, int line);
  Logger(SourceFile file, int line, LogLevel level);
  Logger(SourceFile file, int line, LogLevel level, const char* func);
  Logger(SourceFile file, int line, bool toAbort);
  ~Logger();

  LogStream& stream() { return impl_.stream_; }

  static LogLevel logLevel();
  static void setLogLevel(LogLevel level);

  typedef void (*OutputFunc)(const char* msg, int len);
  typedef void (*FlushFunc)();
  static void setOutput(OutputFunc);
  static void setFlush(FlushFunc);
  static void setTimeZone(const TimeZone& tz);

 private:

	class Impl{
	public:
		typedef Logger::LogLevel LogLevel;
		Impl(LogLevel level, int old_errno, const SourceFile& file, int line);
		void formatTime();
		void finish();

		Timestamp time_;
		LogStream stream_;
		LogLevel level_;
		int line_;
		SourceFile basename_;
	};

	Impl impl_;
	// [读码思考] 真正落盘发生在 ~Logger()：流式写入只是填缓冲，析构才 finish()+g_output。这种 RAII 提交在“宏展开成临时对象”时如何保证整条日志完整输出？中途 return/异常会截断吗？

};

extern Logger::LogLevel g_logLevel;

inline Logger::LogLevel Logger::logLevel()
{
  return g_logLevel;
}

//
// CAUTION: do not write:
//
// if (good)
//   LOG_INFO << "Good news";
// else
//   LOG_WARN << "Bad news";
//
// this expends to
//
// if (good)
//   if (logging_INFO)
//     logInfoStream << "Good news";
//   else
//     logWarnStream << "Bad news";
//
// [读码思考] 上面的 if/else 吞噬陷阱说明 LOG_* 宏“自带 if”。为何不把级别判断放进函数、宏只包一层 do{...}while(0) 或立即调用的 lambda？现在这种写法在性能与安全之间取舍了什么？
#define LOG_TRACE if (Logger::logLevel() <=Logger::TRACE) \
  Logger(__FILE__, __LINE__,Logger::TRACE, __func__).stream()
#define LOG_DEBUG if (Logger::logLevel() <=Logger::DEBUG) \
  Logger(__FILE__, __LINE__,Logger::DEBUG, __func__).stream()
#define LOG_INFO if (Logger::logLevel() <=Logger::INFO) \
  Logger(__FILE__, __LINE__).stream()
#define LOG_WARN Logger(__FILE__, __LINE__,Logger::WARN).stream()
#define LOG_ERROR Logger(__FILE__, __LINE__,Logger::ERROR).stream()
#define LOG_FATAL Logger(__FILE__, __LINE__,Logger::FATAL).stream()
#define LOG_SYSERR Logger(__FILE__, __LINE__, false).stream()
#define LOG_SYSFATAL Logger(__FILE__, __LINE__, true).stream()

const char* strerror_tl(int savedErrno);

// Taken from glog/logging.h
//
// Check that the input is non NULL.  This very useful in constructor
// initializer lists.

#define CHECK_NOTNULL(val) \
  CheckNotNull(__FILE__, __LINE__, "'" #val "' Must be non NULL", (val))

// A small helper for CHECK_NOTNULL().
template <typename T>
T* CheckNotNull(Logger::SourceFile file, int line, const char *names, T* ptr)
{
  if (ptr == NULL)
  {
   Logger(file, line, Logger::FATAL).stream() << names;
  }
  return ptr;
}


#endif  // MUDUO_BASE_LOGGING_H
