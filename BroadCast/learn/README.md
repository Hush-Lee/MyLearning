# learn/ —— 补 Linux IO 模型这一课

这个目录是为 muduo 项目准备的补课练习。**不要从系统编程教材第一章开始看** —— 进程、
信号、文件 IO、套接字这些主干你在 BroadCast 里都已经实践过了，重复学性价比很低。

真正的缺口只有一个模块：**IO 多路复用**。它恰好是 muduo 的骨架。

## 编译

```sh
./build.sh
```

## 练习一：epoll 的 LT 与 ET

```sh
./01_epoll lt    # 水平触发
./01_epoll et    # 边缘触发
```

程序启动后，另开一个终端写入数据：

```sh
printf 'AAAA\nBBBB\nCCCC\n' > /tmp/epoll_test_fifo
```

**要观察的核心差异：**

| | 水平触发 LT | 边缘触发 ET |
|---|---|---|
| 通知时机 | 只要缓冲区有数据就持续通知 | 只在状态变化的那一刻通知一次 |
| 读数据要求 | 读一次就行，下次还会通知 | **必须循环读到 EAGAIN** |
| 漏读后果 | 无影响，下次继续通知 | 数据永久滞留，不会再通知 |

**为什么 muduo 默认用 ET？** 因为 ET 通知次数少、系统调用少，性能更好。
代价是必须把 `read` 包在循环里一直读到 `EAGAIN` —— 这是写 muduo 时最容易出 bug 的地方。

## 练习二：eventfd 跨线程唤醒

```sh
./02_eventfd
```

**要理解的核心问题：** IO 线程阻塞在 `epoll_wait` 上，另一个线程怎么叫醒它？

答案：`eventfd`。它本身也是一个 fd，注册进 epoll 后，往它写入 8 字节就会让它
变成"可读"，`epoll_wait` 立刻返回。

**为什么不用 `condition_variable`？** 因为 cv 和 `epoll_wait` 是两个独立的等待点，
唤醒 cv 根本不会让 `epoll_wait` 返回。这是 muduo 里 `queueInLoop` 必须依赖
`eventfd` 而不能用 cv 的原因。

代码里还演示了 muduo 的两个关键技巧：

1. **`runInLoop` 的线程判断**：同线程直接执行（无需加锁），跨线程才投递队列。
   这是 "one loop per thread" 能做到无锁的前提。
2. **`doPendingFunctors` 里的 swap**：用 `tasks.swap(pending_)` 把整个队列换出来
   再在锁外执行。临界区极小，且避免了"任务内部再调 queueInLoop"造成的死锁。

## 后续可以自己动手加的练习

- **01 补充**：把 ET 模式的循环读去掉，看数据是否会丢失（故意制造 bug 来理解）
- **02 补充**：把 `eventfd` 换成 `condition_variable`，验证它确实无法唤醒 `epoll_wait`
- **03 建议**：写一个 `timerfd` 演示，理解 muduo 的 `TimerQueue` 为什么不用 `alarm`/`setitimer`
- **04 建议**：把 BroadCast 的"一线程一频道阻塞发送"改造成基于 epoll 的事件驱动 —— 这是两个项目的衔接点
