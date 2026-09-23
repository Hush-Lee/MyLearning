# BroadCast 项目长期记忆

## 项目性质
Linux 多播网络电台**服务端**（C++20 + CMake）。参照 B 站李慧芹《Linux 嵌入式 C 语言》
P267–P288「IPV4 流媒体广播项目」。目前只有 server 端，**无 client**。

## 工程约定
- 构建：CMake，C++20，静态库分模块（`medialib` / `thr_list` / `thr_channel` / `mytbf`）
- 构建入口：`build/build.sh`（支持 `clean` 参数，自动配置+编译+跑测试）
- 测试：gtest（FetchContent 拉取 v1.15.2），`ctest` 运行，现有 7 个用例
- 模块划分：
  - `include/proto.hpp` —— 报文协议（`msg_channel_st` / `msg_list_st`，`__attribute__((packed))`）
  - `include/site_type.hpp` —— `chnid_t` 类型定义
  - `lib/server_conf.hpp` —— 全局配置 + 默认值宏（`DEFAULT_*` 统一前缀）
  - `lib/medialib.*` —— 媒体库扫描（glob）、频道上下文、读 mp3
  - `lib/thr_list.*` —— 频道列表广播线程（LISTCHNID）
  - `lib/thr_channel.*` —— 频道数据发送线程（一线程一频道）
  - `lib/mytbf.*` —— 令牌桶流控
  - `src/main.cpp` —— 命令行解析、守护进程化、socket 初始化、启动各线程
- 默认值：多播组 224.2.2.2、端口 1989、媒体库 /var/media/、网卡 eth0

## 用户背景与目标
- 正在**同时写 muduo 网络库**，且已用 **C++20 标准库替代原有的 pthread 封装和 Boost**
  （`std::jthread` + `std::stop_token` 替代 `pthread_cancel`，`std::counting_semaphore`
  替代 Boost 的 barrier/semaphore 等）
- 自评「Linux 系统编程没有完整学习」
- 目标：C++ 后端方向求职，需要项目组合支撑简历

## 重要判断（已与用户沟通）
- BroadCast 面试价值**中等偏下**，定位为「第二个项目」；主力项目位留给 muduo
- BroadCast 加分项：令牌桶流控算法、多播冷门知识、守护进程标准流程
- BroadCast 扣分项：无并发压力（UDP 单向推送，不涉及 C10K）、本质是 C 项目、无压测数据
- 两者关系：**约 85% 互补、15% 重叠**。唯一真重叠是 pthread 基础使用（属共用地基）
- **用户真实缺口收窄**：不是「整个 Linux 系统编程」，而是「IO 多路复用」这一个模块。
  进程控制/信号/文件 IO/套接字主干在 BroadCast 中已实践（已用 socket、setsockopt、
  sendto、fork、dup2、setsid、chdir、umask、sigaction、open/read/close、fcntl）。
  待补：epoll、eventfd、timerfd、O_NONBLOCK 语义、accept4、readv/writev

## learn/ 目录
面向 muduo 的补课练习，`learn/build.sh` 一键编译：
- `01_epoll_lt_vs_et.cpp` —— 直观对比 LT/ET 触发（含"必须读到 EAGAIN"演示）
- `02_eventfd_wakeup.cpp` —— 极简 MiniEventLoop，演示 eventfd 跨线程唤醒 +
  `runInLoop` 线程判断 + swap 缩小临界区（已实机验证通过）
- `README.md` —— 补课思路说明与后续练习建议
