# myMuduo 源码阅读思考指南

> **用法**：先读本文件每一节的「作用 / 为什么这么设计」建立地图，再进源码。
> 关键代码处已贴 `// [读码思考] ……？` 注释——读到就停下来想。
> 本文件收「不适合贴在代码上」的跨文件/对比性问题。
> **先自己答，再看 `STUDY_ANSWERS.md`。**

## 0. 总架构（先看这张图再读代码）

```
                    ┌─────────────────────────────────────┐
   业务层            │ app/http_server  (main/Router/…)    │
                    └──────────────┬──────────────────────┘
                    ┌──────────────▼──────────────────────┐
   协议层            │ http/  HttpContext·Request·Response·Server │
                    └──────────────┬──────────────────────┘
                    ┌──────────────▼──────────────────────┐
   TCP 层            │ TcpServer / TcpConnection / TcpClient │
                    │ Acceptor / Connector                  │
                    └──────────────┬──────────────────────┘
                    ┌──────────────▼──────────────────────┐
   Reactor 核心      │ EventLoop · Channel · Poller(EPoll)  │
                    │ TimerQueue · EventLoopThread(Pool)    │
                    └──────────────┬──────────────────────┘
                    ┌──────────────▼──────────────────────┐
   基础组件          │ Buffer · Socket/SocketOps · InetAddress│
                    │ Thread · Logging · Timestamp · …      │
                    └─────────────────────────────────────┘
```

**主线设计原则（贯穿全库，读每个文件都对照）**
1. **one loop per thread**：一个 EventLoop 只属于一个线程；跨线程协作一律 `runInLoop`/`queueInLoop`，不共享可变状态加锁。
2. **主从 Reactor**：baseLoop 只 accept，连接 IO 丢给 ioLoop 池。
3. **RAII + noncopyable**：fd/loop 等资源类禁止拷贝。
4. **shared_ptr/weak_ptr 管生命周期**：回调异步、跨线程时必须保活，用 `WeakCallback` 打破环。
5. **值语义小对象**：Timestamp/Date/TimerId 按值传，进寄存器。

---

# L0 基础组件

## include/Classes.hpp
- **作用**：`memZero` / `implicit_cast` / `noncopyable` 三件小工具，是全库所有权语义的统一出口。
- **为什么这么设计**：管理 fd/loop 的类绝不能被复制（否则双 close）。`noncopyable` 用 protected 析构防止通过基类指针删除；`implicit_cast` 在模板推导中显式声明「允许安全隐式转换」，与 `static_cast` 的强制意图区分。
- **其余思考题**：
  1. `noncopyable` 同时 delete 了 const/非 const 拷贝构造，是否重复？未显式 delete 移动构造时，移动语义实际是怎样的？
  2. 若资源类既想 noncopyable 又想支持「所有权转移」（fd 移交），该如何扩展？
  3. `implicit_cast` 参数 `From const&` 返回 `To`（值）；`To` 是引用时有什么陷阱？
- **代码内注释**：`implicit_cast` 边界、`noncopyable` protected 析构。

## include/Exception.hpp + lib/Exception.cpp
- **作用**：携带调用栈的异常；构造即抓栈，`what()`/`stackTrace()` 分供日志与诊断。
- **为什么这么设计**：栈在抛出点才有信息量，catch 后再抓往往已退栈。`demangle=false` 让构造路径少做符号解码。网络主循环几乎不用异常（热路径用日志+abort），Exception 主要出现在启动/线程入口等「错误必须留证据」路径。
- **其余思考题**：
  1. 为何继承 `std::exception`？`catch (const Exception&)` 与 `catch (const std::exception&)` 顺序要求？
  2. `throw;` rethrow 时栈不更新，是否可接受？
  3. 若 `message_`/`stack_` 改成 `string_view` 或固定数组，会带来什么问题？
- **代码内注释**：`what()` 生命周期、stack 拥有型字符串、构造即抓栈。

## include/CurrentThread.hpp + lib/CurrentThread.cpp
- **作用**：线程本地信息中心——缓存 tid、预格式化线程号、线程名；`stackTrace`/`sleepUsec`/`isMainThread` 辅助。日志前缀与异常栈都依赖它。
- **为什么这么设计**：`gettid()` 是系统调用而日志几乎每条都打线程号——**thread_local 缓存 + 惰性初始化**把 syscall 从热路径拿掉。手写 demangle 是因为 C++ 符号可读性对排障至关重要。
- **其余思考题**：
  1. `t_tidString` 预格式化 `%5d ` 对日志对齐的作用？线程数极大时宽度够吗？
  2. `isMainThread` 用 `tid()==getpid()`；fork 之后呢？
  3. 静态库部署时 `backtrace_symbols` 会退化成什么样？
  4. 两个线程同时首次调用 `tid()`，会否重复 `cacheTid()`？
  5. 缓存永不刷新：什么情况下 tid 会「看起来该变」却仍用旧值？
- **代码内注释**：`__thread` vs `thread_local`、为何缓存 tid、`__builtin_expect`、stackTrace 跳帧、demangle free。

## include/Timestamp.hpp + lib/Timestamp.cpp
- **作用**：Unix 纪元微秒数的值类型；定时器、日志时间戳、消息到达时间的统一时间原语。
- **为什么这么设计**：只包一个 `int64_t` 是**值语义 + 可平凡拷贝**——按值传、进寄存器、可作 map 键。微秒精度是 muduo 定时器与性能分析的要求。`explicit` 防止 int64 被静默当时间用。哨兵 `invalid()==0` 省掉 optional 分支。
- **其余思考题**：
  1. `now()` 用 `gettimeofday`（墙钟）；NTP 跳变时定时器会怎样？单调时钟为何不放这里？
  2. 比较运算符只提供 `<`/`==`，对 `std::map` 够用吗？
  3. `toFormattedString` 的微秒部分算式与格式宽度（`%04d`）是否可疑？下游解析应以哪个为准？
  4. `timeDifference` 返回 `double` 秒；跨天差值精度够吗？
- **代码内注释**：explicit 构造、invalid 哨兵、fromUnixTime 合成规则、static_assert 同大、toFormattedString 量纲。

