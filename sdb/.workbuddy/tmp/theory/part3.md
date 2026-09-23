> 本篇内容摘自原书第 3、10、18 章（中译本 `ch03-附加到进程.md`、`ch10-信号与系统调用.md`、`ch18-多线程.md`）。

# 第三篇　调试接口：ptrace 模型与停止模型

调试器之所以能观察并控制另一个进程，依赖的是 Linux 内核提供的一组进程追踪机制。本篇讲清这些机制「是什么、为什么这样工作、一次停止到底意味着什么」，为动手实现调试器建立底层依据。所有讨论都围绕 `ptrace` 系统调用、等待子进程状态变化的 `waitpid`，以及内核、追踪者（tracer，即调试器）与被追踪者（tracee，即被调试进程 inferior）三方的协作展开。

## 3.1　ptrace 概览：tracer / tracee、请求式 API、权限与限制

在 Linux 上，调试器与被调试进程（inferior）之间的所有通信，几乎都通过 `ptrace` 这一个系统调用完成。`ptrace` 是 Linux 提供的主要调试接口。

`ptrace` 位于 `<sys/ptrace.h>` 头文件中，接口形式如下：

```cpp
long ptrace(enum __ptrace_request request, pid_t pid,
            void *addr, void *data);
```

`request` 参数表明想要执行的操作，可以是从读内存、把一个进程设置为可被追踪，一直到发送 `SIGKILL` 的任何事情。`pid` 参数是想要操作的进程的 PID。`addr` 和 `data` 的含义则随传给 `request` 的值而变化。可用命令的完整列表请参阅 man page，因为这里涵盖的内容非常多（通常 36 件，但具体特性会随 Linux 内核版本而变）。

`ptrace` 的返回值取决于具体的 `request`，但一般来说，出错时它会返回 -1 并设置 `errno`。返回值的含义会随着所传参数而变，既令人困惑又难以正确处理，这恰恰是糟糕 API 设计的一个例证。虽然很容易忽略返回值，但应当始终检查 `ptrace` 的调用是否返回了 -1，如果是，就把错误报告给用户。

从概念模型上看，`ptrace` 是一种请求式（request-based）API：调试器作为 tracer，向内核发起一个带类型的请求（`request`），内核在被追踪进程（tracee）的上下文里执行该请求，并把结果交还给 tracer。tracee 在这一过程中始终处于被 tracer「掌管」的状态——它的执行会被暂停，直到 tracer 显式地让它继续。`ptrace` 并不是一套现代、正交的调试抽象，而是历史上逐步累加出来的能力集合，tracer 与 tracee 的父子/追踪关系、权限检查、信号投递都交织在少数几个请求里。

在权限方面，`ptrace` 受内核的追踪权限约束：通常只有同一用户的进程、且具备相应 capability（或满足 YAMA 等安全模块的策略）才能附加到目标进程；向目标发送 `PTRACE_ATTACH` 等请求时，内核会执行安全检查，确认调用者确实被允许调用 `ptrace`（原书 §10，内核 `sys_ptrace` 路径）。

## 3.2　建立调试关系：PTRACE_TRACEME 与 PTRACE_ATTACH 的语义差别

调试器要建立一条追踪关系，有两种典型起点：自己启动一个被调试进程（启动，launch），或去附加到一个已经在运行的进程（附加，attach）。`ptrace` 用两个不同的请求表达这两种语义。

**PTRACE_TRACEME：由被调试进程自己声明「我愿意被追踪」（launch 路径）**

在 launch 路径里，调试器先 `fork` 出一个子进程。子进程在调用 `exec*` 替换成目标程序之前，必须先调用 `PTRACE_TRACEME`，把自身标记为「可被追踪」：

```cpp
if (pid == 0) {
    if (ptrace(PTRACE_TRACEME, 0, nullptr, nullptr) < 0) {
        std::perror("Tracing failed");
        return -1;
    }
    if (execlp(program_path, program_path, nullptr) < 0) {
        std::perror("Exec failed");
        return -1;
    }
}
```

