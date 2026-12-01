# 原版 muduo/base 与当前方案的对应关系

原版 `muduo/base` 有很多工具类，但其中相当一部分在 C++23 里已经有标准库替代品。当前项目遵循“默认使用 C++ 标准库”的原则，所以只保留仍然有独立价值的抽象。

## 对应表

| 原版文件 | 当前方案 | 说明 |
| --- | --- | --- |
| `AsyncLogging.h/.cc` | `modules/base/asyncLogging.cppm` | 保留：异步日志后端、后台线程、双缓冲。 |
| `Atomic.h` | `std::atomic` | 直接用标准库。 |
| `BlockingQueue.h` | `modules/base/blockingQueue.cppm` | 保留：无界阻塞队列。 |
| `BoundedBlockingQueue.h` | `modules/base/boundedBlockingQueue.cppm` | 保留：有界阻塞队列。 |
| `Condition.h/.cc` | `std::condition_variable` | 直接用标准库。 |
| `CountDownLatch.h/.cc` | `std::latch` | C++20 标准库已有。 |
| `CurrentThread.h/.cc` | `modules/base/currentThread.cppm` | 保留：Linux tid、线程名、线程睡眠/让出。底层调用平台模块。 |
| `Date.h/.cc` | `std::chrono::year_month_day` | 直接用标准库。 |
| `Exception.h/.cc` | `std::exception` / `std::runtime_error` | 直接用标准库。 |
| `FileUtil.h/.cc` | `modules/base/fileUtil.cppm` | 保留：小文件读写、追加、存在性、大小。基于 `std::fstream` / `std::filesystem`。 |
| `GzipFile.h` | 可选模块 / 外部 zlib | 默认不引入第三方依赖；需要时再单独加。 |
| `LogFile.h/.cc` | `modules/base/logFile.cppm` | 保留：日志文件追加、按大小滚动、flush。 |
| `LogStream.h/.cc` | `std::format` | 用标准库格式化，不再手写 `LogStream`。 |
| `Logging.h/.cc` | `modules/base/logger.cppm` + `compat/muduo/base/logging.hpp` | 模块提供实现，头文件提供 `LOG_*` 宏兼容层。 |
| `Mutex.h` | `std::mutex` / `std::lock_guard` | 直接用标准库。 |
| `ProcessInfo.h/.cc` | `platform/posix/processInfo.cppm` | 平台相关，移到 `platform/`。 |
| `Singleton.h` | 函数内 `static` | 线程安全的局部静态初始化即可。 |
| `StringPiece.h` | `std::string_view` | 直接用标准库。 |
| `Thread.h/.cc` | `std::jthread` | 直接用标准库；线程名通过 `currentThread` 设置。 |
| `ThreadLocal.h` | `thread_local` | 语言特性。 |
| `ThreadLocalSingleton.h` | `thread_local` + 函数内 static | 语言特性。 |
| `ThreadPool.h/.cc` | `modules/base/threadPool.cppm` | 保留：固定大小线程池。 |
| `TimeZone.h/.cc` | `std::chrono::zoned_time` | 直接用标准库时区。 |
| `Timestamp.h/.cc` | `modules/base/timestamp.cppm` | 保留：库内统一时间类型。 |
| `Types.h` | `<cstdint>` / 标准类型别名 | 直接用标准库。 |
| `WeakCallback.h` | `std::weak_ptr` + lambda | 直接用标准库。 |
| `copyable.h` | 默认可拷贝 | C++ 类默认可拷贝，不需要标记基类。 |
| `noncopyable.h` | `modules/base/noncopyable.cppm` | 保留：禁止拷贝/移动的基类。 |

## 当前 base 模块

```text
modules/base/
├── noncopyable.cppm
├── timestamp.cppm
├── logger.cppm
├── currentThread.cppm
├── blockingQueue.cppm
├── boundedBlockingQueue.cppm
├── fileUtil.cppm
├── logFile.cppm
├── asyncLogging.cppm
└── threadPool.cppm
```

平台相关但原版放在 base 的内容：

```text
platform/posix/
├── threadOps.cppm       # gettid、线程名
└── processInfo.cppm     # pid、uid、gid、hostname、proc 状态
```

## 为什么不再保留所有原版类

- 原版 `Atomic`、`Mutex`、`Condition`、`Thread`、`ThreadLocal`、`Singleton`、`StringPiece`、`Types`、`WeakCallback` 等，在 C++23 中都有更标准、更安全的替代。
- 重新包一层只会增加维护成本，不会增加功能。
- 保留下来的是仍有明确职责的抽象：日志、文件、线程池、阻塞队列、当前线程、进程信息等。