## include/Date.hpp + lib/Date.cpp
- **作用**：格里高利历纯日期，内部用儒略日数（Julian Day Number）表示。服务日志日切、定时器「按天」语义、TimeZone 日期换算。
- **为什么这么设计**：用单个 `int` 儒略日而不是 y/m/d 三元组，把「加减天数、比大小、算星期」变成 O(1) 整数运算，闰年/大小月全部消掉。不可变、值语义，与 Timestamp 一脉相承。
- **其余思考题**：
  1. `kJulianDayOf1970_01_01` 静态初始化 vs 编译期计算？
  2. `Date(int julianDayNum)` 与 `Date(int,int,int)` 如何避免歧义？
  3. `yearMonthDay()` 每次逆变换，`year()/month()/day()` 各调一次是否重复？
  4. 公历改历（1582）会被儒略日模型掩盖吗？
  5. 与 `TimeZone::DateTime` 相比，`Date` 为何不带时分秒？
- **代码内注释**：按值传前提、weekDay +1 偏移、儒略日整数公式、struct tm 的 +1900/+1。

## include/TimeZone.hpp + lib/TimeZone.cpp
- **作用**：解析 IANA TZif 时区文件（或固定 UTC 偏移），在 UTC 纪元秒与本地墙钟 `DateTime` 间双向换算，处理夏令时切换/重叠/跳空。日志本地化依赖它。
- **为什么这么设计**：时区复杂度来自①规则随历史变②本地墙钟→UTC 一对多/零③TZif 多版本。自解析 TZif（转移表 + `upper_bound`）可控、可测、无 libc 全局状态；`shared_ptr<Data>` 让 TimeZone 可拷贝共享规则表。明确拒绝闰秒（一分钟恒 60 秒）。
- **其余思考题**：
  1. `China()` 固定 GMT+8 无 DST，与真实历史（1986–1991 有 DST）不符——对过去日志换算意味着什么？
  2. offset 查询失败 fallback 按 UTC 解释，日志时钟会漂多少？
  3. TZif v2 跳过 32 位块如何规避 2038？忽略 v3 扩展有何风险？
  4. 把 TimeZone 塞进 Timestamp 会破坏什么？
- **代码内注释**：1970~2100 截断、shared_ptr 共享、闰秒拒绝、findLocalTime 的 sentry、skip/repeat 歧义、VLA。

## include/LogStream.hpp + lib/LogStream.cpp
- **作用**：无锁前端高性能流式日志缓冲。`FixedBuffer` 固定容量、`LogStream` 重载 `operator<<`、`Fmt` 支持格式化数值。只负责「格式化到内存」，不落盘。
- **为什么这么设计**：iostream 太慢、sprintf 格式串易错 → 自研 itoa（Matthew Wilson 技巧）+ 固定缓冲，热路径零 malloc。写不下宁可丢也不扩容。`Fmt` 保留 snprintf 是 `%x`/`%p` 逃生舱。
- **其余思考题**：
  1. `kSmallBuffer=4000` / `kLargeBuffer=4e6` 各用在何处？本工程无 AsyncLogging 时如何分工？
  2. `formatSI`/`formatIEC` 阈值分支 vs 循环单位表，可读性差却分支可预测——值得吗？
  3. `operator<<(const void*)` 打 ASLR 地址会引入安全隐患吗？
  4. `LOG_INFO << a << b` 产生的临时对象如何构造？禁止拷贝省了什么？
- **代码内注释**：avail()>len 预留、cookie 调试钩子、重载集合 vs 模板、Fmt 双路径、digits 表、INT_MIN、formatInteger 静默跳过、浮点留 libc。

## include/Logging.hpp + lib/Logging.cpp
- **作用**：用户可见日志门面。六级日志、`LOG_*` 流式宏、四件套前缀（时间/线程号/级别/源文件行号，TRACE/DEBUG 附函数名），`~Logger` 统一提交。可替换输出/刷新/时区。
- **为什么这么设计**：**RAII 提交**——`LOG_INFO << …` 展开为临时 Logger，语句结束析构才 `finish()+g_output`，保证一条日志原子成行。`SourceFile` 编译期截 basename，热路径零 strlen。时间字符串按线程缓存 `t_lastSecond`。**本工程未实现 AsyncLogging**，默认同步 `fwrite(stdout)`。
- **其余思考题**：
  1. `strerror_tl` 假定 GNU 版 `strerror_r`（返回 char*）；XSI 版会怎样？
  2. `g_logLevel` 等全局无原子/锁；运行中 `setLogLevel` 是数据竞争吗？
  3. 为何 INFO 单独省略 `__func__`？
  4. 若接 AsyncLogging，`OutputFunc(const char*,int)` 接口够吗？
- **代码内注释**：级别绑字段、SourceFile 编译期截取、RAII 提交、if/else 吞噬、TLS 时间缓存、FATAL abort。

## include/CountDownLatch.hpp + lib/CountDownLatch.cpp
- **作用**：等待计数归零后一次性放行所有等待者（Java CountDownLatch 移植）。
- **为什么这么设计**：mutex + condition_variable + 谓词等待防虚假唤醒。表达「一次开门、永久放行」的事件语义。注意 `Thread::start` 实际改用 C++20 `std::latch`，本类更多是教学对照——同一仓库并存两种闩，正说明「标准库有则优先用标准库」。
- **其余思考题**：
  1. `countDown` 锁内 `notify_all` vs 锁外通知的经典 trade-off？
  2. `getCount` 的契约是「观测快照」，如何定位？
  3. 与 `std::latch`/`std::barrier` 相比，自研的教学/工程价值？
- **代码内注释**：mutable 是否必要、无 reset 的竞态、wait 谓词、归零才 notify。

## include/Thread.hpp + lib/Thread.cpp
- **作用**：POSIX 线程生命周期封装——创建、命名、内核 tid、join/detach、入口异常兜底、fork 后重置、全局线程计数。`EventLoopThread` 的底层依赖。
- **为什么这么设计**：选 **pthread 而非 std::thread** 是因为需要 `SYS_gettid`、`pthread_detach`、`pthread_atfork`、`prctl(PR_SET_NAME)`——std::thread 拿不到 tid。`ThreadData` 堆分配由新线程 delete，避免生命周期交错。**latch 握手**保证 `start()` 返回时 tid 已就绪。
- **其余思考题**：
  1. `setDefaultName` 无条件 `fetch_add` 计数，即使用户已命名——`numCreated` 语义是什么？
  2. 线程入口 `catch (...)` 最后 `throw;` 再抛到哪里？与前两个分支 `abort()` 策略为何不一致？
  3. 二次 join/detach 会怎样？
  4. `pthread_create` 成功但 `latch_.wait()` 前线程已跑完 `count_down`，安全吗？
  5. 为何 `tid_` 用 `pid_t` 而 `pthreadId_` 用 `pthread_t`？可否混用？
