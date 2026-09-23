# 《Linux多线程服务端编程：使用muduo C++网络库》通读综合报告（草稿 v2）

> 配套逐章笔记：ch01~ch08（.work/notes/chNN.md）；OCR 全文在 .work/ocr/。
> 阅读范围：第 1-5 章（多线程系统编程）+ 第 6 章（库简介）+ 第 7 章精选（7.1-7.4 Buffer、7.8 定时器）+ 第 8 章（设计与实现，核心）。
> 印刷页码 = PDF 页 - 18。

## 一、全书脉络与 myMuduo 的对应

- 第 1 部分 ch1-5：多线程服务端编程地基（对象生命期 / 线程同步 / 服务器编程模型 / 系统编程精要 / 异步日志）→ myMuduo base 类源自此。
- 第 2 部分 ch6-8：muduo 简介 → 示例 → **从零增量实现网络库**（书中目录 reactor/s00~s13）→ myMuduo net 类忠实复刻。
- ch9-12 + 附录：分布式实践、编译链接、OO 反思、经验谈（本轮未深入，可后补）。

## 二、muduo 原理核心结论

### ch1 线程安全的对象生命期管理
- mutex 保护不了析构：成员 mutex 随对象一起销毁；对象生死只能靠引用计数管理。
- 构造期间不泄露 this（二段式构造）；shared_ptr 强引用控生命期、weak_ptr 探活；`lock()` 提升线程安全。
- enable_shared_from_this（CRTP）：this→shared_ptr，不能在构造函数中调用。
- 弱回调（weakCallback）："对象活着就调、死了忽略"；bind 会拷贝实参，须显式转 weak_ptr 才不会延长生命期。
- shared_ptr 陷阱：容器/bind 意外延长生命期；传参用 `const shared_ptr<T>&`；"析构动作在创建时被捕获"→虚析构非必需、可跨模块；析构发生在最后一个引用消失的线程（可用 BlockingQueue<shared_ptr<void>> 转移析构线程）。
- 线程安全 Observer：存 `weak_ptr` 列表，notify 时 lock 提升；最终被 std::function/bind 回调取代。

### ch2 线程同步精要
- 四项原则：最低限度共享 → 高级构件（队列/latch）→ 只用非递归 mutex+条件变量 → 不写 lock-free。
- 只用非递归 mutex：同线程重复加锁=死锁=设计缺陷探测器（递归 mutex 掩盖 bug）。
- 条件变量是等待原语：持锁 wait + while 循环防 spurious wakeup；signal=资源可用、broadcast=状态变化；wait 原子 unlock+睡眠、醒后自动 re-lock。
- CountDownLatch 两种用途（主等子初始化/子等主发令），归零 notifyAll。
- 不用读写锁（读锁开销≥mutex、提升两难、writer 饥饿）与信号量（无所有权、状态存两份）。
- Singleton 用 pthread_once 而非 DCL（乱序执行）。
- sleep 不是同步原语；生产等待只有 epoll/condvar/mutex 与定时器。
- COW 借 shared_ptr：读端临界区内拷贝、写端 unique() 判断 reset/swap，本质 copy-on-other-reading。

### ch3 多线程服务器的适用场合与常用编程模型
- 三种 IO 模型：阻塞+一线程一连接 / 非阻塞+busy loop / **非阻塞+事件驱动 Reactor**（主流）。
- Reactor 三要素：事件循环 + 非阻塞 fd + epoll 多路复用；回调必须非阻塞。
- 推荐模型：**one loop per thread + 计算线程池**；线程三分法（IO/计算/第三方库线程）。
- 线程池不适合 IO 密集服务（池线程空等、事件跨线程并发、编程模型复杂）。
- IPC 只用 TCP（伸缩性/故障感知/可重现/跨语言/连接可再生）。
- 必须单线程：可能 fork 的程序、要限制 CPU 占用。
- 多线程价值 = 平均响应速度 + 并发度，非绝对吞吐。

