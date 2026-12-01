# 文件清单与职责

本文档列出当前项目中的所有文件，以及每个文件负责的内容。

> 当前项目只包含框架、模块接口和占位实现文件，不包含任何 muduo 功能实现。

## 顶层文件

| 文件 | 作用 |
| --- | --- |
| `CMakeLists.txt` | 顶层构建配置：C++23、模块扫描、`MUDUO_POLLER` 选项、子目录组织。 |
| `CMakePresets.json` | CMake 预设：default/release/epoll/poll/select，包含 vcpkg toolchain。 |
| `vcpkg.json` | vcpkg manifest，当前没有第三方依赖。 |
| `.gitignore` | 忽略 build、vcpkg_installed、cache 等生成物。 |
| `README.md` | 项目总览、目录结构、模块依赖方向、构建方式和下一步。 |
| `BASE.md` | 原版 `muduo/base` 与当前模块/标准库替代方案的对应关系。 |
| `FILES.md` | 本文件，完整文件清单与职责说明。 |

## compat/

| 文件 | 作用 |
| --- | --- |
| `compat/muduo/base/logging.hpp` | 日志宏兼容层。模块不能导出宏，所以 `LOG_*` 宏放在这里；当前只有说明和计划中的宏形态，没有实现。 |

## platform/

| 文件 | 作用 |
| --- | --- |
| `platform/CMakeLists.txt` | 构建 `muduo_platform` 静态库，列出平台模块接口和实现。 |
| `platform/posix/socketOps.cppm` | socket 系统调用封装的模块接口：创建、bind、listen、accept、connect、read/write、sockopt、地址转换。 |
| `platform/posix/socketOps.cpp` | `muduo.platform.posix.socketOps` 的模块实现单元占位。 |
| `platform/posix/systemOps.cppm` | 进程/描述符级系统调用封装接口：eventfd、close、fcntl、错误信息。 |
| `platform/posix/systemOps.cpp` | `muduo.platform.posix.systemOps` 的模块实现单元占位。 |
| `platform/posix/epollOps.cppm` | 原始 epoll 系统调用封装接口：create/ctl/wait、事件位转换。 |
| `platform/posix/epollOps.cpp` | `muduo.platform.posix.epollOps` 的模块实现单元占位。 |
| `platform/posix/pollOps.cppm` | 原始 poll 系统调用封装接口。 |
| `platform/posix/pollOps.cpp` | `muduo.platform.posix.pollOps` 的模块实现单元占位。 |
| `platform/posix/selectOps.cppm` | 原始 select 系统调用封装接口：fd_set 包装、select、事件位转换。 |
| `platform/posix/selectOps.cpp` | `muduo.platform.posix.selectOps` 的模块实现单元占位。 |
| `platform/posix/threadOps.cppm` | 线程平台接口：gettid、线程名读取/设置。 |
| `platform/posix/threadOps.cpp` | `muduo.platform.posix.threadOps` 的模块实现单元占位。 |
| `platform/posix/processInfo.cppm` | 进程平台接口：pid、uid、hostname、proc 状态、fd 上限。 |
| `platform/posix/processInfo.cpp` | `muduo.platform.posix.processInfo` 的模块实现单元占位。 |

## modules/ 公共模块

| 文件 | 作用 |
| --- | --- |
| `modules/CMakeLists.txt` | 构建 `muduo` 静态库，列出所有模块接口，链接 platform，设置 poller 宏和 compat include 路径。 |
| `modules/muduo.cppm` | 库总入口模块，计划重新导出 base/net/http 公共 API。 |

## modules/base/

| 文件 | 作用 |
| --- | --- |
| `modules/base/noncopyable.cppm` | `muduo.base.noncopyable`：禁止拷贝/移动的基类接口。 |
| `modules/base/timestamp.cppm` | `muduo.base.timestamp`：保留 Timestamp 类，提供 `now()`、`timePoint()`、`toFormattedString()`、`fromUnixTime()`。 |
| `modules/base/logger.cppm` | `muduo.base.logger`：日志级别、输出接口，供宏兼容层调用。 |
| `modules/base/currentThread.cppm` | `muduo.base.currentThread`：当前线程 tid、名称、sleep/yield 接口。 |
| `modules/base/blockingQueue.cppm` | `muduo.base.blockingQueue`：无界阻塞队列模板接口。 |
| `modules/base/boundedBlockingQueue.cppm` | `muduo.base.boundedBlockingQueue`：有界阻塞队列模板接口。 |
| `modules/base/fileUtil.cppm` | `muduo.base.fileUtil`：小文件读写/追加/存在性/大小接口。 |
| `modules/base/logFile.cppm` | `muduo.base.logFile`：日志文件追加、flush、按大小滚动接口。 |
| `modules/base/asyncLogging.cppm` | `muduo.base.asyncLogging`：异步日志后端接口。 |
| `modules/base/threadPool.cppm` | `muduo.base.threadPool`：固定大小线程池接口。 |

## modules/net/