- **代码内注释**：pthread vs std::thread、latch 握手、ThreadData name_ 未初始化、tid 握手时序、started_ 未置位、after_fork。

## include/WeakCallback.hpp
- **作用**：把「可能已析构的对象成员函数」包装成可安全调用的 `std::function`；持 `weak_ptr`，到期 `lock()` 成功才调用。
- **为什么这么设计**：连接已断但定时器回调仍到点是经典悬挂。持 `shared_ptr` 会延长寿命成环；`weak_ptr` + 临时 `lock()` 把生命周期缩短到一次调用。对比 `std::bind` 裸捕获 this：后者 100% 悬挂。
- **其余思考题**：
  1. 注释掉的 `LOG_TRACE << "expired"` ——静默跳过 vs 可观测性如何权衡？
  2. 栈对象 / `unique_ptr` 管理的对象能否用 `makeWeakCallback`？
  3. 传裸 `CLASS*` vs 传 `shared_ptr` 的利弊？
- **代码内注释**：weak_ptr 而非 shared_ptr、lock 后裸指针的存活约定。

## include/Callback.hpp
- **作用**：全库回调类型清单（连接/关闭/写完成/高水位/消息/定时器）+ 默认空实现。TcpServer/TcpConnection/TcpClient 对外 API 的类型契约层。
- **为什么这么设计**：`using` 统一签名便于一处改全处改。连接相关回调统一传 `TcpConnectionPtr`（shared_ptr）而非裸引用——回调可能异步、必须延长寿命。提供 `default*Callback` 降低原型门槛。
- **其余思考题**：
  1. 为何写路径有 HighWaterMark 背压信号，读路径没有对等物？
  2. `using std::placeholders::_1` 泄漏到头文件全局——有何风险？
  3. `DefalutConnectionCallback` 拼写错误对 API 演进的代价？
  4. `Timestamp` 按值传而不是 `const Timestamp&`——编译器如何选？
- **代码内注释**：shared_ptr 传参约定、default 回调利弊。

## include/Endian.hpp
- **作用**：网络字节序（大端）↔ 主机字节序的成对转换（16/32/64）。被 InetAddress/协议解析使用。
- **为什么这么设计**：统一命名消除「BSD 名 vs GNU 名」记忆负担；显式转发可内联零开销。对比手写移位：`endian.h` 在现代编译器下已是最佳指令选择。
- **其余思考题**：
  1. 非 glibc/非 Linux 时断在哪？muduo 是否承诺跨平台？
  2. 协议要传 float/double 时网络化策略？
  3. 与 `SocketOps` 的 `sockaddr_cast` 相比，抽象层次差在哪？
- **代码内注释**：封装意义、16/32/64 成对 vs 模板。

---

# L1 EventLoop 核心

## include/Channel.hpp + lib/Channel.cpp
- **作用**：fd 与 EventLoop/Poller 之间的事件分发适配器——保存「关心的事件」、接收「就绪的事件」、绑定读/写/关/错四回调。**不拥有 fd**。上层 Acceptor/TcpConnection/TimerQueue/wakeup 都通过它接入 reactor。
- **为什么这么设计**：把「fd 监听」与「业务回调」解耦。`events_`/`revents_` 分离是 poll/epoll 语义的自然映射。不拥有 fd 则由 Socket/Acceptor 决定 close 时机，避免 double-close。`tie`/guard 专治「回调里把自己析构掉」的经典悬垂。
- **其余思考题**：
  1. 为何保存 `EventLoop* loop_` 反向指针？
  2. `addedToLoop_`/`eventHandling_` 调试标志去掉会在生产暴露出哪些难查 bug？
  3. 回调用 `std::function` vs 继承虚函数，取舍？
  4. 一个 Channel 能否挂到两个 EventLoop？
  5. `enableWriting` 无线程断言，错误在哪层暴露？
  6. `readCallback_` 带 Timestamp 而其余不带——不对称从何而来？
  7. `eventsToString` 只覆盖 poll 位；EPOLLET/ONESHOT 会怎样？
- **代码内注释**：tie weak_ptr、enableReading 必须 update、不拥有 fd、events_/revents_ 分离、index_ 三态、析构断言、remove 要求 disableAll、RAII guard、POLLHUP 顺序。

## include/Poller.hpp + lib/Poller.cpp + lib/DefaultPoller.cpp
- **作用**：IO 多路复用抽象基类（`poll`/`updateChannel`/`removeChannel`/`hasChannel`）+ `channels_` 注册表 + 静态工厂 `newDefaultPoller`。
- **为什么这么设计**：把 epoll/poll/kqueue 藏在虚接口后（策略模式），EventLoop 只依赖抽象——可移植、可 mock 测试。工厂独立 `DefaultPoller.cpp` 隔离头文件依赖（Poller.hpp 不必 include EPollPoller.hpp）。
- **其余思考题**：
  1. `poll` 返回 `Timestamp` 的统一时间戳意义？
  2. `ChannelList` 用 out-param `vector<Channel*>` 而非返回值？
  3. `channels_` 用 `std::map` 而非 `unordered_map` 的影响？
  4. 若 EPollPoller 析构时 `channels_` 非空，应 assert 还是静默清理？
  5. 没有 PollPoller 时保留工厂层是否过度设计？
- **代码内注释**：虚接口扩展性、工厂拆 .cpp、assertInLoopThread 委托、channels_ protected、虚析构、hasChannel 指针比对、返回裸指针契约。

## include/EPollPoller.hpp + lib/EpollPoller.cpp
- **作用**：epoll 后端完整实现——`poll` 调 `epoll_wait` 并倍增缓冲；`fillActiveChannels` 用 `data.ptr` 还原 Channel*；`updateChannel`/`removeChannel` 按 **kNew/kAdded/kDeleted 三态**翻译成 EPOLL_CTL_*。
- **为什么这么设计**：三态机是灵魂——kDeleted 表示「用户态仍注册但已从内核摘除」（为快速恢复），Channel 短暂 disableAll 后再 enable 不必走完整移除/添加。`data.ptr` 直接存 Channel* 取代 fd 查表，poll 返回 O(1) 定位。`static_assert` 确认 poll 与 epoll 事件位同值。
- **其余思考题**：
  1. `static_assert(EPOLLIN==POLLIN)` 这种「位值巧合依赖」牢靠吗？
  2. `epoll_wait` 返回 EINTR 只记日志不重试——谁消化？
  3. 两个 Channel 注册同一 fd，现有 assert 能否抓到？
  4. `events_.resize*2` 改收缩策略有何代价？
  5. 为何 `poll()` 取 `&*events_.begin()` 而非 `events_.data()`？
  6. `epoll_create(EPOLL_CLOEXEC)` vs `epoll_create1`——用法是否可疑？
