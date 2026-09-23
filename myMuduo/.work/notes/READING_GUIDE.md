# myMuduo 阅读与理解指南（写给"自己写过但忘了"的作者本人）

> 配套素材（本会话已产出，直接可用）：
> - 全书逐章笔记 `.work/notes/ch01.md ~ ch08.md`（第 8 章=本库设计蓝本，最重要）
> - 综合报告 `.work/notes/SUMMARY.md`（含已核实缺陷清单）
> - 业务流程长文（见会话对话/README 可另存）
> - 原书扫描 OCR 全文 `.work/ocr/`
> - 原书关键章节：ch6.4（TCP 本质论/echo）、ch8（s00→s13 从零搭库）

---

## 0. 总原则：别"通读源码"，要"跑着读"

这是你自己写的库，最好的复习方式不是线性翻代码，而是
**从运行现象出发 → 沿调用链追数据流 → 对照原书设计意图 → 用实验验证理解**。
每读一层都问：*"如果我是设计者，为什么这么写？如果不这么写会怎样？"*

---

## 1. 洋葱式阅读顺序（从外到内，共 5 层）

### L0 跑起来建立"现象基线"（0.5 天）
```bash
cmake --build build --target http_server -j4
./build/app/http_server          # 单线程
./build/app/http_server 2        # 2 个 IO 线程
curl -v http://127.0.0.1:8080/hello?x=1
wrk -t4 -c100 -d10s http://127.0.0.1:8080/hello
```
要回答：3 个构建产物是谁？启动后有哪些线程？一次 curl 产生哪些日志？

### L1 应用层回调（最外层，最贴近业务，0.5 天）
读：`app/http_server/main.cpp`（你刚改过）、`include/Callback.hpp`、`include/http/HttpContext.hpp + HttpRequest.hpp + HttpResponse.hpp`。
要回答：
- 五类回调（Connection/Message/WriteComplete/HighWaterMark/Close）分别在何时被库调用？
- 一次请求从"字节到齐"到"响应发出"经过了 HttpContext 的哪几个状态？（状态机 kExpectRequestLine→kExpectHeaders→kGotAll）
- 为什么解析状态要存在 conn 的 `context_`（`std::any`）里而不是全局？

实验：在 messageCallback 里打印 `buf->readableBytes()`，用 `curl` 分别一次发完整请求/分两次发（半包），观察解析器如何攒包。

### L2 一条连接的完整生命周期（沿对象走，1 天）★核心
读：`lib/TcpServer.cpp` → `lib/Acceptor.cpp` → `lib/TcpConnection.cpp`（最长，逐函数读）。
按顺序追：`TcpServer` 构造（建 Acceptor+线程池）→ `Acceptor::handleRead`(accept) → `TcpServer::newConnection`(在 base loop) → `TcpConnection` 构造(kConnecting) → `connectEstablished`(在 ioLoop, 状态→kConnected) → `handleRead`(读→messageCallback) → `send/sendInLoop`(直写或进 outputBuffer) → `handleWrite`(EPOLLOUT 续写) → `shutdown`/`handleClose`(读0或强关) → `closeCallback`→`TcpServer::removeConnection`(**两次线程转移**) → `connectDestroyed` → 析构关 fd。
要回答：画一张状态机图（kDisconnected/kConnecting/kConnected/kDisconnecting），标出每个转移发生在哪个函数、哪个线程。
实验：gdb 断 `TcpServer::newConnection` 和 `handleClose`，观察 `connections_` map 与引用计数变化；`strace -f -e trace=network` 看系统调用序列。

### L3 Reactor 引擎内层（1 天）★理解"事件驱动"的关键
读：`lib/EventLoop.cpp`(loop 主循环) + `lib/Channel.cpp`(handleEvent) + `lib/EpollPoller.cpp`(poll/updateChannel) + `include/Channel.hpp`。
要回答：
- `events_`/`revents_`/`index_` 各是谁写的、谁读的？（bit pattern 同 pollfd；index 是 Poller 内部状态 kNew/kAdded/kDeleted）
- `Channel::update()` 与 `EventLoop::updateChannel()` 与 `Poller::updateChannel()` 的调用链，ADD/MOD/DEL 何时发生？
- `Channel::tie(shared_ptr<void>)` 在 handleEvent 里做了什么？（弱引用提升保活，防回调中 owner 被析构）
- 主循环为什么是 poll→分发→doPendingFunctors 三步？epoll 返回数组满时为什么 ×2 扩容？

实验：打开 `LOG_TRACE`（把 `Logger::logLevel` 设为 TRACE），看 `printActiveChannels` 每轮输出。