### ch4 C++ 多线程系统编程精要
- 11 个 pthread 函数够用；线程标识用 gettid(2)（pid_t）并 TLS 缓存，pthread_t 不可用。
- 创建守则：库不私自建线程、进入 main() 前不启动线程、初始化期建完线程并复用（线程不必销毁）。
- 正常退出只有自然死亡：不用 pthread_exit/cancel（无法释放锁）；exit(3) 非线程安全（析构全局对象时他线程持锁→自死锁），用 _exit(2)。
- __thread 高效（%gs 寻址）：缓存 tid、每线程日志时间串、每线程一个 EventLoop。
- fork 与多线程水火不容（只克隆调用线程+残留锁）；fork 后仅 async-signal-safe，安全路径=立即 exec。
- signal 第一原则不用；唯一例外忽略 SIGPIPE；非用不可转 fd（signalfd）。
- 新系统调用启示：eventfd/timerfd/signalfd + accept4/socket 直带 O_NONBLOCK|FD_CLOEXEC——事件、定时器、信号一律 fd 化纳入 event loop。

### ch5 高效的多线程日志
- 设计：只留多级别、只写本地文件、固定格式、rolling（大小+时间）、崩溃保全（定期 flush + 每条 cookie）。
- 性能量级：100B/条时每秒百万条才合格；muduo 实测 ~200 万条/s（i5-2500）。
- **异步日志 = 多线程必需**：磁盘写可能阻塞数秒，业务线程直写会拖垮服务。
- 前端/后端分离（多生产者-单消费者）：**四缓冲**（current/next + 待写列表，后端自备 newBuffer1/2），append 只一次 memcpy 或收编满缓冲+move+notify，临界区常数时间。
- 条件变量非常规用法：后端 wait_for(3s) 无 while（唤醒=超时或写满二选一）。
- 日志堆积丢弃多余缓冲自保；不设磁盘空间上限（开头几条最关键）。
- 自研 LogStream：iostream 性能不济、BlockingQueue<string> 每条跨线程 malloc 也慢（直接拷贝比传指针快 ~3x）。

### ch6 muduo 网络库简介
- 设计目标：只支持 Linux/TCP/非阻塞、只支持非阻塞 IO + one loop per thread 一种模式、接口不用虚函数、只做 library 不做 framework。
- object-based：用户注册 std::function 回调，不继承；Buffer 仿 Netty。
- **TCP 编程"三个半事件"**：连接建立 / 连接断开 / 消息到达（最重要）+ 半个"消息发送完毕"（=写入 OS 缓冲）。→ myMuduo Callback.hpp 五类回调一一对应。
- 非阻塞必配应用层缓冲：readv + 65536 栈上 extrabuf。
- one loop per thread + EventLoopThreadPool round-robin（setThreadNum(n)）；main Reactor accept、sub Reactor 处理 IO。
- 性能：吞吐优于 Boost.Asio/libevent2（libevent2 每次最多读 4096B vs muduo 16384）；延迟 ~43μs 优于 ZeroMQ。
- 12 种并发方案中正解 = Reactor+计算线程池 / 多 Reactor（方案 9 只需 setThreadNum 一行）。

### ch7 编程示例精选（Buffer 设计与定时器）
- 非阻塞必配应用层缓冲：读侧 TCP 是字节流（N 字节消息有 2^(N−1)−1 种到达次序）须一次读空 socket、攒够完整消息再回调；写侧非阻塞 write 可能写一半，剩余进 outputBuffer 并注册 EPOLLOUT，写完才解除关注防 busy-loop；新数据只追加队尾保序。
- Buffer 三段式：vector<char> + readIndex_/writeIndex_ 切出 prependable(0~8 kCheapPrepend)/readable/writable；用 int 下标防 vector 重分配后指针失效；makeSpace 扩容两分支（resize 或前移数据腾挪）；涨了不缩。
- readFd 巧思：readv 两个 iovec（writable 区 + 栈上 65536B extrabuf）→ 少则全进 Buffer、多则先落栈再 append；解"万连接各配 50kB=1GB 内存"之困，每 IO 线程栈开销固定。
- Level trigger 三理由：兼容 poll(2)、不漏事件、读一次不必等到 EAGAIN；全套 IO 缓冲化，用户只见 input buffer 与 send()。
- shutdown 两步关闭：shutdown()→kDisconnecting→runInLoop(shutdownInLoop)→非写状态才 shutdownWrite(SHUT_WR)，保读方向数据；真正 close 在 TcpConnection 析构（Socket RAII）。
- 分包四法：固定长度/特殊分隔符/头部长度字段（最常见）/消息格式状态机；LengthHeaderCodec 用 while 攒完整帧（codec 分离"数据到达"与"消息处理"）。
- 定时器（7.8）：计时 gettimeofday(2)（VDSO 1μs）；定时只用 timerfd（超时变 fd 事件入 event loop，避开信号）；EventLoop runAt/runAfter/runEvery/cancel + TimerQueue 平衡树 O(logN) + 跨线程经 runInLoop 转移。