- **代码内注释**：三态含义、扩容边界、data.ptr 生命周期、kNew/kDeleted 都 ADD、isNoneEvent→DEL、removeChannel 分支、DEL 失败可接受。

## include/EventLoop.hpp + lib/EventLoop.cpp
- **作用**：reactor 核心——一个线程一个 loop，内含 Poller、TimerQueue、wakeupFd_、待执行任务队列。`loop/quit/runInLoop/queueInLoop` + 定时器接口 + 线程归属断言。
- **为什么这么设计**：**one loop per thread** 通过构造时绑定 `threadId_` + 关键路径 `assertInLoopThread` fail-fast 强制。`pendingFunctors_` 用 mutex（任意线程可 queueInLoop），IO 状态不加锁（仅 loop 线程触碰）——**锁边界刻意收窄**。`wakeupFd_`（eventfd）解决「loop 阻塞在 poll 时如何被其他线程叫醒」——poll 只认 fd，所以塞一个假 fd 进同一 poller（统一事件源）。
- **其余思考题**：
  1. `quit_` 是 atomic 而 `looping_`/`eventHandling_` 不是——跨线程需求差在哪？
  2. `context_` 用 `std::any` 的分层风险？
  3. 定时器接口为何放 EventLoop 而非独立 TimerService？
  4. 若 `pendingFunctors_` 换无锁队列，哪些不变量要重新论证？
  5. `IgnoreSigPipe` 全局静态——为何网络库要统一忽略 SIGPIPE？
  6. `kPollTimeMs=10000` 与定时器精度如何相互影响？
  7. `wakeup()` 写失败只打日志；eventfd 满了怎么办？
  8. `runInLoop` 值传递 `Functor cb` 再 move 而非 `Functor&&`？
- **代码内注释**：thread_local 一线程一 loop、loop 三步、**quit 条件疑似写反**、runInLoop 同步执行隐患、queueInLoop 防丢失唤醒、doPendingFunctors swap、callingPendingFunctors_、wakeupFd/eventfd、锁边界。

## include/EventLoopThread.hpp + lib/EventLoopThread.cpp
- **作用**：封装「一条专属线程 + 一个 EventLoop」的线程单元；`startLoop()` 启动线程并阻塞等到 loop 创建好，返回可跨线程使用的 `EventLoop*`。
- **为什么这么设计**：loop 对象生命周期与线程生命周期纠缠——用 mutex+cond 保护 `loop_` 指针交接：子线程创建完栈上 EventLoop 后写入并 notify，主线程 wait 到非空才返回。栈上创建 loop 使生命周期严格等于线程函数存活期，配合 join 不会出现「线程死了 loop 还在被调用」。
- **其余思考题**：
  1. `exiting_` 与 `loop_->quit()` 为何两套标志？
  2. 为何返回 `EventLoop*` 而非 `EventLoop&`？
  3. 若 `ThreadInitCallback` 里再调 `startLoop`，会死锁吗？
  4. `loop_` 空时析构跳过 join，会不会泄露线程？
- **代码内注释**：GUARDED_BY 与原子指针、cond_ vs CountDownLatch、callback_ 跨线程约定、startLoop 握手竞态、栈上 loop 生命周期、notify 锁内/锁外、loop_=nullptr 后旧指针。

## include/EventLoopThreadPool.hpp + lib/EventLoopThreadPool.cpp
- **作用**：管理一组 EventLoopThread；`start` 创建 numThreads_ 条 IO 线程，`getNextLoop`/`getLoopForHash` 为新连接分配 EventLoop。`baseLoop_` 是主 loop（通常只跑 accept）。
- **为什么这么设计**：**主从 Reactor**——主 loop 接受连接，子 loop 各自 poll，连接绑定后不再迁移。round-robin 默认均衡，`getLoopForHash` 提供粘性绑定。numThreads_=0 时全部落 baseLoop_（单线程退化情形）。串行启动是因为每个 `startLoop()` 阻塞到就绪，start 返回后全部可安全投递。
- **其余思考题**：
  1. `setThreadNum` 必须在 `start` 前调用——运行期改会破坏什么？
  2. `loops_` 存裸指针指向子线程栈上对象；谁保证活过整个池生命周期？
  3. 没有 `stop()`，停止全靠析构——对 TcpServer 退出语义的影响？
  4. `getNextLoop` 改原子自增能否去掉 `assertInLoopThread`？
  5. `char buf[name_.size()+32]` 是 VLA，非标准 C++——风险？
- **代码内注释**：baseLoop_ 不轮转、started_ 一次启动、next_ 轮转 vs 负载、threads_/loops_ 所有权、串行启动、numThreads_==0、轮转排除 baseLoop、getLoopForHash 权衡。

---

# L2 网络与 Buffer

## include/Buffer.hpp + lib/Buffer.cpp
- **作用**：应用层收发缓冲——三段式 `prependable | readable | writable`（`readIndex_`/`writeIndex_`），支持自动扩容、`readFd`（readv+extrabuf 技巧）。
- **为什么这么设计**：不用 vector 头删是因为 O(n) 搬移；三段式让读写指针单调前进，retrieve 后数据留在前部供 prepend（协议头预留 8 字节）。`readFd` 用 `readv` + 64KB 栈上 extrabuf，**大多数情况下内核缓冲一次读完且不碰 vector 扩容**。
- **其余思考题**：
  1. `kCheapPrepend=8` 预留的作用？为何是 8 不是 0 或更大？
  2. `readableBytes`/`writableBytes`/`prependableBytes` 的不变式？
  3. `ensureWritable` 的 `makeSpace` 何时搬移、何时只扩容？
  4. 与 muduo 原版相比，这里少了 `readFd` 返回后的 errno 处理吗？
- **代码内注释**：CRLF 约定、readv+extrabuf、writable==0、静默 retrieveAll、resize vs reserve、FIXME 搬移、std::copy 重叠、writeIndex_ 重算。

