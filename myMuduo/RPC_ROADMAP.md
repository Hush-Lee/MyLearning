# myMuduo → 协程化 RPC 改造路线图（RPC_ROADMAP）

> 目标：把 myMuduo（回调式 one-loop-per-thread 网络库）改造成 **基于 C++20 协程的 RPC 框架**。
> 路线：**Phase 1 先做回调式 RPC（同构移植 muduo 官方示例）→ Phase 2 学协程并写"事件循环→协程"适配层 → Phase 3 协程 RPC 成型**。
> 参照物：yalantinglibs（coro_rpc/struct_pack/coro_io/coro_http）＝目标形态与序列化参考，**学模式、不搬代码**（其 IO 底座是 standalone Asio，不是本项目的 EventLoop）。

---

## 0. 开工前基线（Phase 0 之前先做）

### 0.1 现状清单（已核实）
- ✅ `EventLoopThreadPool::getNextLoop()` 0 线程未初始化 —— **已修复**（`loop = baseLoop_`），http_server 压测 4 万 req/s（4 loop）可用。
- ✅ `HttpResponse` keep-alive 头部拼写 —— 已修复。
- ⚠️ 未修复已知缺陷（做 RPC 前建议先修，尤其 1、2）：
  1. `EventLoop::quit()` 唤醒条件写反（应 `!isInLoopThread()`）——影响跨线程优雅退出
  2. `Connector::start()` 把 `connect_` 置 `false` —— **TcpClient/Connector 不可用，RPC 客户端依赖它，必须先修**
  3. 跨线程 `TcpConnection::send(string_view)` 只绑 `data()` 指针未拷贝 → 悬垂（应拷贝字符串再投递）
  4. `sockets::bind/connect` 传 `sizeof(struct sockaddr)=16`（应 `sockaddr_in6` 的 28）→ IPv6 截断
  5. 小项：EpollPoller 用当前 errno 判 EINTR、Acceptor `connfd>0` 应 `>=0`、`setHightWaterMarkCallback` 拼写错等（详见 `.work/notes/ch08.md §5`）
- 📌 库能力确认：事件循环/定时器/多线程/TcpServer 主路径可用；**缺**：异步日志后端（现同步写 stdout）、线程池/BlockingQueue、TcpClient 有效路径。

### 0.2 前置阅读（对应 `.work/notes/READING_GUIDE.md`）
- 必须完成 L2（连接生命周期/状态机）与 L4（runInLoop 跨线程/定时器）的理解。
- 重点自测：能画出「TcpServer 收新连接到关闭」含线程切换的时序图。

---

## 1. 总体架构目标

```
                  ┌─────────────────────────────────────────────┐
  RPC 客户端        │             RPC 服务端                        │
  co_await call<>  │  EventLoop(Pool)  Reactor + 协程调度           │
  ───────────────▶ │  ┌────────────┐   ┌───────────────┐          │
  RpcChannel       │  │ Router     │   │ 协程适配层      │          │
  req_id 关联表    │  │ method→fn  │   │ Awaiter/调度   │          │
  超时/取消        │  └────────────┘   └───────────────┘          │
                   │         ▲ 序列化(struct_pack/struct_json)       │
                   │  ┌──────────────────────────────┐             │
                   │  │ RpcCodec: Buffer 分帧/组包     │             │
                   │  └──────────────────────────────┘             │
                   │  ┌──────────────────────────────┐             │
                   │  │ myMuduo net: EventLoop/Poller/│             │
                   │  │ TcpServer/TcpConnection/Buffer│  ← 现成底座   │
                   │  └──────────────────────────────┘             │
                   └─────────────────────────────────────────────┘
```

**核心思想**：Reactor 不变，把「回调消费事件」改成「协程 co_await 事件」。
事件循环就是协程调度器：事件到达 → 在 **fd 所属 IO 线程** 恢复协程（保持 one-loop-per-thread 免锁）。

---

## 2. 协议与消息格式草案（先定协议，再写代码）

### 2.1 二进制分帧（TCP 字节流上的消息边界）
固定 12 字节头 + 负载，便于 `Buffer` 一次切出完整消息：

