# myMuduo 阅读思考题 · 参考答案

> **先自己答完 `STUDY_QUESTIONS.md` 和源码里的 `// [读码思考]` 再看本文件。**
> 答案是「要点」不是标准答案——能自圆其说即可。

---

## L0 基础组件

### Classes.hpp
- implicit_cast：允许的安全隐式转换；static_cast：强制转换意图；dynamic_cast：运行时 RTTI。包一层是为了在模板/重载推导中把「意图」写进类型。`To` 是引用时返回值会切片或悬空。
- noncopyable protected 析构：防通过 `noncopyable*` 删除派生对象（UB）。与「禁止拷贝」是两件事：一个是所有权唯一，一个是多态删除安全。
- 两个拷贝构造分别拦 const/非 const 绑定；delete 拷贝构造会抑制隐式移动生成 → 实际既不可拷贝也不可移动。
- 要支持所有权转移：派生类单独实现移动，或拆 `MovableHandle` 语义，不放宽基类。

### Exception
- 继承 std::exception 便于外围统一兜底；`catch (const Exception&)` 必须写在 `catch (const std::exception&)` 之前，否则栈信息被截断。
- rethrow 时栈不更新可接受——栈定位「抛出时刻」，rethrow 传播同一对象。
- string_view 会悬空；固定数组会截断长栈；拥有型字符串以拷贝成本换安全。

### CurrentThread
- 缓存 tid：日志热路径几乎每条都要打线程号，syscall 开销大；TLS 无锁。
- 主线程 tid==pid；fork 后子进程调用线程 tid 也是新 pid → `after_fork` 必须清缓存。
- 两个线程同时首次调用安全：TLS 写是线程私有，无跨线程竞争。
- 静态库部署无符号时只剩地址+偏移，demangle 也难救，需 `-rdynamic` 或 `dladdr`。
- fork 子进程若不重取 tid 会打出父进程线程号，误导日志归属。

### Timestamp
- explicit 防止 int64 被静默当时间用，避免与运算符/容器混用时的难查错误。
- invalid()==0 哨兵：当业务真想表达 Unix epoch 时会失真——这是简单性换来的边界。
- `gettimeofday` 是墙钟可被 NTP 调整；单调时钟属 TimerQueue/EventLoop 域（timerfd 相对时间）。
- 比较只提供 `<`/`==` 对 map/set 够用（严格弱序）；其余可自由函数补齐。
- `fromUnixTime` 直接相加、`toFormattedString` 用 `/` 且 `%04d`——**疑为 bug**，应用 `t*kMicroSecondsPerSecond+usec` 与 `%06d`。
- timeDifference 返回 double：日期范围内有效数字够，但整数微秒差更精确。

### Date
- 儒略日锚点是整数纯函数，静态初始化无顺序依赖问题。
- 单 int 走儒略日构造（explicit），三 int 走年月日——参数个数消除歧义。
- yearMonthDay() 每次逆变换是重复计算；高频日志只调一次 toIsoString，微优化不值。
- 会掩盖 1582 改历错误——模型假设连续格里高利历，只保证 1900+ 业务范围。
- Date 无时区、DateTime/Timestamp 才涉及时区——避免时区污染纯日历运算。

### TimeZone
- China() 固定 +8 对 1986–1991 有 DST 的历史会算错；精确需 loadZoneFile(Asia/Shanghai)。
- offset 查询失败按 UTC 解释，偏差最大 ±14h——故日志默认打 UTC 更安全。
- v2 读 64 位 transition 规避 2038；忽略 v3 POSIX TZ 会导致表外未来规则缺失（代码有 FIXME）。
- TimeZone 塞进 Timestamp 会破坏单字段不变式，值比较将依赖可变 offset。

### LogStream
- Small 用于前端 Logger 临时缓冲；Large 后端聚合。无 AsyncLogging 时 Small 即输出缓冲，易截断超长消息。
- formatSI/IEC 阈值分支：分支可预测、无内存分配，值得。
- 裸指针地址可泄露布局，应仅用于调试级别。
- `LOG_INFO << a << b` 产生单个 Logger 临时对象，成员 LogStream 原地 append；禁止拷贝避免 memcpy 并杜绝「存起来异步写」的错误用法。

### Logging
- GNU 版 strerror_r 返回 char*；XSI 版返回 int——假定错了会编译失败或误用。
- `setLogLevel` 运行中改是数据竞争（技术上）；muduo 约定启动配置后只读。
- INFO 是默认热路径，省函数名减体积；低级别多用于深入排障。
- `OutputFunc(const char*,int)` 不够表达「缓冲可移动所有权」，异步需扩展接口。