## include/SocketOps.hpp + lib/SocketOps.cpp
- **作用**：系统调用薄封装——create/bind/listen/accept/connect/read/write/shutdown/close + 地址转换（toIp/toIpPort/fromIpPort）+ getsockopt 错误读取。全部放 `sockets::` 命名空间。
- **为什么这么设计**：把「OrDie 失败策略」「错误分类（可恢复 vs 致命）」「IPv4/IPv6 sockaddr_cast」集中一处，上层 Socket/Acceptor/Connector 只谈语义不谈 errno。`accept4`/`SOCK_NONBLOCK|SOCK_CLOEXEC` **原子设置**避免 fd 泄漏竞态。
- **其余思考题**：
  1. `bind` 长度参数写死 `sizeof(*addr)`（即 sizeof(sockaddr)=16）——IPv6 时正确吗？
  2. `backlog` 固定 `SOMAXCONN`——过大/过小的后果？
  3. `close` 失败也 LOG_SYSFATAL；EINTR 时 Linux 上 fd 是已关还是未关？
  4. `getSocketError` 读 SO_ERROR 后内核会清掉错误——第二次读还会返回同一错误吗？
  5. 为何 `inet_pton` 失败只打日志，而 `bindOrDie` 失败即死？
- **代码内注释**：非原子 fcntl 回退、sockaddr_cast 非 const、SOCK_NONBLOCK 原子、family 透传、backlog、accept4、错误分类、EINTR、close/shutdown 策略、toIp 分支、toIpPort 的 `[]`、self-connect、SO_ERROR 语义。

## include/InetAddress.hpp + lib/InetAddress.cpp
- **作用**：`sockaddr_in`/`sockaddr_in6` 的 C++ 封装——构造（端口/回环/IPv6）、字符串互转、`resolve` 域名解析、字节序转换。
- **为什么这么设计**：内部存 `sockaddr_in6` 大小（`static_assert` 同大），IPv4 复用前缀字段——**一个类同时装 v4/v6**，靠 `sin6_family` 区分。字节序转换集中在 Endian.hpp。
- **其余思考题**：
  1. `resolve` 只支持 AF_INET（assert）——与构造函数「看起来支持 IPv6」是否矛盾？
  2. `resolve` 只填 `sin_addr`、不改 family/port——调用方责任？
  3. `thread_local char t_resolveBuffer[64*1024]` 每线程 64KB——线程数很多时代价？
  4. `port()` 转主机序、`portNetEndian()` 保网络序——如何用类型系统防选错？
- **代码内注释**：全局 sockaddr_cast 未定义、-Wold-style-cast、sizeof 相等、sin6_scope_id、INADDR_ANY 双重转换、字符串猜 v4/v6、string_view 要求 NUL、ipv4NetEndian、resolve 只补 IP、thread_local 64KB。

## include/Socket.hpp + lib/Socket.cpp
- **作用**：fd 的 RAII 封装——持有 `sockfd_`，析构 close；提供 bind/listen/accept/shutdownWrite 及套接字选项（ReuseAddr/ReusePort/TcpNoDelay/KeepAlive）。
- **为什么这么设计**：**noncopyable + RAII** 防双 close。选项 setter 集中在 Socket，系统调用细节在 SocketOps。`bindOrDie`/`listen` 失败即死是「启动阶段错误不可恢复」的取舍。
- **其余思考题**：
  1. `setsockopt` 返回值全部忽略——失败如何察觉？
  2. `accept` 用 `sockaddr_in6` 接对端——IPv4 连接进来时内核写的是什么？
  3. `getTcpInfo` 只导出部分字段且硬编码 snprintf 格式——扩展性？
  4. `TCP_NODELAY` 对交互式小包是优化、对批量传输是劣化——默认该开吗？
- **代码内注释**：析构 close、memZero+getsockopt、snprintf 截断、TcpInfo 格式、bindOrDie、listen backlog、sockaddr_in6 接 v4、shutdownWrite 后仍可读、NODELAY/ReuseAddr/ReusePort/KeepAlive。

## include/Acceptor.hpp + lib/Acceptor.cpp
- **作用**：监听 socket 的封装——nonblocking listenfd + Channel，`handleRead` 里 accept 并回调 `newConnectionCallback`。只在 **baseLoop** 跑。
- **为什么这么设计**：listenfd nonblocking 防止 accept 风暴卡住整个 loop。**idleFd_ 技巧**：预先 `open("/dev/null")` 占一个 fd，EMFILE 时 close(idleFd)→accept→close(connfd)→再 open 占坑，优雅应对进程 fd 耗尽。
- **其余思考题**：
  1. `std::bind(this)` 裸指针绑定——Acceptor 不是 enable_shared_from_this，生命周期靠谁保证？
  2. 析构顺序：先摘 Channel 再 close idleFd_——反过来会怎样？
  3. 为何 `listen()` 再 `enableReading()` 而不是反过来？
  4. 无连接数上限——恶意/过载时 accept 风暴如何影响 TcpServer？
  5. `connfd==0` 是否可能？只判 `>0` 会不会丢弃合法 fd 0？
  6. EMFILE 有对称处理，ENFILE（系统级）为何没有？
- **代码内注释**：直接 open/fcntl/close idleFd_、构造即 bind+LOG_SYSFATAL、nonblocking 理由、预先占坑、裸指针绑定、析构顺序、listen 再 enableReading、无上限、assertInLoopThread、connfd==0、EMFILE/ENFILE、占坑时序。

## include/Connector.hpp + lib/Connector.cpp
- **作用**：非阻塞 connect + 重试定时器。只在 **TcpClient** 用。状态机 kDisconnected/kConnecting/kConnected。
- **为什么这么设计**：非阻塞 connect 的 EINPROGRESS 需要等 EPOLLOUT/EPOLLERR 才能知道结果；失败用 `runAfter` 退避重试。把「尚未建立连接的重试语义」与「已建立连接的读写」拆开——TcpConnection 专管后者。
- **其余思考题**：
  1. 重试用 `runAfter` 却不保存 TimerId——如何 cancel？
  2. `assert(!channel_)` 说明「connecting 中不能直接析构」——何时会踩？
  3. `start()` 把 `connect_` 置 false 再 queueInLoop——与 `startInLoop` 的关系？
  4. `start`/`stop` 都 queueInLoop 但绑 `this` 不绑 shared_from_this——悬垂风险？
  5. 注释写「连接建立了就停止」但代码是 assert 崩溃——设计意图？
  6. 自连接（self-connect）具体如何发生？