关键点在于：是子进程自己发起 `PTRACE_TRACEME`，意思等同于「通知内核，我的父进程将被允许对我发起 `ptrace` 请求」。这样设置之后，将来调试器（父进程）才能向该进程发送更多 `ptrace` 请求。随后 `execlp`（或 `exec` 族中的任一变体）执行目标程序。

Linux 在这里提供了一处便利：如果一个进程正被 `ptrace` 追踪，那么对它发起一次 `exec` 调用时，Linux 会让该进程停下来——于是调试器随后用 `waitpid` 等待，就能恰好在目标程序刚要运行、却尚未运行任何指令的时机接管控制。

**PTRACE_ATTACH：由调试器附加到已有进程（attach 路径）**

对于已经在运行的进程，调试器直接以目标 PID 发起 `PTRACE_ATTACH`：

```cpp
pid = std::atoi(argv[2]);
if (ptrace(PTRACE_ATTACH, pid, /*addr=*/nullptr, /*data=*/nullptr) < 0) {
    std::perror("Could not attach");
    return -1;
}
```

`PTRACE_ATTACH` 与 proc 的 ID 一起传给 `ptrace`，以此附加到这个进程。这样一来，Linux 就会允许调试器向该进程发送其他 `ptrace` 请求；它还会向该进程发送一个 `SIGSTOP` 来暂停其执行。同样地，应当检查 `ptrace` 是否返回错误，并借助 `errno` 把出错原因打印给用户。

两者的语义差别可以归纳如下：

| 维度 | PTRACE_TRACEME（launch） | PTRACE_ATTACH（attach） |
|---|---|---|
| 调用者 | 被调试进程自身（fork 出的子进程） | 调试器（tracer） |
| 调用时机 | 在 `exec` 之前 | 目标进程已经在运行 |
| 内核动作 | 标记「父进程可追踪我」，不主动发停止信号 | 建立追踪关系，并向目标发 `SIGSTOP` 暂停它 |
| 追踪关系的起点 | 子进程自报，等待父进程接管 | 父进程主动夺取控制权 |
| 调试器如何同步 | `waitpid` 等待 `exec` 触发的停止 | `waitpid` 等待 `SIGSTOP` 触发的停止 |

`PTRACE_ATTACH` 之所以要发送 `SIGSTOP`，是为了在建立关系的瞬间就让被调试进程停住，避免它在调试器还没准备好之前就继续运行。`PTRACE_TRACEME` 则不需要这一动作——因为子进程在 `exec` 之前本来也还没开始执行目标代码，而 `exec` 本身会天然产生一次停止，调试器用 `waitpid` 即可接住。

附加完成后，调试器都应调用 `waitpid` 等待一次状态变化（`WIFSIGNALED` 等宏可检查返回 `status` 的属性），再接受任何用户输入。

## 3.3　ptrace 能力清单

`ptrace` 的能力可以分类归纳。下表列出本篇涉及的请求（request）及其作用，字段与宏名保留原文：