### CountDownLatch
- 锁内 notify 最安全；锁外 notify 吞吐更好但须防丢事件。muduo 风格偏保守。
- getCount 契约是「观测快照」，不参与 happens-before。
- 事件频率低、临界区短 → 阻塞等待性价比高。
- 0 合法（免等）；负数应断言拒绝。
- 教学覆盖条件变量全套陷阱；工程应优先 `std::latch`（Thread 现状）。

### Thread
- pthread vs std::thread：需要 SYS_gettid/detach/atfork/prctl——std::thread 拿不到 tid。
- `setDefaultName` 的 numCreated 是「Thread 对象创建计数」，用于默认名 ThreadN。
- `catch (...)` 最后 `throw;` 在线程边界会 `std::terminate`——与 abort 策略未收敛，更像缺陷。
- 二次 join 未定义/错误；应 joined_ 门闩，析构只 detach 未 join 者。
- latch 握手保证 start() 返回时 tid 已就绪；`assert(tid_>0)` 验证握手结果。
- `pthread_t` 是线程库句柄、`pid_t` 是内核线程号——绑核/日志/`/proc` 用后者，join/detach 用前者，不可互换。
- **ThreadData 未用参数 name 初始化 name_** → 线程名退化为默认 `"muduo Thread"`——**疑似 bug**。
- **start() 成功路径从未设置 started_=true** → started() 恒假，析构 detach 判断失效——**疑似 bug**。

### WeakCallback
- weak_ptr 防对象因回调链被「钉住」无法析构；牺牲「回调可能空转」。
- lock() 成功后传裸指针：约定「本次调用内存活」；若 function_ 再异步派发到别的线程，这层防不住。
- 栈/unique 对象不能用 makeWeakCallback——只能绑 shared_ptr 管理的堆对象。
- 传 shared_ptr 更稳但延长寿命 + 原子操作；传裸指针零开销但依赖约定。
- expired 属预期内，TRACE/DEBUG 即可；静默会让「定时器没跑」难排查。

### Callback
- 写缓冲无界会 OOM 故需高水位；读有应用层解析，不需对等背压。
- `using std::placeholders::_1` 泄漏到全局：可能与用户 _1 冲突或非预期 ADL。
- 拼写错误一旦被使用就成 API，重命名破坏源码兼容。
- Timestamp 按值传：trivially small，进寄存器；写成 const& 微偏「可能大对象」的意图。

### Endian
- 非 glibc/非 Linux 断在 `<endian.h>`/`htobe64`；muduo 以 Linux 为中心。
- 浮点需先 bit-cast 到同宽整数再转序，或规定文本格式。
- Endian 转标量位模式；sockaddr_cast 转指针/结构体别名——层次不同。

---

## L1 EventLoop 核心

### Channel
- tie weak_ptr：handleEvent 期间 pin 住拥有者（通常是 TcpConnection）；lock 失败跳过回调防 UAF。
- update() 把新兴趣集同步到内核；绕道 EventLoop 是为了 assertInLoopThread 保证 poller 只在 loop 线程被改。
- fd 由 Socket/Acceptor RAII 拥有；Channel 若 close 会 double-close。
- events_ 是长期兴趣集，revents_ 是单次 poll 结果；合并则每次要重设兴趣集，MOD 暴涨。
- index_ 三态记 Channel 与内核 epoll 红黑树的关系；去掉无法区分「已 DEL 但仍缓存」与「从未 ADD」。
- 析构断言：防事件处理中途销毁、防未注册就销毁、防 poller 仍持有本 Channel。
- remove 要求 disableAll：若仍有兴趣事件，内核可能返回就绪并填入 activeChannel → UAF。
- POLLHUP 且无 POLLIN 才 closeCallback：HUP+IN 时优先 read 让上层读完残留数据再关。
- 一个 Channel 不能挂两个 EventLoop：ownerLoop 一致性由 assert 保证。