- **代码内注释**：runAfter 不保存 TimerId、assert(!channel_)、connect_ 时序、裸 this 绑定、重复 start assert、注释 vs 代码。

---

# L3 TCP 与定时器

## include/TcpConnection.hpp + lib/TcpConnection.cpp
- **作用**：一条 TCP 连接的抽象——拥有 Socket/Channel、输入输出缓冲、**四态状态机**（kConnecting/kConnected/kDisconnecting/kDisconnected）、五类回调。用 `shared_ptr` + `enable_shared_from_this` 管生命周期。
- **为什么这么设计**：`enable_shared_from_this` 让回调里安全传 `shared_from_this()`，引用计数接管保活——裸 this 时 ioLoop 的 pending functor 可能 UAF。四态多出 `kDisconnecting` 区分「已请求关闭但仍在刷写缓冲」和「已完全断开」。独立 `outputBuffer_` 让非阻塞写不完的数据排队。**close(fd) 推迟到析构**且尽量在 baseLoop，方便 fd 泄漏检测。
- **其余思考题**：
  1. `channel_->tie(shared_from_this())` 解决什么？不 tie 会怎样？
  2. `context_`（std::any）的设计意图？为何不做成模板参数？
  3. `highWaterMark_` 默认 64MB 的权衡？
  4. `connected()`/`disConnected()` 只查 `state_` 无锁/atomic——隐含什么线程约定？
  5. `sendInLoop` 写失败区分 EWOULDBLOCK 与 EPIPE/ECONNRESET——为何后者设 faultError？
  6. `writeCompleteCallback_` 用 `queueInLoop` 而非 `runInLoop`？
  7. 析构 `assert(state_==kDisconnected)`——状态机漏转如何暴露？
- **代码内注释**：enable_shared_from_this、kDisconnecting、outputBuffer_、TcpConnectionPtr 生命周期、send 跨线程 string_view FIXME、sendInLoop 直写条件、高水位边沿、shutdown 半关闭、shutdownInLoop、forceCloseWithDelay WeakCallback、connectEstablished/Destroyed 两次线程转移、handleClose 不 close(fd)、closeCallback_ 必须最后。

## include/TcpServer.hpp + lib/TcpServer.cpp
- **作用**：服务器门面——持 Acceptor 监听、EventLoopThreadPool 分发 ioLoop、`connections_` map 管全部活跃连接。暴露连接/消息/写完成回调与线程数配置。
- **为什么这么设计**：连接表用 `map<string, TcpConnectionPtr>` 以连接名为 key（fd 会复用，name 由 ipPort+nextConnId 唯一构造）。`connections_` **只在 baseLoop 线程访问故无需加锁**。`started_` atomic 保证 `start()` 幂等。`newConnection` 在 baseLoop 创建对象但 `connectEstablished` 投给 ioLoop——**Channel 必须在其归属 EventLoop 上 enableReading**。
- **其余思考题**：
  1. `nextConnId_` 是普通 int 非 atomic，安全吗？在哪个线程自增？
  2. 为何不暴露 `connections_` 遍历接口？
  3. `setThreadNum` 必须在 `start()` 前——启动后改会怎样？
  4. `assert(n==1)` 在 erase 后——防御性设计还是缺陷？
  5. 为何 `Acceptor::listen` 要 `runInLoop` 而不直接调？
- **代码内注释**：kReusePort、threadPool_ shared_ptr、connections_ name key、析构先 reset、connectEstablished 投 ioLoop、closeCallback 跨线程、removeConnectionInLoop 用 queueInLoop。

## include/TcpClient.hpp + lib/TcpClient.cpp
- **作用**：客户端门面——组合 Connector 负责非阻塞连接/重试，持有一个当前 `TcpConnectionPtr`。`connection()` 是线程安全访问入口。
- **为什么这么设计**：mutex 保护 `connection_`（ioLoop 写、任意线程读）——与 TcpServer 单线程连接表形成对比。`retry_` 与 `connect_` 拆成两个 atomic：前者是「策略是否允许重试」，后者是「用户是否还想要连接」。析构时看 `connection_.unique()` 决定是否 forceClose，并**改绑 closeCallback** 消除对已毁 TcpClient 的 this 依赖。
- **其余思考题**：
  1. `rm::removeConnector` 空实现 + HACK `runAfter(1,…)` 延迟一秒的意图？
  2. `newConnection` 中 `connectEstablished()` 直接调而非 runInLoop——为何可以同步？
  3. `disconnect()`/`stop()`/析构三者语义边界？
  4. 用户长期持有 `connection()` 返回的 shared_ptr，对重连有何影响？
  5. `setXxxCallback` 值语义 + move，与 TcpServer 的 const 引用风格为何不一致？
- **代码内注释**：connection() 锁内拷贝、connector_ 职责划分、retry_/connect_ 语义、connection_+mutex_、析构改绑 closeCallback、unique 判定、FIXME unsafe、reset 后续命、retry_&&connect_。

## include/Timer.hpp + lib/Timer.cpp + include/TimerId.hpp
- **作用**：Timer 是单个定时器值对象（回调/到期时间/间隔/repeat + **sequence_ 身份号**）；TimerId 是取消令牌 `(Timer*, sequence)` 二元组。
- **为什么这么设计**：`sequence_` 由 static atomic 分配，使 TimerId 能唯一标识一次定时注册——**防 ABA**：旧 Timer 已 delete、堆地址被新 Timer 复用时，只比指针会 cancel 误删。`restart` 基于 now+interval 而非原 expiration+interval，防事件延迟导致「追帧」。
- **其余思考题**：
  1. Timer 几乎全 const、只让 `expiration_` 可变——好处？
  2. `s_numCreated_` 只增不减，溢出风险？
  3. TimerId 默认构造 `sequence_=0` 语义？会被误 cancel 吗？
  4. 为何不把 TimerId 做成 RAII 自动 cancel 句柄？
- **代码内注释**：sequence 防 ABA、restart now 基准、run() const、s_numCreated_ atomic、restart 延续 sequence、invalid 消费、TimerId 双字段、friend TimerQueue。