| 类别 | 请求（request） | 作用 |
|---|---|---|
| 建立关系 | `PTRACE_TRACEME` | 子进程声明自身可被父进程追踪（launch 用） |
| 建立关系 | `PTRACE_ATTACH` | 附加到已有 PID 的进程，并发送 `SIGSTOP` 暂停它 |
| 建立关系 | `PTRACE_DETACH` | 解除追踪关系，并可选择恢复目标运行 |
| 寄存器 | `PTRACE_GETREGS` | 取回所有通用寄存器（GPR）的当前值 |
| 寄存器 | `PTRACE_SETREGS` | 写回通用寄存器 |
| 寄存器 | `PTRACE_GETFPREGS` | 取回浮点寄存器（FPR） |
| 寄存器 | `PTRACE_SETFPREGS` | 写回浮点寄存器 |
| 寄存器 | `PTRACE_PEEKUSER` | 读 `user` 区（含调试寄存器 `dr0`–`dr7`、伪寄存器 `orig_rax` 等） |
| 寄存器 | `PTRACE_POKEUSER` | 写 `user` 区 |
| 内存 | `PTRACE_PEEKDATA` | 读取给定地址处的 8 字节内存 |
| 内存 | `PTRACE_PEEKUSER` / `PTRACE_POKETEXT` 等 | 读写代码/数据区 |
| 执行控制 | `PTRACE_CONT` | 让当前处于暂停状态的进程继续执行 |
| 执行控制 | `PTRACE_SINGLESTEP` | 单步执行一条指令后停止（依赖陷阱标志 TF） |
| 执行控制 | `PTRACE_SYSCALL` | 在每次系统调用进入/退出时停止 |
| 执行控制 | `PTRACE_KILL` | 向被追踪进程发送 `SIGKILL` |
| 事件捕获 | `PTRACE_GETSIGINFO` | 取回导致停止的信号的 `siginfo_t` 信息 |
| 事件捕获 | `PTRACE_GETEVENTMSG` | 取回某些 ptrace 事件的附加消息 |
| 选项 | `PTRACE_SETOPTIONS` | 设置 `PTRACE_O_*` 选项，启用各类事件通知 |

**选项 `PTRACE_O_*`** 通过 `PTRACE_SETOPTIONS` 设置，是一组位标志，可以用按位或组合。本篇涉及的关键选项：

| 选项 | 作用 |
|---|---|
| `PTRACE_O_TRACESYSGOOD` | 当 SIGTRAP 来自系统调用时，把信号编号的第 8 位置位，便于区分系统调用陷入与普通陷入 |
| `PTRACE_O_TRACECLONE` | 每当有线程生成新线程时，内核向该线程发 `SIGTRAP`、向新线程发 `SIGSTOP`，便于捕获线程创建事件 |
| `PTRACE_O_TRACEEXEC` / `PTRACE_EVENT_*` 系列 | 捕获 `exec`、退出、fork 等生命周期事件（本篇用以判别 clone 事件） |

这些选项在 `sdb::process::launch` 与 `sdb::process::attach` 中统一通过 `set_ptrace_options` 设置，例如同时启用 `PTRACE_O_TRACESYSGOOD | PTRACE_O_TRACECLONE`。

## 3.4　waitpid 与停止原因：一次停止到底意味着什么

`ptrace` 让被调试进程停下之后，调试器通过 `waitpid` 得知「某条线程发生了状态变化」：

```cpp
pid_t waitpid(pid_t pid, int *status, int options);
```

`pid` 指定要等待的进程/线程：传子进程 PID 只等该进程；在多线程场景里，`waitpid` 配合选项 `__WALL` 可同时等待进程和线程，传 -1 表示等待任意一个子进程/子线程改变状态。`status` 是输出参数，描述所发生的状态变化，可对其调用 `WIFSIGNALED`、`WIFSTOPPED` 等宏来判读。`options` 可微调等待行为，例如 `WCONTINUED` 用于在 `SIGCONT` 让子进程恢复运行时得到通知。

一次 `waitpid` 返回，意味着 tracee 因为某件事从「运行」变成了「停止/退出/终止」。但 `waitpid` 只告诉你「它停了」以及「信号编号」这类粗粒度信息，几乎无法回答「它到底为什么停」。这正是 `PTRACE_GETSIGINFO` 存在的理由：它提供关于信号的更详细信息，尤其是 `si_code` 字段。

理解停止模型的核心在于：被调试进程被 `ptrace` 暂停，只是「表象」；真正的停止原因可能是命中了软件断点、命中了硬件断点或观察点、收到了某个信号、进入了/退出了系统调用、创建了一个新线程，或者因为某个信号被投递而停下。调试器的主循环每一次从 `waitpid` 醒来，都要先完成「分类」，再决定如何处理、恢复。

## 3.5　停止原因分类表

下表归纳本篇涉及的各类停止原因，以及调试器用以判别它们的依据（字段/宏名保留原文）。这些判别大多落在 `sdb::stop_reason`、`sdb::trap_type` 与 `waitpid` 的 `status` 上。