### Poller / DefaultPoller
- 抽象基类：换 poll/select 或单测 mock 只改 newDefaultPoller 一行。
- 工厂拆 .cpp：避免 Poller.hpp 泄漏 EPollPoller.hpp，依赖单向。
- assertInLoopThread 委托 ownerLoop_：Poller 是 loop 的附属组件，one loop per thread 的连带约束。
- hasChannel 比对指针：防 fd 被复用后旧 Channel 指针仍在表中（ABA）。
- 漏 virtual 析构 → 通过 Poller* 删 EPollPoller 只调基类析构，epollfd_ 泄漏。
- 返回裸指针靠约定：调用方（EventLoop）unique_ptr 接管；返回 unique_ptr 更安全。
- 没有 PollPoller 时保留工厂是合理的中等设计（为可扩展性）。

### EPollPoller
- 三态：kNew 不在 map 也不在内核；kAdded 在 map 且在内核；kDeleted 在 map 但已 DEL（保留以便快速 ADD 回来）。
- data.ptr 避免 fd 查 map，O(1) 回填；要求 Channel 活到事件处理完（由先 remove 再销毁保证）。
- kDeleted 仍需在 channels_ 保留映射以支持快速重开；合并会丢失「曾经注册过」信息。
- isNoneEvent→DEL 而非 MOD 0：MOD 0 在部分内核仍占红黑树节点且可能被唤醒。
- removeChannel 仅 kAdded 才 DEL：kDeleted 再 DEL 会 ENOENT。
- DEL 失败常见于 fd 已被关闭（竞态）可接受；ADD/MOD 失败是逻辑错误必须 fail-fast。
- 依赖 Linux poll/epoll 位同值是可移植性妥协（static_assert 防呆）。
- EINTR 由外层 EventLoop::loop 继续下一轮即可。
- `epoll_create(EPOLL_CLOEXEC)` 可疑：epoll_create 第二参是 size，CLOEXEC 应用 `epoll_create1`——**疑为 bug**。

### EventLoop
- fail-fast 符合 one loop per thread：静默加锁会让「回调线程」语义消失，且与 poller 线程亲和冲突。
- 两阶段（handleEvent → doPendingFunctors）：IO 回调不被用户任务重入打断，pending 任务在 IO 之后跑。
- **quit 条件写反（疑为 bug）**：原版 muduo 是 `if (!isInLoopThread()) wakeup();`。写成 `isInLoopThread()` 时跨线程 quit 不会唤醒，最坏睡满 kPollTimeMs（10s）才退出。
- handleEvent 中途同步跑 cb 可能析构当前 Channel/Connection（迭代器失效）；需延迟到本轮 IO 处理完必须用 queueInLoop。
- queueInLoop 条件 `!isInLoopThread() || callingPendingFunctors_`：防「doPendingFunctors 期间新入队却不再唤醒」的丢失唤醒。
- doPendingFunctors 先 swap 再锁外跑：缩短临界区，任务里再 queueInLoop 不与本锁重入，避免自死锁。
- IgnoreSigPipe：对端 RST 时写会触发 SIGPIPE 杀进程，网络库统一忽略。
- poll 超时是兜底；定时器通过 timerfd 额外唤醒，不会睡满 10s（有定时器时）。
- eventfd 默认 64 位计数不易满，写失败多因 fd 关闭。
- runInLoop 值传递 + move：兼容 lambda 与可复制对象，接口更宽容。

### EventLoopThread
- 去掉 startLoop 的 wait 会返回尚未构造完成的栈上对象地址 → UAF/读脏值。
- 栈上 loop 生命周期 = 线程函数存活期；join 防线程仍在跑时栈帧/成员已析构。
- 锁内 notify：wait 者在锁释放后立刻看到 loop_ 非空；锁内求简正确。
- loop_=nullptr 后旧指针悬垂；使用者必须在 quit+join 后停止使用。
- ThreadInitCallback 里再调 startLoop 会因同一 mutex 递归加锁而死锁（std::mutex 不可递归）。
- 原子指针能保证可见性，但「读到非空→安全使用」与「写入→notify」的配对仍要锁/cond。

### EventLoopThreadPool
- numThreads_=0 是合法的「全用 baseLoop_」单线程模式，接口统一不分叉。
- started_ 一次启动保证 loops_ 只被写一次；动态扩容需锁，getNextLoop 在 accept 热路径上代价高。
- 轮转在连接建立速率均匀时均衡；长短连接混合会让某 loop 堆积；哈希绑定牺牲均衡换会话粘性。
- threads_ 拥有线程对象（含栈上 EventLoop），loops_ 是借用视图。
- 串行启动保证 start() 返回时全部就绪，无额外同步。
- 不放 baseLoop_ 进 loops_ 是主从分工：accept 与连接 IO 分离。
- VLA `char buf[name_.size()+32]` 非标准 C++，线程名过长可能栈溢出——**疑为缺陷**。
- 原子 next_ 可去掉「改 next_ 必须在 loop 线程」的约束，但 assert 还覆盖 started_/loops_ 一致性。

