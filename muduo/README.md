# muduo（C++23 + Modules 重构骨架）

这是一个面向 muduo 风格网络库的重构工程骨架：

- 使用 **C++23**
- 使用 **C++ modules（`.cppm`）** 代替传统头文件
- 默认优先使用 **C++ 标准库**，不引入额外第三方运行时依赖
- **平台相关代码集中在 `platform/`**
- **I/O 复用单独拆分**：`epoll`、`poll`、`select` 各自独立目录
- 通过共同的 `Poller` 接口和工厂选择具体后端，默认 `epoll`
- 提供 `examples/httpserver` 入口骨架，用于后续用公共接口验证网络库
- 使用 **CMake + vcpkg** 管理配置与依赖

> 当前仓库只包含项目框架、模块划分和职责说明，不包含库实现。
> 每个 `.cppm` 文件顶部都写明了该模块的作用、计划导出内容、依赖和实现要点。

## 目录结构

```text
muduo/
├── CMakeLists.txt
├── CMakePresets.json
├── vcpkg.json
├── compat/                       # 模块无法导出的兼容层（宏）
│   └── muduo/base/
│       └── logging.hpp           # LOG_* 宏兼容头
│
├── platform/                     # 平台相关代码，唯一允许直接使用 POSIX API 的地方
│   ├── CMakeLists.txt
│   └── posix/
│       ├── socketOps.cppm/.cpp   # socket/bind/listen/accept/read/write...
│       ├── systemOps.cppm/.cpp   # eventfd、close、fcntl...
│       ├── epollOps.cppm/.cpp    # 原始 epoll 系统调用
│       ├── pollOps.cppm/.cpp     # 原始 poll 系统调用
│       ├── selectOps.cppm/.cpp   # 原始 select 系统调用
│       ├── threadOps.cppm/.cpp   # gettid、线程名
│       └── processInfo.cppm/.cpp # pid、uid、hostname、proc 状态
│
├── src/                          # 模块实现单元（当前全部为占位文件）
│   ├── CMakeLists.txt
│   ├── README.md
│   ├── base/                     # Timestamp / Logger / 队列 / 线程池 / 日志文件实现
│   ├── net/                      # Buffer、Socket、Channel、EventLoop...
│   │   └── poller/               # epoll / poll / select 后端实现
│   └── http/                     # HTTP 请求、响应、解析、服务器实现
│
├── modules/                      # 库模块
│   ├── CMakeLists.txt
│   ├── muduo.cppm                # 总入口：import muduo;
│   ├── base/
│   │   ├── noncopyable.cppm
│   │   ├── timestamp.cppm
│   │   ├── logger.cppm
│   │   ├── currentThread.cppm
│   │   ├── blockingQueue.cppm
│   │   ├── boundedBlockingQueue.cppm
│   │   ├── fileUtil.cppm
│   │   ├── logFile.cppm
│   │   ├── asyncLogging.cppm
│   │   └── threadPool.cppm
│   ├── net/
│   │   ├── callbacks.cppm
│   │   ├── buffer.cppm
│   │   ├── inetAddress.cppm
│   │   ├── socket.cppm
│   │   ├── channel.cppm
│   │   ├── timerId.cppm
│   │   ├── timerQueue.cppm
│   │   ├── eventLoop.cppm
│   │   ├── eventLoopThread.cppm
│   │   ├── acceptor.cppm
│   │   ├── tcpConnection.cppm
│   │   ├── tcpServer.cppm
│   │   └── poller/
│   │       ├── poller.cppm       # 共同接口
│   │       ├── factory.cppm      # 选择具体后端，默认 epoll
│   │       ├── epoll/
│   │       │   └── epollPoller.cppm
│   │       ├── poll/
│   │       │   └── pollPoller.cppm
│   │       └── select/
│   │           └── selectPoller.cppm
│   └── http/
│       ├── httpRequest.cppm
│       ├── httpResponse.cppm
│       ├── httpContext.cppm
│       └── httpServer.cppm
│
└── examples/
    └── httpserver/
        ├── CMakeLists.txt
        ├── main.cpp              # 入口骨架，只有 TODO
        └── README.md
```

## 模块依赖方向

```text
muduo（总入口）
 ├── muduo.base.*
 ├── muduo.net.*
 │    └── muduo.net.poller
 │         └── muduo.net.poller.factory
 │              ├── muduo.net.poller.epoll  -> platform.posix.epollOps
 │              ├── muduo.net.poller.poll   -> platform.posix.pollOps
 │              └── muduo.net.poller.select -> platform.posix.selectOps
 └── muduo.http.*

platform.posix.socketOps / systemOps
 └── 只被 net 层内部模块引用
```

核心约束：

1. 只有 `platform/` 可以直接包含/使用操作系统头文件和系统调用。
2. `EventLoop` 只面向 `muduo.net.poller` 抽象接口编程。
3. 只有 `muduo.net.poller.factory` 知道当前使用的是 epoll、poll 还是 select。
4. 公共 API 默认从 `muduo` 模块导出；具体 poller 是内部实现细节。

## 接口与实现分离约定

- `modules/**/*.cppm`：模块接口单元，只放 `export module`、导出声明和职责说明。
- `src/**/*.cpp`：模块实现单元，文件开头写 `module muduo.xxx;`，实现接口中声明的函数。
- `platform/posix/**/*.cpp`：平台模块实现单元，和平台接口放在同一个文件夹，保持平台代码自包含。
- 新增实现单元时，把它加入对应的 `CMakeLists.txt`：
  - 库实现：`src/CMakeLists.txt`
  - 平台实现：`platform/CMakeLists.txt`
- 不建议再新增普通 `.hpp` / `.h`；公共接口统一由模块导出。
- 唯一例外是 `compat/muduo/base/logging.hpp`：宏无法从模块导出，因此日志宏放在兼容头里。

## 命名空间约定

- 所有对外公共 API 统一放在 `namespace muduo` 中。
- 平台内部 API 统一放在 `namespace muduo::platform` 中。
- 模块名只用于 `import`，调用时使用命名空间限定：

```cpp
import muduo.net.buffer;

muduo::Buffer buffer;
```

- 模块接口统一使用：

```cpp
export module muduo.xxx;

export namespace muduo {
// 该模块导出的类、函数、类型
}
```

`export namespace` 块内的声明不需要再逐个写 `export`。

原版 `muduo/base` 与当前模块/标准库的对应关系见 [BASE.md](BASE.md)。

完整文件清单和职责见 [FILES.md](FILES.md)。

## 构建

要求：

- CMake >= 3.28
- 支持 C++23 modules 的编译器与构建工具（推荐 GCC 14+ / Clang 17+ + Ninja）
- vcpkg

如果 `VCPKG_ROOT` 已正确设置：

```bash
cmake --preset default
cmake --build --preset default
```

选择 I/O 复用后端：

```bash
cmake --preset default              # epoll（默认）
cmake --preset poll                 # poll
cmake --preset select               # select
```

也可以直接指定：

```bash
cmake -S . -B build -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" \
  -DMUDUO_POLLER=epoll
cmake --build build
```

## 下一步

1. 依次补全 `platform/` 下的系统调用封装。
2. 实现 `base` 与 `net` 模块，先让 epoll 后端跑通。
3. 实现 `http` 模块，并在 `examples/httpserver` 中补充启动代码和路由。
4. 用同一个 httpserver 分别构建 poll/select 后端，验证接口一致性。