| 停止原因 | 触发机制 | 判别依据 |
|---|---|---|
| 软件断点命中 | 改写指令插入的 `int3`（`0xcc`）被执行，CPU 产生陷入 | `waitpid` 报告 `SIGTRAP`；`si_code == SI_KERNEL`（x64 上软件断点实际报 `SI_KERNEL`，而非 `TRAP_BRKPT`）；程序计数器回退 1 字节即 `int3` 起点；该地址存在已启用的断点位点 |
| 硬件断点命中 | 调试寄存器 `dr0`–`dr3` 命中地址、`dr7` 配置触发 | `waitpid` 报告 `SIGTRAP`；`si_code == TRAP_HWBKPT`；读 `dr6` 状态寄存器最低 4 位定位命中哪个 `drN`；用 `__builtin_ctz` 找最低置位位得到索引 |
| 观察点命中 | 对 `dr0`–`dr3` 监视地址发生读/写/读写 | 同硬件断点（`dr6` 定位），但命中地址属于观察点而非断点位点；每次触发可重新读取被监视内存以比较值的变化 |
| 单步完成 | `PTRACE_SINGLESTEP` 执行一条指令后 | `si_code == TRAP_TRACE`；或 `trap_type::single_step` |
| 收到信号（signal-delivery-stop） | 进程/线程收到一个应当被投递的信号 | `waitpid` 报告该信号（`WIFSTOPPED` 且 `WSTOPSIG(status)` 为信号）；`si_signo` 给出信号编号，`si_code` 给出来源（如除零、溢出对应 SIGFPE） |
| 系统调用进入/退出 | `PTRACE_SYSCALL` 请求下，每次 syscall 入口与出口各停一次 | 启用 `PTRACE_O_TRACESYSGOOD` 后，信号以 `SIGTRAP \| 0x80` 表达；`syscall_information::entry` 区分进入/退出；内核把系统调用号存于伪寄存器 `orig_rax`，返回值存于 `rax` |
| 线程创建（clone 事件） | 线程 `clone` 出新线程 | `status>>8 == (SIGTRAP \| (PTRACE_EVENT_CLONE << 8))`；`trap_type::clone`；内核同时向新线程发 `SIGSTOP` |
| 线程退出 / 进程退出 | 线程或主线程结束 | `waitpid` 报告退出（`WIFEXITED`）或终止（`WIFSIGNALED`）；主线程（TID == 进程 PID）退出即视为整个进程退出 |

关于 `si_code` 的补充说明（原书 §10）：对 `siginfo_t` 而言，`si_signo` 只指出信号编号（如 SIGFPE），而 `si_code` 才给出信号来源的精细信息（如除零、溢出、无效操作）。理论上对 SIGTRAP，`si_code` 可能取值：

```
SI_KERNEL     Generic trap sent from the kernel
TRAP_BRKPT    Software breakpoint
TRAP_HWBKPT    Hardware breakpoint
TRAP_TRACE    Single step
```

但 Linux 内核在 x64 上实际报出的是与规范不符的值：软件断点报 `SI_KERNEL`，而在系统调用上单步时却报 `TRAP_BRKPT`。有太多重要工具依赖了这个「bug 行为」，以至于现在已经不值得去修复它。因此判别软件断点应当用 `SI_KERNEL` 而非 `TRAP_BRKPT`。

`PTRACE_GETSIGINFO` 返回的 `siginfo_t` 结构如下（原书 §10）：

```cpp
typedef struct {
    int           si_signo;      /* Signal number */
    int           si_code;       /* Signal code */
    pid_t         si_pid;        /* Sending process ID */
    uid_t         si_uid;        /* Real user ID of sending process */
    void         *si_addr;       /* Address of faulting instruction */
    int           si_status;     /* Exit value or signal */
    union sigval si_value;       /* Signal value */
} siginfo_t;
```

其中 `si_signo` 是信号编号，`si_code` 是信号来源代码，`si_addr` 是出错指令地址，`si_pid` / `si_uid` 指出发送进程。调试器据此把一次「SIGTRAP 停止」细分成单步、软件断点、硬件断点、系统调用等具体类型。