---

## L2 网络与 Buffer

### Buffer
- kCheapPrepend=8：为协议头（如 8 字节长度前缀）预留 prepend 空间；muduo 取 8 是经验值。
- 不用 vector 头删：O(n) 搬移；三段式读写指针单调前进。
- readv+extrabuf：大多数情况下内核缓冲一次读完且不碰 vector 扩容；extrabuf 64KB 栈上，装不下才 append 进 vector。
- writable==0 时 vec[0] 长度 0 仍参与 readv：合法，读到 extrabuf。
- 静默 retrieveAll 而非 assert：调用方 len>readable 是可容忍的边界情况（读完为止）。
- resize 而非 reserve：resize 会值初始化新 char（清零），保证 peek 返回的区域可写 C 串。
- FIXME「move readable data」但实际只 resize 不搬数据——搬移分支才有 std::copy。
- std::copy 前向拷贝：源与目标可能重叠时应用 copy_backward；此处 readIndex_ 前移后源在目标之后，前向安全。

### SocketOps
- accept4/SOCK_NONBLOCK|SOCK_CLOEXEC 原子设置避免 fd 泄漏竞态（fcntl 分两步有窗口）。
- bind 长度 `sizeof(*addr)` 按 sockaddr（16 字节）——**IPv6 时可疑**，应传 sizeof(sockaddr_in6)。
- backlog SOMAXCONN：过小拒绝连接、过大占内核内存；SOMAXCONN 是合理默认。
- close EINTR 时 Linux 上 fd **已关闭**（close 不可重试）；LOG_SYSFATAL 可能过激。
- getSocketError 读 SO_ERROR 后内核清掉错误——第二次读返回 0，故只能读一次。
- inet_pton 失败只打日志：地址解析失败是可恢复错误（调用方可换地址）；bindOrDie 是启动阶段不可恢复。
- toIp 的 else 分支默认 IPv6：AF_UNIX 等会静默输出垃圾，调用方无法察觉。
- toIpPort 的 `[]`：IPv6 地址含冒号，不加括号解析回 host:port 会歧义。
- self-connect：源端口与目的端口碰撞（connect 到自己）；`sockets::isSelfConnect` 检测 localaddr==peeraddr。

### InetAddress
- resolve 只支持 AF_INET 是主动放弃 IPv6 域名解析——与构造函数「支持 IPv6」确实矛盾（历史遗留）。
- resolve 只填 sin_addr：语义是「只补 IP」，调用方负责先构造好 *out（family/port）。
- thread_local 64KB：gethostbyname_r 可重入性靠外部缓冲；线程数很多时代价高，可改 getaddrinfo。
- port() vs portNetEndian()：同名近义接口易选错；可用 strong type（HostPort/NetPort）防住。
- INADDR_ANY/LOOPBACK 宏本身是主机序常量（值为 0/0x7f000001），hostToNetwork32 是正确转换而非双重转换。
- 字符串猜 v4/v6：靠 `:` 启发式，带端口的 IPv6 或特殊输入会误判；与显式 ipv6 参数并存时 `if(ipv6||strchr(...))` 显式优先。

### Socket
- setsockopt 返回值忽略：失败时选项未生效，靠 getsockopt 验证或接受默认。
- accept 用 sockaddr_in6 接 IPv4：内核写的是 v4-mapped 或 sockaddr_in 前缀，取决于 socket family。
- getTcpInfo 硬编码 snprintf：扩展性差，但 TCP_INFO 字段稳定、教学足够。
- TCP_NODELAY：交互式开、批量关；默认应由用户按场景设置。
- 析构无条件 close：若已 shutdownWrite 仍可读写（半关闭），close 才真正释放 fd。

### Acceptor
- 裸指针绑定：Acceptor 是 TcpServer 成员（栈/成员对象），生命周期由 TcpServer 保证，不需 shared_ptr。
- 析构顺序：先摘 Channel 再 close idleFd_——反过来 Channel 可能在 fd 已关后仍触发回调。
- listen 再 enableReading：确保 Channel 注册时 listenfd 已就绪，避免「事件来了但还没 listen」。
- 无连接数上限：accept 风暴会打爆上层 TcpServer——生产需连接数限制/负载均衡。
- connfd==0：fd 0 在 stdin 关闭后可用；只判 >0 会丢弃合法 fd 0——**边界缺陷**（实践中罕见）。
- EMFILE 有 idleFd_ 技巧；ENFILE 是系统级 fd 耗尽，单进程无法自救。
- idleFd_ 预先占坑：等 EMFILE 再想办法已经太晚（accept 会持续失败）。