### L4 跨线程与定时器（多线程安全的精髓，0.5~1 天）
读：`runInLoop/queueInLoop/doPendingFunctors/wakeup`(EventLoop.cpp)、`lib/EventLoopThread.cpp`、`lib/EventLoopThreadPool.cpp`、`lib/TimerQueue.cpp`。
要回答：
- 为什么"跨线程回调"不用锁保护数据，而是把任务 queue 到目标 IO 线程执行？（one loop per thread 的免锁本质）
- eventfd 的读写各发生在哪？`callingPendingFunctors_` 为什么能防"唤醒丢失"？
- `EventLoopThread::startLoop()` 怎么与子线程握手？（mutex+条件变量等 loop_ 非空）
- TimerQueue 为什么用 `map<expiration, Timer*>` + timerfd？addTimer/cancel 如何保证线程安全？

### L5 base 支撑组件（随用随查即可，0.5 天）
`Buffer`（三段式 readIndex/writeIndex + readFd 的 readv+extrabuf 技巧）→ `Socket/SocketOps/InetAddress`（RAII 与系统调用薄封装）→ `Logging/LogStream` → `Thread/CurrentThread/CountDownLatch` → `WeakCallback`（弱回调）→ `Classes.hpp`(noncopyable)。
这些是"工具"，不需要一次读透，遇到再回来。

---

## 2. 边读边对照原书（最高效路径）

| 项目文件 | 原书对应 |
|---|---|
| EventLoop/Channel/Poller/EPollPoller | ch8.0~8.1 + 8.13（s00→s05） |
| TimerQueue | ch8.2/8.3.1（s02） |
| runInLoop/EventLoopThread | ch8.3（s03） |
| Acceptor→TcpServer→TcpConnection | ch8.4~8.9（s05~s09） |
| 多线程 TcpServer | ch8.10 |
| Connector/TcpClient | ch8.11~8.12 |
| Buffer 设计 | ch7.4 + ch8.7 |
| 日志设计 | ch5 |
| 线程同步/对象生命期 | ch1、ch2 |
| HTTP 层 | 无直接对应（可参考 muduo 官方 examples/http） |

> 建议：先读 `.work/notes/ch08.md`（已经按你项目逐文件对照过），再决定要不要翻原文。

---

## 3. 把"已知缺陷"当阅读理解测试（读到=读懂）

以下 bug 都在库里，若你读代码时能**自己定位出**它们，说明真读懂了：
1. `EventLoop::quit()` 的 wakeup 条件写反（应"非本线程才唤醒"）——已确认，未修
2. `Connector::start()` 把 `connect_` 置 false（应 true）→ TcpClient 永不发起连接——已确认，未修
3. 跨线程 `TcpConnection::send(string_view)` 只 bind 了 `message.data()` 指针未拷贝 → 悬垂——已确认，未修
4. `sockets::bind/connect` 传 `sizeof(struct sockaddr)=16`（应 sockaddr_in6=28）→ IPv6 截断——已确认，未修
5. 其他小项：EpollPoller 用当前 errno 判 EINTR、Acceptor `connfd>0` 应为 `>=0`、`setHightWaterMarkCallback` 拼写错等（详见 `.work/notes/ch08.md §5`）

## 4. 验证工具包
- **日志**：`Logger::setLogLevel` 开到 TRACE（EventLoop 里有 printActiveChannels）
- **gdb**：断 newConnection/handleRead/handleClose；`thread apply all bt` 查死锁
- **strace**：`strace -f -e trace=network,epoll_ctl,epoll_wait -p <pid>`
- **fd 观察**：`ls -l /proc/<pid>/fd` 看每个连接
- **压测/行为**：curl -v、wrk、/dev/tcp 手写小请求

## 5. 通关检验（可选）
- 不看代码，给"TcpServer 收到新连接"到"连接关闭"画完整时序图（含线程切换）
- 把本库与 muduo 原版 diff 一遍，说出每个差异的动机
- 亲手在 app 里实现 ch7 的 echo 或文件传输示例（10~50 行）
- 修复上面 1~4 中任意一个 bug 并解释根因

---

## 6. 一句话心智模型
> **一个 EventLoop 管一个线程内的所有 fd（IO 事件、定时器、唤醒 fd 都是 Channel）；
> 跨线程要碰别人的数据？不碰——把代码"搬"过去（runInLoop）；
> 对象的生死由 shared_ptr 管，回调用弱引用保活（tie / WeakCallback）；
> 于是网络库在 N 个线程里各跑各的 Reactor，互不加锁。**