### ch8 muduo 网络库设计与实现（全书核心，逐节理解）
- 演进路线 s00→s13：空 EventLoop → Reactor 三件套（Channel=Poller+EventLoop）→ TimerQueue（timerfd + set<pair<Timestamp,Timer*>> + lower_bound 哨兵切过期）→ runInLoop/queueInLoop（eventfd 唤醒，`callingPendingFunctors_` 防重入；doPendingFunctors 先 swap 再执行）→ TimerQueue 线程安全化（addTimer 拆 addTimerInLoop 经 runInLoop 转移）→ Acceptor（每轮只 accept 一个）→ TcpServer/TcpConnection（状态机 kDisconnected/kConnecting/kConnected/kDisconnecting；handleClose 最后一行调 closeCallback_，TcpServer 借 queueInLoop+shared_ptr 延长连接生命期）→ Buffer::readFd（readv+64KiB extrabuf）→ sendInLoop（只在输出队列空时先直接写一次，写不完 append+enableWriting；LT 下"只在有滞留时才关注 writable"）→ SIGPIPE 忽略/WriteComplete 两触发点/HighWaterMark 上升沿背压 → 多线程 TcpServer（EventLoopThreadPool round-robin + ioLoop->runInLoop(connectEstablished)；断开两次线程转移）→ Connector（一次性/退避重试/SO_ERROR 复核/自连接；TimerId=(Timer*,序号) 支持 cancel）→ TcpClient → epoll 版替换 Poller（events_ ×2 自适应、data.ptr 存 channel*，测试零改动）。
- 核心设计哲学：**把一切 IO 事件（含 timerfd/eventfd）统一成 Channel 回调；用 runInLoop()「把任务搬运到 IO 线程」取代加锁；用 shared_ptr/weak 引用 + 回调切线程解决"回调归属线程"与"对象析构时机"**。


## 三、myMuduo 与书对照结论

### 一致 / 近原样（net 层）
EventLoop（thread_local 每线程一个 loop、assertInLoopThread、eventfd wakeupFd_+wakeupChannel_、runInLoop/queueInLoop/doPendingFunctors、callingPendingFunctors_ 防重入、pollReturnTime_/iteration_）；Channel（events/revents bit pattern、index、tie 弱绑定、handleEventWithGuard）；Poller/EPollPoller/DefaultPoller；TimerQueue（timerfd）；TcpServer（acceptor + EventLoopThreadPool round-robin newConnection、ConnectionMap）；TcpConnection（状态机 kDisconnected/Connecting/Connected/Disconnecting、shared_from_this、send 线程安全经 runInLoop 转 sendInLoop、input/output Buffer、读写通道注册、HighWaterMark/WriteComplete）；Acceptor/Connector/TcpClient；Buffer（kCheapPrepend=8 三段式、readFd+readv+65536 extrabuf、makeSpace 搬移）；Socket/SocketOps（accept4/socket 直带 NONBLOCK|CLOEXEC）；InetAddress；SIGPIPE 忽略。

### 一致 / 近原样（base 层）
Logging 前端/LogStream（自研 convert itoa、秒级时间缓存、SourceFile 编译期 basename）；Timestamp；Thread（pthread_create、gettid syscall+thread_local 缓存、pthread_atfork 清缓存、std::latch 握手）；CountDownLatch（谓词 wait+notify_all）；WeakCallback；Classes.hpp noncopyable。

### 简化 / 替代
- boost→C++20 std；无 muduo/base 与 muduo/net 命名空间目录两分（include/ 平铺）。
- MutexLock/MutexLockGuard/Condition/Singleton 自封装缺失（直接用 std::mutex/condition_variable）；__thread→thread_local（CurrentThread）。