| 文件 | 作用 |
| --- | --- |
| `modules/net/callbacks.cppm` | `muduo.net.callbacks`：TcpConnectionPtr 和各类网络回调别名。 |
| `modules/net/buffer.cppm` | `muduo.net.buffer`：可读写字节缓冲区接口。 |
| `modules/net/inetAddress.cppm` | `muduo.net.inetAddress`：IPv4/IPv6 地址和端口封装接口。 |
| `modules/net/socket.cppm` | `muduo.net.socket`：socket fd 的 RAII 拥有者接口。 |
| `modules/net/channel.cppm` | `muduo.net.channel`：fd 事件与回调绑定接口。 |
| `modules/net/timerId.cppm` | `muduo.net.timerId`：定时器句柄接口。 |
| `modules/net/timerQueue.cppm` | `muduo.net.timerQueue`：定时器容器接口（内部模块）。 |
| `modules/net/eventLoop.cppm` | `muduo.net.eventLoop`：反应堆核心接口。 |
| `modules/net/eventLoopThread.cppm` | `muduo.net.eventLoopThread`：独立线程运行 EventLoop 的接口。 |
| `modules/net/acceptor.cppm` | `muduo.net.acceptor`：监听 socket 和 accept 循环接口。 |
| `modules/net/tcpConnection.cppm` | `muduo.net.tcpConnection`：单条 TCP 连接接口。 |
| `modules/net/tcpServer.cppm` | `muduo.net.tcpServer`：TCP 服务器组装接口。 |
| `modules/net/poller/poller.cppm` | `muduo.net.poller`：I/O 复用共同抽象接口。 |
| `modules/net/poller/factory.cppm` | `muduo.net.poller.factory`：具体 poller 后端选择接口。 |
| `modules/net/poller/epoll/epollPoller.cppm` | `muduo.net.poller.epoll`：epoll 后端接口。 |
| `modules/net/poller/poll/pollPoller.cppm` | `muduo.net.poller.poll`：poll 后端接口。 |
| `modules/net/poller/select/selectPoller.cppm` | `muduo.net.poller.select`：select 后端接口。 |

## modules/http/

| 文件 | 作用 |
| --- | --- |
| `modules/http/httpRequest.cppm` | `muduo.http.request`：HTTP 请求数据结构和访问接口。 |
| `modules/http/httpResponse.cppm` | `muduo.http.response`：HTTP 响应数据结构、状态码和序列化接口。 |
| `modules/http/httpContext.cppm` | `muduo.http.context`：HTTP 增量解析器接口。 |
| `modules/http/httpServer.cppm` | `muduo.http.server`：基于 TcpServer 的 HTTP 服务器接口。 |

## src/

| 文件 | 作用 |
| --- | --- |
| `src/CMakeLists.txt` | 把所有模块实现单元加入 `muduo` target。 |
| `src/README.md` | 说明接口单元与实现单元的分离约定。 |
| `src/base/timestamp.cpp` | 实现 `muduo.base.timestamp` 的当前时间获取和格式化。 |
| `src/base/logger.cpp` | 实现 `muduo.base.logger`。 |
| `src/base/currentThread.cpp` | 实现 `muduo.base.currentThread`。 |
| `src/base/fileUtil.cpp` | 实现 `muduo.base.fileUtil`。 |
| `src/base/logFile.cpp` | 实现 `muduo.base.logFile`。 |
| `src/base/asyncLogging.cpp` | 实现 `muduo.base.asyncLogging`。 |
| `src/base/threadPool.cpp` | 实现 `muduo.base.threadPool`。 |
| `src/net/buffer.cpp` | 实现 `muduo.net.buffer`。 |
| `src/net/inetAddress.cpp` | 实现 `muduo.net.inetAddress`。 |
| `src/net/socket.cpp` | 实现 `muduo.net.socket`。 |
| `src/net/channel.cpp` | 实现 `muduo.net.channel`。 |
| `src/net/timerQueue.cpp` | 实现 `muduo.net.timerQueue`。 |
| `src/net/eventLoop.cpp` | 实现 `muduo.net.eventLoop`。 |
| `src/net/eventLoopThread.cpp` | 实现 `muduo.net.eventLoopThread`。 |
| `src/net/acceptor.cpp` | 实现 `muduo.net.acceptor`。 |
| `src/net/tcpConnection.cpp` | 实现 `muduo.net.tcpConnection`。 |
| `src/net/tcpServer.cpp` | 实现 `muduo.net.tcpServer`。 |
| `src/net/poller/poller.cpp` | 实现 `muduo.net.poller` 的公共部分。 |
| `src/net/poller/factory.cpp` | 实现 `muduo.net.poller.factory` 的后端选择。 |
| `src/net/poller/epoll/epollPoller.cpp` | 实现 epoll 后端。 |
| `src/net/poller/poll/pollPoller.cpp` | 实现 poll 后端。 |
| `src/net/poller/select/selectPoller.cpp` | 实现 select 后端。 |
| `src/http/httpRequest.cpp` | 实现 `muduo.http.request`。 |
| `src/http/httpResponse.cpp` | 实现 `muduo.http.response`。 |
| `src/http/httpContext.cpp` | 实现 `muduo.http.context`。 |
| `src/http/httpServer.cpp` | 实现 `muduo.http.server`。 |

## examples/httpserver/

| 文件 | 作用 |
| --- | --- |
| `examples/httpserver/CMakeLists.txt` | 构建 httpserver 可执行文件。 |
| `examples/httpserver/main.cpp` | HTTP 服务器入口骨架：EventLoop + InetAddress + HttpServer 的启动流程和计划路由。 |
| `examples/httpserver/README.md` | 示例目标、计划路由和 curl 验证命令。 |

## 没有单独实现文件的模块

以下模块当前设计为接口/类型定义为主，不需要独立 `.cpp`：

| 模块 | 原因 |
| --- | --- |
| `muduo.base.noncopyable` | 只包含删除函数声明，全部可内联。 |
| `muduo.base.blockingQueue` | 模板类，定义必须放在模块接口 `.cppm` 中。 |
| `muduo.base.boundedBlockingQueue` | 模板类，定义必须放在模块接口 `.cppm` 中。 |
| `muduo.net.callbacks` | 只包含回调和智能指针别名。 |
| `muduo.net.timerId` | 只包含轻量句柄，可直接内联。 |