## include/TimerQueue.hpp + lib/TimerQueue.cpp
- **作用**：定时器队列——timerfd+Channel 接入 EventLoop，内部 `TimerList`（按到期时间）+ `ActiveTimerSet`（按身份）双容器。`addTimer`/`cancel` 跨线程转入 loop。
- **为什么这么设计**：timerfd 把「最早到期时刻」编程进内核，epoll 到点读事件即可（**统一事件源**）。getExpired 用哨兵 `(now, UINTPTR_MAX)` + `lower_bound` 一次性切走所有 `<=now` 的项。双容器兼顾「按时间取到期」与「按身份精确删」。`callingExpiredTimer_` + `cancelingTimers_` 处理「正在跑回调时 cancel 自己/邻居」的竞态。
- **其余思考题**：
  1. `howMuchTimeFromNow` 最小间隔抬到 100us，防什么？为 0 会怎样？
  2. `readTimerfd` 必须 read 清事件，否则水平触发会如何反复惊醒？
  3. `resetTimerfd` flags=0（相对时间）而非 TFD_TIMER_ABSTIME，时钟跳变时的影响？
  4. 若 callback 抛异常，`callingExpiredTimer_` 还会复位吗？
  5. 析构里先 disableAll/remove 再 close/delete，顺序能否颠倒？
- **代码内注释**：timerfd vs wakeup/eventfd、addTimer 先 new 再 runInLoop、cancelingTimers_、handleRead 两阶段、哨兵 lower_bound、reset 收敛 restart、insert 返回 earliestChanged。

---

# L4 HTTP 层

## include/http/HttpRequest.hpp
- **作用**：HTTP 请求最小数据模型——方法/版本/路径/查询串/头部 + Content-Length。**刻意不存 body**。
- **为什么这么设计**：不存 body 使单请求内存有上界。头查找用线性扫 `iequals`（头只有个位数且保留原始大小写）——若 map 精确 find，全小写 `content-length` 会查不到导致准入被绕过。
- **其余思考题**：
  1. Method 枚举缺 OPTIONS/PATCH/TRACE——扩展时为何建议加枚举而非改存字符串？
  2. `addHeader` 对同名头是覆盖——HTTP 多值头（Cookie/Set-Cookie）语义一致吗？
  3. 为何 Content-Length 另存字段而不是每次 `getHeaders`？
  4. `swap` 故意不交换 `query_`——连接复用时能观察到什么错误？
  5. path/query 无 URL decode 无规范化——路由匹配前应在哪层处理？
- **代码内注释**：assert(method_==kInvalid) 复用契约、setQuery 含 `?` 约定、addHeader 多值、getHeaders 大小写。

## include/http/HttpContext.hpp + lib/http/HttpContext.cpp
- **作用**：每连接一个的请求解析状态机——`kExpectRequestLine→kExpectHeaders→kExpectBody→kGotAll`。通过 `TcpConnection::context_`（std::any）存活，使半包状态跨多次 onMessage。
- **为什么这么设计**：状态机与 Buffer 解耦——每次调用尽量推进，数据不够就原样退出。状态放在连接上而不是全局，多连接各解析各的。**保留 kExpectBody 是为了和完整 HTTP 状态机对照阅读**（本库不解析 body）。
- **其余思考题**：
  1. 版本只认 HTTP/1.0/1.1——HTTP/2、HTTP/0.9 会走到哪条失败路径？
  2. 客户端只发 LF 时 `findCRLF` 找的是什么？解析会卡在哪个状态？
  3. `resolveContentLength` 拒 ERANGE/负数——`007`、全 9 超长串、空值各得到什么？
  4. 头部用第一个冒号切——值里再出现冒号安全吗？无冒号非空行（非法头）被当成什么？
  5. 若启用 `kExpectBody`，应在何处转入？Content-Length 与 chunked 如何互斥？
- **代码内注释**：kExpectBody 保留意义、parseRequest true/false vs gotAll()、reset 用 swap(dummy)、空格切请求行、setQuery 带 `?`、返回值二态 vs 三态、while 缺 kGotAll 分支、头部结束即 kGotAll。

## include/http/HttpResponse.hpp + lib/http/HttpResponse.cpp
- **作用**：响应可变构建器——状态码/原因短语/自定义头/body/连接开关；序列化统一收在 `appendToBuffer`。
- **为什么这么设计**：把「构建」与「字节格式」拆开，setter 极简，格式错误不散落在业务里。`closeConnection_` 进构造函数，强制调用方建响应时就想清楚长短连接。单向顺序 append、不回头改长度，所以 keep-alive 必须写 Content-Length；短连接用 TCP EOF 定界可省。
- **其余思考题**：
  1. `addHeader` 对同名 key 覆盖——业务与框架都写 `Connection` 时谁赢？可能出现双 Connection 吗？
  2. `statusMessage_` 要用户手写——为何不内置 code→reason 表？
  3. body 用 `std::string` 整块持有——流式大文件内存峰值？muduo 的 writev/sendfile 差在哪？
  4. 若要支持 HEAD（只发头不发 body），`appendToBuffer` 与 onRequest 谁该知道？
  5. 状态行 `"HTTP/1.1 %d "` 尾随空格 + statusMessage_——reason 含 CR/LF 会怎样？
  6. 补 Date 头时，「每秒缓存格式化结果」如何避免多线程撕裂读？RFC 要 IMF-fixdate 而非 ISO 本地串。
- **代码内注释**：explicit HttpResponse(bool close)、405 vs 413、setContentType 不自动推断、短连接不写 Content-Length、%zd vs size_t、永远 HTTP/1.1、无 Date 头。

## include/http/HttpServer.hpp + lib/http/HttpServer.cpp
- **作用**：HTTP 服务门面——**组合** TcpServer，对用户只暴露 `setHttpCallback`/`setThreadNum`/`start`/`getLoop`。内部把连接/消息回调接到 per-connection 的 HttpContext 解析流程。
- **为什么这么设计**：组合而非继承，把 `setMessageCallback` 等藏进 private 接线——防止用户覆盖协议回调拆掉 HTTP 解析。**「拒绝一切请求体」换 Buffer 永不膨胀**——一旦等 body，readv 抽干内核缓冲 + vector 扩容会 OOM。带体请求回 405/413 后强制短连接，残留字节随连接关闭丢弃。
- **其余思考题**：
  1. 解析失败路径手写裸字符串 `"HTTP/1.1 400 …"`，正常路径用 `appendToBuffer`——为何不复用？
  2. `defaultHttpCallback` 回 404 且 `closeConnection=true`——与 HTTP/1.1 默认长连接的预期差在哪？
  3. `conn->shutdown()` 是写半关闭——响应 send 进输出缓冲后立即 shutdown，数据未发完会怎样？
  4. 400 路径 shutdown 后 return 但 context 仍是坏状态——对端又发数据会怎样？
  5. 若在库内做 path 路由，应扩展 HttpCallback 还是 onRequest 内建？
  6. `setThreadNum` 后回调跑在 IO 线程——回调里做磁盘/慢 SQL 会阻塞谁？