## 3.6　signal-delivery-stop 与 group-stop：概念、判别与为何必须分清

被调试进程「停下来」至少有两类截然不同的含义，调试器必须分清：

- **signal-delivery-stop（信号投递停止）**：内核准备把一个信号投递给被调试进程/线程，但因为该进程正被 `ptrace` 追踪，于是在真正投递之前先停下，让 tracer 有机会检查、拦截、改写或放行这个信号。被调试进程「本应收到的那个信号」就是一次 signal-delivery-stop。这类停止由 `waitpid` 报告的真实信号编号标识（`WSTOPSIG(status)` 为对应信号）。

- **group-stop（组停止）**：一个发往进程组（或线程组）的停止类信号（典型如 `SIGSTOP`，或终端产生的 `SIGTSTP`）使整个线程组同时停止。在 `ptrace` 语境下，group-stop 表现为线程因为这类信号而停下，但它未必是「要投递给该线程的一条用户可见信号」——它更像是线程组层面的一次集体暂停。

为什么必须分清二者？因为调试器在全停模式（all-stop）下会**主动**向线程发送 `SIGSTOP` 来暂停它们；如果调试器把「自己发出的 `SIGSTOP`」误判成「应当上报给用户的信号」，就会向用户报告一个本不该报告的 `SIGSTOP`，甚至造成信号的错误排队与重复投递。原书 §18 详细说明了这一陷阱：如果向一个已经因为某个信号而停止的线程再发 `SIGSTOP`，这个 `SIGSTOP` 会被排队，并在该线程恢复时立即发给它，于是调试器会报告一个本不该报告的 `SIGSTOP`。

为区分「调试器自己引发的停止」与「信号投递停止」，实现里引入了一个 `pending_sigstop` 标志（每个线程一份）：

- 当调试器通过 `tgkill(pid_, tid, SIGSTOP)` 主动停一个线程时，记录该线程「有待处理的 `SIGSTOP`」。
- 随后 `waitpid` 回来，若该线程是以 `SIGSTOP` 停止、且此前已记有 `pending_sigstop`，就判定这正是调试器自己发出的那个 `SIGSTOP`，直接吞掉并重启该线程，不当作上报信号。
- 若该线程是以**其它**信号（例如 `SIGTRAP`）停止，则记录该线程「有一个待处理的 `SIGSTOP`」（`pending_sigstop = true`）；下次它再收到 `SIGSTOP` 时，直接重启，当作什么都没发生。

此外，`SIGCONT` 会让被停止的进程组恢复运行，若调试器用 `WCONTINUED` 监听，也可能把「恢复运行」误判为「继续信号」——这是另一处需要留意的判别点。总之：判别一次停止究竟是「信号投递」还是「组/调试器引发的停止」，是多线程调试主循环正确性的前提，不能只看信号编号，必须结合 `si_code`、`status>>8`、以及调试器自身维护的 `pending_sigstop` 状态一起判断。

## 3.7　系统调用停止：PTRACE_SYSCALL 的两次停止

要追踪系统调用，调试器把恢复运行的请求从 `PTRACE_CONT` 换成 `PTRACE_SYSCALL`。启用 `PTRACE_O_TRACESYSGOOD` 选项后，若 SIGTRAP 来自系统调用，信号编号会将其第 8 位置位，于是可用 `signal == (SIGTRAP | 0x80)` 来识别系统调用陷入。

请求 `PTRACE_SYSCALL` 后，被调试进程对**每个**系统调用会停**两次**：一次在入口，一次在出口。这允许 tracer 在系统调用执行前检查它的参数，在退出时检查返回值。

为表达这一点，停止原因里携带一个 `syscall_information`：

```cpp
struct syscall_information {
    std::uint16_t id;
    bool entry;
    union {
        std::array<std::uint64_t, 6> args;
        std::int64_t ret;
    };
};
```