### Connector
- runAfter 不保存 TimerId：无法 cancel 重试——若 Connector 在重试窗口析构，回调会 UAF（需 WeakCallback 或保存 TimerId）。
- assert(!channel_)：connecting 中不能直接析构——需先 stop() 等 channel_ 摘除。
- start() 置 connect_=false 再 queueInLoop：与 startInLoop 的 kDisconnected 分支配合，防重复启动。
- 裸 this 绑定：Connector 是 TcpClient 成员，生命周期由 TcpClient 保证。
- 重复 start 时 assert 崩溃：注释写「连接建立了就停止」但代码是 assert——设计意图是「已连接就不该再 start」，用 assert 而非静默返回。
- 自连接：源端口与目的端口碰撞（connect 到自己的 IP:port），需 isSelfConnect 检测。

---

## L3 TCP 与定时器

### TcpConnection
- enable_shared_from_this：回调里安全传 shared_from_this()，引用计数保活；裸 this 时 ioLoop pending functor 可能 UAF。
- kDisconnecting：区分「已请求关闭但缓冲未刷完」与「已完全断开」——两态模型下 shutdown 与 handleClose 竞态无法表达半关闭。
- outputBuffer_：非阻塞写不完的数据排队，handleWrite 在可写事件续传。
- close(fd) 推迟到析构且尽量在 baseLoop：方便 fd 泄漏检测定位。
- send 跨线程 string_view FIXME：**真实 UAF 隐患**——view 只拷指针，调用方缓冲释放后悬垂；应 bind `std::string` 深拷贝。
- sendInLoop 直写条件（outputBuffer 空且未关注写事件）：保证顺序——若 outputBuffer 非空还直写会乱序。
- 高水位边沿触发（oldLen < mark && oldLen+remaining >= mark）：避免每次 append 都淹没业务。
- shutdown 只 shutdownWrite（半关闭）：让对端读完剩余数据；forceClose 则直接走 handleClose。
- shutdownInLoop 要求 !isWriting()：还有数据在 outputBuffer 时不能关写端。
- forceCloseWithDelay 用 makeWeakCallback：防定时器触发时对象已析构；注释强调 not forceCloseInLoop 因为要延迟。
- connectEstablished/Destroyed 两次线程转移：baseLoop 建对象 → ioLoop enableReading → … → ioLoop handleClose → baseLoop 摘 map → ioLoop connectDestroyed。
- handleClose 不 close(fd)：生命周期约束是「close 在析构」，且可能在其他线程仍引用该 fd 时 close 会 fd 复用错乱。
- closeCallback_ 必须最后一行：它会触发 removeConnection 并可能让引用计数归零，之后再碰成员即 UAF。
- tie(shared_from_this())：保证 Channel 执行回调时 TcpConnection 活着（Channel 生命周期更短）。
- connected()/disConnected() 无锁：隐含「只在 ioLoop 线程读写 state_」的约定。

### TcpServer
- name 做 key：fd 会复用，name 由 ipPort+nextConnId 唯一构造，避免 ABA。
- connections_ 只在 baseLoop 访问故免锁。
- threadPool_ shared_ptr：允许用户在 server 析构后仍观察线程池状态。
- nextConnId_ 普通 int：在 baseLoop 线程自增（newConnection），单线程安全。
- assert(n==1)：防御性设计——name 碰撞或重复 remove 是逻辑 bug，fail-fast 暴露。
- Acceptor::listen 要 runInLoop：保证在 baseLoop 线程改 Channel（线程亲和）。
- connectEstablished 投给 ioLoop：Channel 必须在其归属 EventLoop 上 enableReading。
- removeConnectionInLoop 用 queueInLoop 不用 runInLoop：延后 connectDestroyed 避开 closeCallback_ 调用栈，让 shared_ptr 在安全点归零。
- 析构先 reset：把 map 引用先交出，避免双重持有。