- **代码内注释**：HttpCallback 出参、组合 vs 继承、onConnection setContext、any_cast 指针重载、gotAll 后 reset 不循环 parse、405/413 准入、keep-alive 精确匹配。

---

# L5 应用与测试

## app/http_server/main.cpp
- **作用**：可执行示例入口——组装 TcpServer + HttpContext/HttpRequest/HttpResponse，在连接上挂解析状态、在消息回调里解析并回纯文本 Hello。是「网络库用户程序」样板。
- **为什么这么设计**：**刻意不走库里的 `HttpServer::setHttpCallback`**，而是自己组合底层 TcpServer 回调——展示库的主线用法是「Reactor + 回调注入 + 连接上下文」。Router 被注释掉，说明路由是预留扩展点。
- **其余思考题**：
  1. `parseRequest` 失败时回的 400 与库内 `HttpServer::onMessage` 的 400 不完全一致（此处少 Content-Length）——应统一吗？
  2. 若要接 Router，回调签名应如何设计？
  3. `std::any_cast<HttpContext>` 取指针，若连接复用且 `reset()` 漏调会怎样？
  4. 为何 `shutdown()` 而非 `forceClose()`？
  5. 端口写死 8080、无信号处理——生产/压测时会暴露什么？
- **代码内注释**：any 挂 HttpContext、库与业务分界、keep-alive 判定、threadNum=0 与 listen 命名。

## app/http_server/Router.{hpp,cpp} + Handlers.{hpp,cpp}
- **作用**：路由表与业务 handler 的**预留空壳**（0 行）。意图是把「path→handler」从 main.cpp 拆出来。
- **为什么这么设计**：空 .cpp + CMake `GLOB_RECURSE` 是「预留实现文件」的常见脚手架——先占构建坑，避免以后加文件还要改 CMake。
- **其余思考题**：
  1. 路由表应支持精确/前缀/动态段？查找结构如何选？
  2. 未命中路由应返回 404 还是落到 default handler？
  3. 路由注册在 listen() 前主线程，运行期需要考虑多线程读路由表吗？
  4. handler 签名应对齐 `HttpCallback` 还是为 Router 再包一层？
  5. handler 是否需要访问 `TcpConnectionPtr`？那会怎样破坏 HTTP 层抽象？

## src/main.cpp
- **作用**：仅打印 Hello World 的独立可执行 `myMuduo` 入口，与网络库无调用关系。验证构建链路的脚手架。
- **为什么这么设计**：与 `app/http_server` 并行存在——`lib/`（库）、`src/`（骨架入口）、`app/`（完整示例）、`test/`（gtest）分层。不链接 MUDUO_LIB，保持「零依赖可编译」最小 target。
- **其余思考题**：
  1. `src/CMakeLists.txt` 用 `include_directories` 而非 `target_include_directories`——利弊？
  2. 若把 `http_server/main.cpp` 逻辑迁到 `src/main.cpp`，依赖与 CMake 要改哪几处？
  3. 是否应删掉这个占位 target，避免「两个 main」让新人困惑？

## test/test_http_parse.cpp
- **作用**：gtest 单测 `HttpContext::parseRequest`——目前仅两条 happy-path：`SimpleGet`（请求行+query+Host）和 `PostWithBody`（带 Content-Length 的 POST）。风格是「构造 Buffer→一次性 append 完整报文→parse→EXPECT」。
- **为什么这么设计**：聚焦验证解析器而非整个服务器——不启端口、不拉 EventLoop，符合「单元测试与集成示例分离」。
- **其余思考题**：
  1. 半包测试应如何构造：多次 append + 多次 parse，断言 `ok && !gotAll()`？
  2. `parseRequest==false`（坏请求→400）与 `!gotAll()`（半包→等待）如何用 EXPECT 区分？
  3. 同名多头（两个 Host）时 `std::map` 会怎样？
  4. `PostWithBody` 若按库策略「不解析 body」，更诚实的断言是否是 `contentLength()==5` 且无 `body()`？
  5. 为何测试 include 了 `app/http_server` 目录但本文件未用 Router/Handlers？
- **代码内注释**：断言字段完备性、body 断言被注释、缺半包/坏请求/多头用例。

---

# 附：跨文件综合题（读完全库后再想）

1. **画一张完整的连接生命周期状态机图**：标出 kDisconnected/kConnecting/kConnected/kDisconnecting 每个转移发生在哪个函数、哪个线程（baseLoop 还是 ioLoop）。
2. **两次线程转移**：TcpServer::newConnection → connectEstablished（baseLoop→ioLoop）与 handleClose → removeConnection → connectDestroyed（ioLoop→baseLoop→ioLoop）——为什么必须这样安排？在错误线程 close(fd)/改 Channel 会怎样？
3. **统一事件源**：poll 里同时挂了 listenfd、connfd、wakeupFd(eventfd)、timerfd——它们各自的职责边界？为何不用条件变量做跨线程唤醒？
4. **免锁本质**：哪些数据结构完全不加锁？靠什么保证安全？（答案线索：one loop per thread + 线程亲和断言 + 跨线程任务队列）
5. **生命周期陷阱清单**：WeakCallback、Channel::tie、TcpConnection::enable_shared_from_this、TcpClient 析构改绑 closeCallback、TimerId sequence——各防哪种悬垂/ABA？
6. **HTTP 层的明确取舍**：不解析 body、不支持 pipeline、不支持 keep-alive+body——这些取舍各自换来了什么？要打破哪条不变量才能支持？
7. **本库相对 muduo 原版的差异/疑似 bug**（阅读时验证）：
   - `EventLoop::quit()` 的 wakeup 条件是否写反？
   - `Thread::start()` 成功路径是否漏了 `started_=true`？
   - `ThreadData` 是否漏了用参数 `name` 初始化 `name_`？
   - `Timestamp::fromUnixTime`/`toFormattedString` 合成规则是否不一致？
   - `HttpRequest::swap` 故意不交换 `query_`？
   - `epoll_create(EPOLL_CLOEXEC)` 是否应用 `epoll_create1`？