其中 `id` 是系统调用编号（如 `read` 为 0、`write` 为 1），`entry` 区分进入还是退出；入口事件存参数 `args`，出口事件存返回码 `ret`，二者共用一个 union。判别进入/退出的方法是维护一个 `expecting_syscall_exit_` 标志：若已因入口停下、等待出口，则下次系统调用停止即为出口；此时内核把系统调用号存在伪寄存器 `orig_rax`、返回值存在 `rax`。`augment_stop_reason` 在识别到 `SIGTRAP | 0x80` 时，会把 `reason.info` 改回单纯的 `SIGTRAP`，并记 `trap_reason = trap_type::syscall`，以便后续统一处理。

## 3.8　多线程下的停止：全停模式 / 非停止模式、PTRACE_INTERRUPT、线程生命周期事件

**线程在 Linux 上的模型（原书 §18）**：内核把进程与线程都实现为「任务（task）」，二者共享同一调度器抽象。区别仅在于——多个线程可以共享同一个虚拟地址空间、同一组文件描述符、同一组信号处理函数。每个线程拥有独立的 PID，称为线程 ID（TID，thread ID）；属于同一进程的线程共享相同的线程组 ID（TGID，thread group ID），它等于原始进程的 PID。对 ptrace 而言，传入 TID 就能检查和操纵某个具体线程；`PTRACE_GETREGS`、`PTRACE_CONT`、`PTRACE_SINGLESTEP` 等只作用于单个线程——向进程 PID 发 `PTRACE_CONT` 只会继续主线程。

**两种调试模式**：

| 模式 | 行为 | 说明 |
|---|---|---|
| 全停模式（all-stop mode） | 任意一条线程停住，调试器就停住所有线程，再检查/操纵程序状态 | LLDB 始终全停；GDB 默认全停，可切换 non-stop |
| 非停止模式（non-stop mode） | 一条线程停住时，其它线程可继续运行 | Linux 内核默认就允许这种并发；实现非停止模式主要改动调试器处理线程的方式（不要停其它线程、`continue` 只作用于当前线程、不能对运行中的线程读寄存器等） |

本书实现全停模式，因为在其它线程不动、也不修改程序状态时检查行为更为容易。**为什么多线程下必须全停**：只要任意线程可能并发修改程序状态（内存、全局变量），调试器在读取寄存器、回溯调用栈、检查断点时就无法得到一致快照；全停模式通过先停所有线程，再给用户控制权的顺序，消除了这种竞态。

**全停模式的强制实现**：当 `waitpid` 拦截到一个应当上报给用户的信号时，调试器必须先用 `tgkill(pid_, tid, SIGSTOP)` 向除被信号中断的那个线程以外的所有运行中的线程发送 `SIGSTOP`，再用 `waitpid` 等它们全部停下，然后才把控制权交还用户。由于 `kill` 会把信号发给整个进程（可能命中错误线程），必须用 `tgkill`（thread group kill，接受 TGID、TID、信号）精确地发给单条线程。

**PTRACE_INTERRUPT**：在 Linux 内核的 `ptrace` 实现中，`PTRACE_INTERRUPT` 是一个用于「异步地让被追踪线程停止」的请求——即使该线程正在运行、不在任何断点上，tracer 也能用它强制产生一次停止，常用于接管或打断运行中的线程。它属于与架构无关的命令，由 `sys_ptrace` 在安全检查之后分派。

**线程创建事件**：启用 `PTRACE_O_TRACECLONE` 后，每当线程 `clone` 出新线程，内核向该线程发 `SIGTRAP`、向新线程发 `SIGSTOP`。判别条件是 `status>>8 == (SIGTRAP | (PTRACE_EVENT_CLONE << 8))`（原书此处原文写作 `PTRACE_EVENT_EXEC`，应为 `PTRACE_EVENT_CLONE`）。新线程出现时，调试器从 `/proc/<pid>/task` 目录也能拿到当前线程列表——每个线程在其中以其 TID 命名一个子目录，附加时遍历该目录即可填充初始线程集合。

**线程生命周期事件**需要调试器妥善追踪：