### TcpClient
- mutex 保护 connection_：ioLoop 写、任意线程读——与 TcpServer 单线程连接表对比。
- retry_&&connect_：前者是「策略允许重试」，后者是「用户还想要连接」；stop/disconnect 清 connect_ 即可阻止重连。
- 析构改绑 closeCallback：消除对已毁 TcpClient 的 this 依赖——不改绑则连接关闭回调野指针。
- unique 判定 forceClose：尊重用户仍持有 shared_ptr 的连接使用权。
- reset 后用形参 shared_ptr 续命：最后一份引用在投递的 bind 里，对象活得比函数调用栈长。
- rm::removeConnector 空实现 + runAfter(1) HACK：延迟一秒销毁 Connector 是因为「连接建立后立刻删 Connector 可能 UAF」——根因是 Connector 生命周期与回调栈纠缠。
- newConnection 中 connectEstablished 直接调：此时已在 ioLoop 线程（Connector 回调），可同步。
- disconnect()/stop()/析构：disconnect 半关闭、stop 停 Connector、析构改绑+条件 forceClose。

### Timer / TimerId
- sequence 防 ABA：旧 Timer 已 delete、堆地址被新 Timer 复用时，只比指针会 cancel 误删。
- restart 以 now+interval 为基准：防事件延迟导致定时器「追帧」（expiration+interval 会累积漂移）。
- Timer 几乎全 const：身份靠 sequence 固定，生命周期由 TimerQueue 完全负责。
- TimerId sequence_=0：默认构造是「无效/空」语义，不会被误 cancel（需 (ptr,seq) 双匹配）。
- 不做成 RAII 自动 cancel：TimerId 是查询键非拥有者；RAII 会引入「谁拥有 cancel 责任」的混乱。

### TimerQueue
- timerfd vs wakeup/eventfd：前者定时到期（把超时委托内核），后者只跨线程唤醒；两者都挂同一 EventLoop 统一事件源。
- 双容器：TimerList 按 (expiration,Timer*) 便于取最近到期；ActiveTimerSet 按 (Timer*,seq) 便于 O(log n) 精确 cancel。
- cancelingTimers_：防「回调期间自我 cancel」导致 reset 阶段重复插入或 UAF。
- getExpired 哨兵 (now, UINTPTR_MAX) + lower_bound：一次性切走所有 <=now 的项（同刻多 Timer 全进 expired）。
- handleRead 两阶段（getExpired 统一 run，再 reset）：隔离回调里 add/cancel 的干扰。
- reset 收敛 restart：把「是否重复」的处理收在一处。
- insert 返回 earliestChanged：只在新头目更早时才 resetTimerfd，避免无谓系统调用。
- howMuchTimeFromNow 最小 100us：防 timerfd 立即触发导致 busy-loop。
- readTimerfd 必须 read 清事件：否则水平触发会反复惊醒。
- resetTimerfd flags=0（相对时间）：时钟跳变会影响到期判断；TFD_TIMER_ABSTIME 更精确但需绝对时间。
- callback 抛异常：callingExpiredTimer_ 可能不复位，会卡死后续 reset——**缺陷**（应用 RAII guard）。
- 析构先 disableAll/remove 再 close/delete：顺序不能颠倒——先 close 则 Channel 可能触发回调访问已删 Timer。

---

## L4 HTTP 层

### HttpRequest
- assert(method_==kInvalid) 要求「一对象一请求」，靠 reset/swap 兑现。
- setQuery 从 `?` 起截会带上 `?`——与「query 不含 ?」惯例不一致，**疑为缺陷**。
- addHeader 同名覆盖：HTTP 多值头（Cookie/Set-Cookie）语义要求 append 而非覆盖。
- getHeaders 头名大小写不敏感，但 HttpServer 对 Connection 头值是精确匹配——**规则不统一**（`Close`/`keep-alive` 会被误判）。
- swap 故意不交换 query_：连接复用时会串查询串——**有意为之的观察点/缺陷**。
- Method 枚举便于 switch 与非法值兜底；扩展应加枚举而非改存字符串。
- URL decode 通常留给业务层。