```
 0               1               2               3
 0 1 2 3 4 5 6 7 0 1 2 3 4 5 6 7 0 1 2 3 4 5 6 7 0 1 2 3 4 5 6 7
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|      magic(2B, "MU")   | ver(1B) |  type(1B)  |               |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|        req_id (4B, 大端)         |     payload_len (4B, 大端)   |
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
|                    payload (payload_len 字节)                  |
+                                                               +
```

- `magic`：`"MU"`（0x4D55），校验不是乱数据。
- `ver`：1。
- `type`：`REQUEST=1 | RESPONSE=2 | ERROR=3 | HEARTBEAT=4`。
- `req_id`：客户端生成（原子递增），服务端**原样回填**；支撑客户端多路复用与乱序。
- `payload_len`：限制上限（如 64 MiB），防恶意超长。
- 服务端读取：`Buffer` 攒数据 → 查 magic/长度 → 切出完整消息 → 回调/恢复协程。

### 2.2 序列化选择
| 方案 | 优点 | 缺点 | 建议 |
|---|---|---|---|
| **struct_pack**（yalantinglibs，纯头文件） | 零拷贝友好、快、免写 .proto | 引入第三方依赖 | **首选**：拿它当前置学习的"现成件" |
| struct_json | 可读、易调试 | 慢、体积大 | 调试/配置用 |
| 自写 (memcpy 布局) | 零依赖、学原理 | 易错、难扩展 | 学习"为什么需要序列化"时手写一个 mini 版 |
| protobuf | 生态成熟 | 依赖重、要代码生成 | 可选（对齐 muduo 官方 rpc 示例时用） |

### 2.3 元数据（建议 payload 内部用 struct_pack 打包一层 meta）
```cpp
struct RpcMeta {
  std::string method;      // 服务端路由键，如 "calc.add"
  std::vector<char> args;  // 方法实参序列化字节
};
// RESPONSE 的 payload: RpcReply { int32 code; std::vector<char> result_bytes; }
```

### 2.4 方法分发决策：编译期注册表 vs 运行时"反射"

**结论先行：默认实现"注册表"，不实现反射；仅当出现跨语言/泛化调用/未知类型分发需求时再引入描述符式机制（struct_pb / protobuf）。**

先分清两个概念（C++ RPC 社区常混为一谈）：

| | Java 式动态反射 | C++ 编译期注册表 |
|---|---|---|
| 含义 | 运行时查看类成员、按字符串/符号调用 | 编译期把 handler 登记进 `map<string, RawHandler>`，运行时只**查表** |
| C++ 原生支持 | 无（C++26 reflection 也基本是编译期） | ✅ 模板 + 静态注册（约 30 行 `function_traits`） |
| coro_rpc 用哪种 | 不用 | 用（`register_handler<&Fn>()` 即编译期注册） |

**为什么 coro_rpc/struct_pack 路线零反射也够用**：
- 两端代码一起发布，方法签名在**编译期**已知；网络上只传"字符串方法名 + 字节负载"。
- 服务端查表得到类型擦除后的统一签名，再在 handler **内部**用自己写死的类型做反序列化——不需要运行时知道签名。
- struct_pack **没有运行时 schema**，天然不带反射能力；protobuf 自带描述符（`GetDescriptor`/按名字 `New()`），那是另一条路线。

**服务端分发核心（Phase 1 实现目标）**：
```cpp
// 类型擦除的统一 handler 形态：字节进、字节出
using RawHandler = std::function<std::vector<char>(const std::vector<char>&)>;
std::map<std::string, RawHandler> router_;   // "calc.add" -> 擦除后的 handler

// 编译期注册模板（示意）：拆出 Args.../Ret，内部用 struct_pack 序列化
template <auto Fn> void register_handler(std::string name);  // 由 function_traits 实现
```

**什么情况才升级到"真反射式"机制**（新增独立组件，勿混入 Router）：
- 泛化/动态调用：网关、脚本、管理后台只知道"方法名 + JSON 参数"；
- 未知类型消息分发：收到字节先按 `type_name → New()` 建对象；
- 跨语言/多版本兼容：需要描述符做字段级校验与演进。
- 对应选型：**struct_pb（yalantinglibs，带 schema 反射式序列化）或 protobuf MessageFactory**，而不是手写反射。