- 主线程（TID 等于进程 PID 的那个线程）退出，即视为整个进程退出；
- 非主线程退出，只打印「线程已退出」消息，不终止进程；
- 线程创建，需通知 `sdb::target` 更新其线程数据结构，并在命令行打印提示；
- 已退出的线程要从被追踪线程列表中移除（`cleanup_exited_threads`），且遍历容器与删除应分开进行以免迭代器失效。

处理这些事件时，调试器维护每个线程的 `thread_state`（含 TID、寄存器、最近停止原因、状态）和 `pending_sigstop`，并把「线程创建」「线程退出」通过回调同时告知 `sdb::target` 与命令行驱动程序。

## 3.9　一个完整的调试主循环模型

把上述所有机制串起来，调试器的核心是一个「等待 → 分类 → 处理 → 恢复」的状态机。下列伪代码描述其逻辑骨架（语义来自原书 `wait_on_signal` / `handle_signal` 主循环）：

```text
主循环(wait_on_signal):
    循环:
        tid = waitpid(等待任意线程, &status, __WALL)   // 3.4 等待状态变化
        reason = stop_reason(tid, status)              // 构造初始停止原因

        final = handle_signal(reason, is_main_stop=true)
        // 3.5/3.6 分类并处理：增广 si_code、修正 PC、读寄存器、回溯栈

        if (final 为空):
            resume(tid)                                // 不该上报：重启该线程
            continue                                   // 回到 waitpid

        // 得到一个应当上报给用户的停止
        更新 thread_state[tid].reason / state
        if (reason 是线程退出或进程终止):
            report_thread_lifecycle_event(reason)
            if (tid == 进程PID): 报告进程结束并返回
            else: continue                              // 非主线程退出，继续等待

        stop_running_threads()                         // 3.8 全停：tgkill SIGSTOP 其余线程
        cleanup_exited_threads(tid)                    // 清理已退出的线程
        设置 current_thread = tid, 进程状态 = reason.reason
        return reason                                  // 把停止交还用户/UI

handle_signal(reason, is_main_stop):
    if (reason 是 clone 事件 且 is_main_stop):
        return 空                                      // 重启创建者线程，待会处理新线程的 SIGSTOP
    if (该 tid 尚未被追踪):
        创建 thread_state[tid]，报告线程创建事件
        if (is_main_stop): return 空                    // 重启新线程

    if (该线程有 pending_sigstop 且信号是 SIGSTOP):     // 3.6 区分调试器引发的停止
        清除 pending_sigstop; return 空                 // 吞掉，重启

    read_all_registers(tid)
    augment_stop_reason(reason)                        // 3.5 用 PTRACE_GETSIGINFO 细分类

    if (reason.info == SIGTRAP):
        if (软件断点 且 该地址有启用位点):
            回退 PC 到 int3 起点；若断点命中处理要求重启且 is_main_stop: return 空
        else if (硬件断点/观察点):
            用 dr6 定位；若是观察点则更新被监视值
        else if (系统调用 且 is_main_stop 且 不在捕获策略内):
            return 空                                   // 重启，忽略
    return reason                                      // 上报

stop_running_threads():
    for (每条运行中线程):
        if (无 pending_sigstop): tgkill(pid, tid, SIGSTOP)
        waitpid(tid, &st, 0)
        if (停止信号 != SIGSTOP): 该线程.pending_sigstop = true   // 记一笔待处理
        else if (已有 pending_sigstop): 清除 pending_sigstop      // 正是我们发的
        handle_signal(该线程原因, is_main_stop=false)
```

这个状态机体现了本篇的全部要点：所有控制都从一次 `waitpid` 返回开始；分类依赖 `si_code`、信号编号、`status>>8`、`pending_sigstop` 四类线索；处理阶段可能「无声重启」（内部断点、未捕获的 syscall、调试器自己发的 SIGSTOP），也可能「上报给用户」；恢复阶段在全停模式下必须先停住其它线程、清理退出线程，再把一致的快照交给用户。理解这套模型，是后续实现断点、单步、观察点、信号与多线程追踪的共同基础。