### HttpContext
- kExpectBody 保留：让「不解析 body」这个设计决策在类型上可见（对照完整状态机）。
- parseRequest true/false vs gotAll()：true 表示「无致命错误」，是否就绪看 gotAll()；半包靠 Buffer 留字节 + 状态不变续传。
- **返回值二态 vs 三态**：false=坏请求（回 400）、true && !gotAll=还要更多数据——上层靠 gotAll() 区分。
- while 缺 kGotAll 分支：**潜在死循环**——正确性依赖 HttpServer::onMessage 在 gotAll() 后立刻 reset()。
- reset 用 swap(dummy)：O(1) 清 map/string 且不易漏字段；但 swap 漏了 query_ 就是隐患。
- 头部结束即 kGotAll：body/下一请求字节留在 inputBuffer，reset 后会被误解析——故必须短连接丢弃（不支持 pipeline）。
- 状态机存 TcpConnection::context_（std::any）：per-connection 半包状态，any 解开 TcpServer/TcpConnection 对 HTTP 头的编译期依赖。
- query 应从 question+1 截取；URL decode 留给业务。

### HttpResponse
- explicit HttpResponse(bool close)：连接开关由调用方在建响应时拍板；中途才知要关（鉴权失败）可改 closeConnection_。
- 405 vs 413：405 方法本身被禁（POST/PUT），413 借用表示「声明了不支持的负载」，400 留给解析失败；更严谨可用 501。
- setContentType 不自动推断：保持薄模型；缺头时浏览器常按 text/html 或嗅探处理。
- 短连接不写 Content-Length：靠 TCP EOF 定界；部分客户端会等到超时——长连接必须写 Content-Length 或 chunked。
- `%zd` 与 size_t：应为 `%zu`；LP64 上碰巧成立，body 超 LONG_MAX 会打印成负数。
- 永远 HTTP/1.1：对只按 1.0 语义解析的客户端（Connection/Content-Length 处理）有影响。
- 无 Date 头：缓存/代理靠 Date 做新鲜度计算；教学库可省，生产库必须补（RFC 9112 §6.6.1）。
- Date 应「每秒缓存格式化结果」的全局字符串（IMF-fixdate），多线程用 atomic/mutex 防撕裂读。
- addHeader 同名覆盖：框架头单独 append 可能出现双 Connection——需统一写入口。
- HEAD 支持：appendToBuffer 需知道「这是 HEAD」跳过 body——应在 onRequest 根据 method 决定。

### HttpServer
- 组合而非继承：保护协议接线不被用户覆盖；代价是无法定制 Acceptor 或替换解析器。
- any_cast<HttpContext>(std::any*)：走指针重载，失败返回 nullptr 且无检查——安全性来自「仅 onConnection 创建且必 setContext」的约定。
- gotAll 后 reset 不循环 parse：pipeline 不支持——剩余字节要等下一次读事件，若对端不再发数据会一直滞留。
- 405/413 准入换 Buffer 永不膨胀：一旦等 body，readv 抽干内核缓冲 + vector 扩容会 OOM。
- keep-alive 精确匹配 "close"/"Keep-Alive"：`Close`/`keep-alive` 会被误判——头值应大小写不敏感。
- 400 手写裸字符串 vs appendToBuffer：不复用导致头不全（缺 reason/Content-Length）。
- defaultHttpCallback 404+closeConnection=true：未注册业务时全短连接，与 HTTP/1.1 默认长连接不符。
- shutdown() 是写半关闭：响应 send 进输出缓冲后立即 shutdown，数据未发完由 handleWrite 续传后才真正关。
- 400 后 context 仍坏状态：对端又发数据会再次进入 onMessage 解析失败——依赖 shutdown 后连接快速关闭。
- 回调在 IO 线程执行：重业务应自行投递线程池，否则阻塞该 loop 上所有连接。

---

## L5 应用与测试

### app/http_server/main.cpp
- any 挂 HttpContext：解析状态必须 per-connection 且跨 onMessage 存活；挂在 context_ 天然与连接同生命周期。
- 直接用 TcpServer 是为演示库主线；复用 HttpServer 则把解析+准入收进库——本文件故意「再实现一遍」作对照。
- keep-alive：1.1 默认长连接是 RFC 语义；tolower 后精确比 "close" 不处理 token 列表，混合值会判成 keep-alive。
- threadNum=0 单 Reactor、>0 one loop per thread；listen() 内部调 start() 命名不一致。
- 无信号处理：SIGINT 不优雅退出、SIGPIPE 被库忽略但仍无自定义处理。

### Router / Handlers
- 空壳 + GLOB 是「预留实现文件」的常见脚手架。
- 学习型 HTTP 示例通常先做精确 map，再扩展前缀；动态段需匹配顺序约定（静态优先）。
- 未命中 404 属应用语义，应由 Router/业务决定，不应写死在 TcpServer/HttpServer 层。
- handler 签名对齐 `HttpCallback` 最有利于展示「若用 HttpServer 只需 setHttpCallback」。
- 暴露 conn 会把传输层泄漏进业务，一般只给 HttpRequest/HttpResponse。