### 缺失（有实质影响）
- **异步日志后端缺失**：无 AsyncLogging/LogFile；Logger 同步 fwrite 到 stdout，无滚动/定期 flush（ch05 详述）。
- **计算线程池与 BlockingQueue 缺失**：方案 8（Reactor+计算池）无法直接落地。
- 无 examples 目录（仅 app/http_server）；PollPoller 等次要组件缺失。

### 读书对照发现并已逐条核实的真实缺陷（对比陈硕原书/上游 muduo 代码）

> 全部经人工抽查源码确认，非子代理单方面结论。修复建议为上游实现对照，未改动代码（等待用户指令）。

1. **【高】lib/EventLoopThreadPool.cpp getNextLoop()（L39-51）**：`EventLoop* loop;` 未初始化即返回；numThreads_==0（未 setThreadNum 的单线程模式，TcpServer 默认路径）且 loops_ 为空时返回**未初始化指针（UB）**。上游为 `EventLoop* loop = baseLoop_;`（同文件 getLoopForHash L55 即如此初始化）。单线程模式 `TcpServer::newConnection`（L49）调它即可能崩溃。（ch03/ch06/ch08 三次独立确认）
2. **【高】lib/Connector.cpp Connector::start()（L30-31）**：`connect_ = false;` 应为 `true`。上游 start() 置 connect_=true。置 false 使 `if(connect_)`（L37）永不成立 → **TcpClient 永不发起连接**。
3. **【高】lib/EventLoop.cpp EventLoop::quit()（L106-111）**：`if (isInLoopThread()) wakeup();` 条件写反。上游为 `if (!isInLoopThread()) wakeup();`——他线程调 quit 时因不 wakeup，阻塞在 epoll_wait 的 IO 线程最多拖到超时（可达数秒~10s）才退出。
4. **【中】lib/TcpConnection.cpp send(const std::string_view&) 跨线程分支**：非 IO 线程 send 时 `std::bind(fp, this, message.data())` 只绑了**数据指针**未拷贝；sendInLoop 稍后经 runInLoop 才执行，调用方 buffer 可能已失效 → **悬垂读**。上游跨线程 send 用 `message.as_string()` 拷贝后再投递。代码里已留 `// FIXME`。
5. **【中】lib/SocketOps.cpp bindOrDie()（L79）**：`::bind(sockfd, addr, sizeof(*addr))`，addr 是 `const sockaddr*`，sizeof=16（sockaddr 长度）；真实对象为 sockaddr_in6（28B）→ IPv6 地址被**截断**。上游固定传 `sizeof(struct sockaddr_in6)`。（connect 处同理需核对）
6. **【中】lib/SocketOps.cpp accept()（L92-98）错误处理**：sockets::accept 内错误统一 LOG_SYSFATAL(abort)；上游为 LOG_SYSERR，使 EMFILE 场景的 idleFd 兜底逻辑成为死代码。
7. **【低】若干**：EpollPoller poll() 以当前 errno 判 EINTR 不可靠；Acceptor `connfd>0` 应 `>=0`；Buffer extrabuf 65535/65536 与 `<`/`<=` 边界（行为等价）；`setHightWaterMarkCallback` 拼写错、缺 `setHighWaterMark(size_t)`；EventLoop 析构缺 `assert(!looping_)` 等（详见 ch08.md §5 逐条清单）。

> 注：另有「简化」项 DefaultPoller 恒定返回 EPollPoller（无 poll(2) 后备）；「扩展」项 Channel::tie、forceClose、getTcpInfo 等属现代 muduo 特性（超出本书教学版），属加分项。


## 四、阅读覆盖范围（诚实声明）

- **已精读**：第 1-6 章全文（ch1 p3-29、ch2 p31-57、ch3 p59-81、ch4 p83-106、ch5 p107-121、ch6 p125-175）+ 第 7 章精选（p177-215 与 p240-248）+ **第 8 章全文（p277-335）**，共 274 页 OCR 精读并逐章对照 myMuduo 源码。
- **未覆盖**：第 7 章 p216-239（7.4 收尾、7.5-7.7 Protobuf codec/限制并发连接等示例）、第 9-12 章（分布式实践/编译链接/OO 反思/经验谈）与附录——与 myMuduo 核心实现相关性较低，需要时可随时补读。
- OCR 均为扫描页识别，噪声集中在代码符号区；正文中文结论已与 myMuduo 源码/上游 muduo 语义互相印证。