**阶段取舍**：
- Phase 1：只做注册表（RawHandler + function_traits），**验收无需任何反射能力**。
- Phase 3 可选：加"轻量方法描述表"`map<method, {参数个数/名称}>` 用于调试与一致性校验（成本极低，不要叫它反射）。
- 何时引入 struct_pb/描述符式序列化：出现上面三种需求时再评估，且放在独立协议模块里。

---

## 3. 分阶段实施（每个 Phase 含：任务 / 产出 / 验收标准）

### Phase 0 —— 补课与清障（预估 3~5 天）
- 任务：完成 READING_GUIDE L2/L4；修复 0.1 中缺陷 ①②③④（尤其 **Connector**，否则客户端做不了）。
- 产出：myMuduo 可稳定跑 TcpServer + TcpClient（写个 echo client 验证 Connector/TcpClient 修复）。
- 验收：
  - [ ] gdb/strace 现场能解释一次连接的完整生命周期；
  - [ ] `TcpClient` 成功连上 `TcpServer` 并 echo 1000 次不崩；
  - [ ] 跨线程 quit 能在 1s 内退出（验证 ①）。

### Phase 1 —— 回调式 RPC（在现有模型上加协议层，预估 5~8 天）
- 参照：muduo 官方 [`examples/protobuf/rpc`](https://github.com/chenshuo/muduo/tree/master/examples/protobuf/rpc)（RpcCodec + RpcChannel 思路，同构移植）。
- 任务：
  1. 新目录 `rpc/`：`RpcCodec`（按 2.1 分帧/组包，基于现成 `Buffer`）、`RpcServer`（Router: `std::map<std::string, Handler>`）、`RpcChannel`/`RpcClient`（req_id 分配 + 待响应表 `std::map<uint32_t, Callback>` + TimerQueue 超时）。
  2. 序列化先用 struct_pack（或自写 mini 版），方法签名 `int add(int,int)`、`std::string echo(std::string)`。
  3. 支持 `TcpServer::setThreadNum(n)` 多线程；每连接独立 req_id 空间或全局均可（协议层不感知线程）。
- 产出：`examples/calc/`：client/server 可执行文件。
- 验收：
  - [ ] 单连接串行 10 万次 `add` 调用结果全对；
  - [ ] 客户端 100 并发 × 每连接 1 万次，**响应乱序到达仍能按 req_id 配对**（人为延迟服务器响应验证）；
  - [ ] 超时调用（如 1ms 超时）正确触发超时回调/错误返回，且不泄漏 pending 项；
  - [ ] 畸形/超长包被拒（magic/长度校验），连接按策略断开。

### Phase 2 —— C++20 协程 + "Reactor→协程" 适配层（预估 5~8 天）
- 参照：**coro_io / coro_http 的 asio 协程适配**（学它怎么把 `asio::async_*` 包成 `co_await`；把它的 asio 换成你的 `runInLoop + Channel 回调`）。
- 任务：
  1. 学透：`co_await`/`Awaiter`/`await_suspend`/`await_resume`、协程句柄、symmetric transfer。
  2. 写 `rpc/coro/` 基础件：
     - `LoopAwaiter`（co_await 一个任意 `runInLoop` 任务，保证在目标线程执行）；
     - `ReadAwaiter`/`WriteAwaiter`（挂起协程 → 把恢复函数注册成 Channel 读/写回调 → 事件到达在所属 loop 线程 resume）；
     - `SleepAwaiter`（包装 `TimerQueue` 的 `runAfter`）。
  3. 关键约束实现并断言：**协程 resume 必须回到 fd 所属 loop 线程**（用 `EventLoop::assertInLoopThread()` 校验），跨线程 resume 一律经 `queueInLoop`。
- 产出：`examples/coro_echo/`：协程式 echo server/client（`co_await` 读一行、写回）。
- 验收：
  - [ ] 单线程 1 万协程 echo 全对、无内存泄漏（ASan/`valgrind` 抽查）；
  - [ ] 在 2 线程模式下运行，全程无 `assertInLoopThread` 失败（亲和正确）；
  - [ ] 500 并发协程同时挂起再唤醒，无崩溃、无丢失事件。

### Phase 3 —— 协程 RPC 成型（预估 5~10 天）
- 任务：
  1. 客户端 `co_await rpc.call<Add>(a, b)`：内部 = 组包发请求 + 挂起协程 → 响应按 req_id 到达后恢复 + 支持超时/取消（timer 回调里把协程恢复为错误/异常）。
  2. 服务端 handler 支持**协程函数**（`Lazy<std::string> handler(args)`），Router 用 `std::function` 兼容两种形态。
  3. 补：连接管理/保活（HEARTBEAT 消息）、单连接多请求流水线、背压（HighWaterMark 现成）。
- 产出：`examples/rpc_coro/`：协程 RPC 完整示例；`bench/`：压力测试程序。
- 验收：
  - [ ] `add/echo` 协程调用正确率 100%，含 10 万次并发混合调用；
  - [ ] 超时/取消路径可测（挂起 5s 的 handler + 100ms 超时客户端 → 准时返回错误、服务端无泄漏）；
  - [ ] 多线程模式（4 loop）吞吐 > 单线程基线（参考：http 现为 1.5万→4 万 req/s 的量级差异）；
  - [ ] 与 coro_rpc（同机、同 struct_pack）跑对比基准，产出差距分析报告。

### Phase 4（可选）—— 打磨
- 异步日志后端（把 stdout 同步日志换成后端缓冲写盘，否则压测日志是瓶颈）；
- 连接池、断线重连（修好 Connector 后自然获得）、请求级 deadline 传播；
- 文档：协议文档 + 架构图 + 与 coro_rpc 的对比 README。

---

## 4. 关键设计问题与陷阱（提前想清楚）

1. **协程在哪恢复**：必须回到 fd 所属的 loop 线程（one-loop-per-thread 亲和），否则数据竞争。coro_io 处理多 io_context 的投递方式值得逐行读。
2. **stackless vs stackful**：用 C++20 原生 stackless（与 coro_rpc 一致）；不要为"好写"引入 ucontext/boost.context 栈式协程，两种模型心智完全不同。
3. **req_id 生命周期**：pending 表条目必须保证"响应 / 超时 / 连接断开"三态必达其一，且只达一次（防悬垂协程永不恢复）。
4. **回调与协程并存过渡**：Phase 3 中两种风格共存；接口层留 `completion_token` 式双形态（参考 asio 思路）可平滑迁移。
5. **对象生命周期**：协程里捕获 `TcpConnectionPtr`/`RpcChannel` 引用时要遵循本书 ch1 的 shared_ptr/weak 规则，协程帧可能跨越连接销毁点。
6. **背压**：RPC 客户端大量并发请求时 output buffer 会涨，用现成 HighWaterMark/WriteComplete 回调或协程侧限流。

---

## 5. 资料与参照清单

| 主题 | 材料 | 与本项目的关系 |
|---|---|---|
| 回调式 RPC 蓝本 | muduo `examples/protobuf/rpc`（[GitHub](https://github.com/chenshuo/muduo/tree/master/examples/protobuf/rpc)） | 与 myMuduo 同构，Phase 1 直接移植思路 |
| 协程 RPC 目标形态 | yalantinglibs [coro_rpc](https://github.com/aimoonchen/yalantinglibs) | 学路由/req_id/超时设计；**不搬 IO 层** |
| 序列化现成件 | yalantinglibs [struct_pack](https://github.com/aimoonchen/yalantinglibs) | Phase 1 起可直接使用 |
| 事件循环→协程适配 | yalantinglibs coro_io/coro_http（asio 包装） | Phase 2 的"翻译词典" |
| 底层原理 | `.work/notes/ch01~ch08.md`、`SUMMARY.md` | 本项目设计意图 |
| 阅读方法 | `.work/notes/READING_GUIDE.md` | Phase 0 前置 |
| 观察实验 | Wireshark + `strace -f -e trace=network` 抓 http_server | 建"底层数据传输"体感 |

---

## 6. 一句话总结

> 先修 Connector 等缺陷让 TcpClient 可用 → 抄 muduo 官方 RPC 示例跑通"回调式 RPC" → 学 coro_io 把 myMuduo 的 Reactor 包成 `co_await` → 再套上 RPC 语义即得**基于本库的协程 RPC**。
> yalantinglibs/coro_rpc 提供协议与序列化的"标准答案"，提供基准目标，但协程调度这一层必须自己落在自己的 EventLoop 上——这正是本项目最有价值的学习点。