### src/main.cpp
- `src/myMuduo` 是未接入网络库的骨架可执行；真正的示例入口在 `app/http_server`。
- 不链接 MUDUO_LIB 故现在能编过；一旦 include 网络类并实例化就会链接失败，需补 `target_link_libraries`。
- include_directories 是旧式全局写法；target_include_directories 更精确（不影响其他 target）。

### test/test_http_parse.cpp
- false = 解析失败（坏请求→400）；!gotAll() = 半包/未完成，状态机可继续。
- body 不解析是库的明确取舍；PostWithBody 应断言 contentLength() 而非注释掉的 body()。
- 局部 const std::string 是为与 const char*/std::string 混用时类型稳定，避免 EXPECT_EQ 指针比较陷阱。
- 半包测试：多次 append + 多次 parse，断言 ok && !gotAll()，最后一次才 gotAll()。
- 同名多头：std::map 的 [] 会覆盖，getHeaders 返回最后一个——HTTP 多值头语义不符。

---

## 附：跨文件综合题答案要点

1. **连接生命周期状态机**：
   - kDisconnected → kConnecting：TcpConnection 构造（baseLoop）/ Connector start
   - kConnecting → kConnected：connectEstablished（ioLoop）
   - kConnected → kDisconnecting：shutdown()（任意线程 → shutdownInLoop）
   - kDisconnecting → kDisconnected：handleClose → connectDestroyed（ioLoop→baseLoop→ioLoop）
   - kConnected → kDisconnected：forceClose / handleRead 返回 0 → handleClose

2. **两次线程转移**：Channel 必须在其归属 EventLoop 上 enableReading/removeChannel；fd close 在错误线程会 fd 复用错乱。baseLoop 管连接表（免锁），ioLoop 管具体连接 IO。

3. **统一事件源**：poll 同时等 IO 与跨线程信号——listenfd/connfd 是网络 IO，wakeupFd(eventfd) 是跨线程唤醒，timerfd 是定时到期。条件变量无法融入 poll 集合。

4. **免锁本质**：connections_、activeChannel_、Channel 状态等完全不加锁——靠 one loop per thread + assertInLoopThread 线程亲和 + 跨线程任务队列（runInLoop/queueInLoop）串行化。

5. **生命周期陷阱清单**：
   - WeakCallback：定时器回调时对象可能已析构
   - Channel::tie：handleEvent 期间拥有者可能被析构
   - enable_shared_from_this：ioLoop pending functor 延迟执行时对象可能已销毁
   - TcpClient 析构改绑 closeCallback：TcpClient 已毁后连接关闭回调悬挂 this
   - TimerId sequence：Timer 地址被复用导致 cancel 误删（ABA）

6. **HTTP 取舍**：
   - 不解析 body → 单请求内存有上界；打破「头部结束即 kGotAll + 不消费 buf」才能支持
   - 不支持 pipeline → reset 后不循环 parse；打破「gotAll 后立刻 reset」才能支持
   - 不支持 keep-alive+body → 带体一律短连接；需 body 上限 + 读满 Content-Length 才能支持

7. **疑似 bug 清单**（已验证/高度可疑）：
   - `EventLoop::quit()` wakeup 条件写反（应 `!isInLoopThread()`）——**确认疑似 bug**
   - `Thread::start()` 成功路径未设 `started_=true`——**确认疑似 bug**
   - `ThreadData` 未用参数 name 初始化 name_——**确认疑似 bug**
   - `Timestamp::fromUnixTime` 直接相加、`toFormattedString` 用 `/` 且 `%04d`——**确认疑似 bug**
   - `HttpRequest::swap` 不交换 query_——**有意为之但实战会串值**
   - `epoll_create(EPOLL_CLOEXEC)` 应用 `epoll_create1`——**确认疑似 bug**
   - `TcpConnection::send` 跨线程 string_view FIXME——**真实 UAF 隐患**
   - `SocketOps::bind` 长度 `sizeof(*addr)` IPv6 时可疑
   - `Acceptor` 只判 connfd>0 丢弃 fd 0
   - `HttpContext::parseRequest` while 缺 kGotAll 分支（潜在死循环）
   - `HttpResponse::appendToBuffer` `%zd` 应为 `%zu`
   - `HttpServer` Connection 头值大小写敏感
