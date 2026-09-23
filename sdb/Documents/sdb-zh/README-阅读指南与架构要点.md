# 《Building a Debugger》阅读指南：项目架构、设计要点与避坑清单

> 配套《Building-A-Debugger-中文版.md》（全书中译）使用。读完这一份，你应该能在不必重读全书的情况下，随时回忆起 sdb 的骨架和每一章为什么那样写。

---

## 一、30 秒概览

这本书做的事：**用 C++17 在 Linux/x64 上从零写一个能用的原生调试器 `sdb`**——能附加/启动进程、读写寄存器与内存、下软件/硬件断点、设观察点、捕获系统调用、看源码、单步进出跳、打调用栈、读局部变量与全局变量、甚至在目标进程里调用函数（`call foo(1,2)`）。

成品的对外能力（命令行命令，全部由 libsdb 提供实现）：

| 能力 | 命令 | 实现章节 |
|---|---|---|
| 进程控制 | `launch` / `attach` / `continue` | 3、7 |
| 寄存器 | `register read/write` | 5、6 |
| 内存 | `memory read/write` + 十六进制转储 | 8 |
| 反汇编 | `disassemble` | 8 |
| 软/硬断点 | `break` / `hardware break` / `enable|disable|delete` | 7、9 |
| 观察点 | `watch` / `rwatch` / `awatch` | 9 |
| 系统调用捕获 | `catch syscall ...` | 10 |
| 单步 | `step` / `next` / `finish`（源码级） | 14 |
| 调用栈 | `backtrace` / `up` / `down` / `frame` | 16 |
| 变量 | `variable` / 全局变量 | 19、20 |
| 线程 | `thread` / `thread list` | 18 |
| 表达式求值 | `call <expr>` | 21 |

依赖（第 1 章定下的基调）：`CMake` + `vcpkg`，第三方库是 `libedit`（命令行交互）、`Catch2`（测试）、**`Zydis` v4**（反汇编，第 8 章引入）。

---

## 二、工程骨架

```
sdb/
├── CMakeLists.txt          # 顶层：项目、CTest、vcpkg 依赖
├── include/libsdb/         # 公共头文件（对外 API）
├── src/                    # 实现 + src/include（私有头）
├── test/                   # Catch2 测试用例 + 大量手写汇编测试目标
└── tools/sdb.cpp           # 命令行前端
```

libsdb 的头文件即模块清单，读这组文件就等于读这本书的主线：

| 头文件 | 职责 | 章 |
|---|---|---|
| `process.hpp` | **进程/线程句柄与停止循环**（ptrace 的封装） | 3、18 |
| `registers.hpp` / `register_info.hpp` | 寄存器读写抽象（X-宏描述表） | 5、6 |
| `breakpoint_site.hpp` / `breakpoint.hpp` | 软件断点：位点管理 + 用户视角断点 | 7、14 |
| `watchpoint.hpp` | 硬件断点与观察点（调试寄存器） | 9 |
| `stoppoint_collection.hpp` | 断点/观察点的统一编号容器 | 7、9 |
| `elf.hpp` | ELF 解析（头/节/符号/加载偏置） | 11 |
| `target.hpp` | **目标程序**（= 已加载的 ELF 集合 + DWARF + 行表 + 步进逻辑） | 11、14、16 |
| `dwarf.hpp` | DWARF 解析器（DIE 树、行表、CFI、表达式） | 12、13、15、19 |
| `stack.hpp` | 栈回溯（执行 CFI 程序） | 16 |
| `type.hpp` / `types.hpp` | 类型系统与带类型数据的可视化 | 20 |
| `disassembler.hpp` | Zydis 封装 | 8 |
| `pipe.hpp` | 测试用的进程输出重定向 | 4 |
| `error.hpp` | `sdb::error` 统一异常 | 3 |
| `bit.hpp` / `parse.hpp` / `syscalls.hpp` | 位运算、二进制解析、syscall 号表 | 5、10 |

**分层依赖（只能从左往右依赖）：**

```
tools/sdb.cpp（命令行）
        │
        ▼
  target ─────────┬──────── dwarf ──▶ elf
        │         │            │
        │         └──────── stack     │
        │                             │
        └── process ──▶ stoppoint_collection ──▶ breakpoint_site / watchpoint
                    └──▶ registers
```

一句话记住：**`process` 管「活着的进程」，`target` 管「磁盘上的程序」；两者通过在 `target` 里保存的一批 `process` 关联起来。** 这个切分是全书最重要的结构决策——所有需要「把地址翻译成名字」的功能都在 `target`，所有需要「动手改被调试进程」的都在 `process`。

---

## 三、贯穿全书的 4 条主线

### 主线 1：地址空间三元组（最容易卡住的地方）

全书反复在这三种地址之间换算，**弄混就会得到"看起来对但地址差一截"的 bug**：

```
文件偏移 (file_offset)      → 磁盘上 ELF 文件里的字节位置      (sh_offset 附近)
文件地址 (file_addr)        → 链接器假定的虚拟地址              (sh_addr)
虚拟地址 (virt_addr)        → 进程里真正的地址                  = file_addr + load_bias
```

- `load_bias`（加载偏置）= 实际加载地址 − ELF 里假定的地址。对 PIE 可执行文件，它由 **ASLR** 随机化 → 第 7 章要靠 `/proc/<pid>/maps` 或 auxv 拿到它，否则断点下到错地方。
- 第 11 章专门用一小节讲清三者的换算：给定虚拟地址要先用 `PT_LOAD` 段判断落在哪个段，再减掉该段的加载偏置。

> **⚠️ 阅读时特别注意**：第 7 章有一整节 `Determining Where to Set Breakpoints` 就栽在这里。如果你后面发现「断点设在函数上却没命中」，99% 是这一层算错。

### 主线 2：停止 → 分类 → 展示

`sdb` 的主循环是：**恢复进程 → 等信号 → 判断为什么停 → 打印 → 读下一条命令**（第 3、10 章）。

停下来之后要靠这些信息判断原因：

| 现象 | 判据 | 章 |
|---|---|---|
| 命中断点 | 停的位置在某个 site 的 address 上（注意 int3 后 rip 要回退） | 7 |
| 硬件断点/观察点命中 | 读 DR6 的对应位 | 9 |
| 系统调用进出 | 用了 `PTRACE_SYSCALL`，配合 `orig_rax` | 10 |
| 收到某个信号 | `WSTOPSIG` + signal info | 10 |

第 10 章的 **stop reason 构造**（`stop_reason`、`as_user` 打印）是把这几类统一成一个可打印结果的关键。

### 主线 3：`breakpoint` 与 `breakpoint_site` 是两个概念

- **`breakpoint_site`**：一个真实的机器地址，以及被 `int3`(0xCC) 覆盖前保存的原字节、启用/禁用状态。纯粹 low-level。
- **`breakpoint`**：用户视角的一条断点请求（按地址 / 按行 / 按函数名），**可能展开成多个 site**。

为什么要两个？因为：
1. 函数内联 → 一个源码行可能对应多个机器地址（第 14 章）；
2. 同一函数名在不同共享库里都有定义（第 17 章）；
3. 多个用户可以同时在同一个地址下断点 → site 需要引用计数/共享。

第 14 章引入了 `address_breakpoint` / `line_breakpoint` / `function_breakpoint` 三个子类，本质就是「不同展开策略」。

> **⚠️ 阅读时特别注意**：本章很容易被「为什么要多一层」绕住。先记住「site = 真实地址，breakpoint = 用户请求」，再看 code 会顺很多。

### 主线 4：源码级的每一步都靠 DWARF

```
源码 ⇄ 机器码：行表 (.debug_line)       —— 第 13 章
变量 ⇄ 内存：  DIE 树 + 位置描述(DWARF 表达式) —— 第 12、19 章
栈帧 ⇄ CFA：  调用帧信息 (.eh_frame/.debug_frame) —— 第 15、16 章
类型：        DWARF 类型 DIE             —— 第 20 章
```

DWARF 的这三块信息各自独立但又必须配合使用：**先查 DIE 拿到变量的 `DW_AT_location` 和 `DW_AT_type`，再用行表把它落到源码行，用 CFI 拿到正确栈帧的寄存器值去求值。** 少了任何一块，`print x` 都做不出来。

---

## 四、逐章速查（一句话 + 关键设计 + 坑）

| 章 | 主题 | 关键设计 | 坑 / 注意点 |
|---|---|---|---|
| 1 | 项目搭建 | CMake target 用命名空间的 alias（`sdb::libsdb`）；vcpkg + `pkg_check_modules` | Visual Studio/CMake GUI 用户需自己在 `-DCMAKE_TOOLCHAIN_FILE` 里带 vcpkg；改工具链要清 `CMakeCache.txt` |
| 2 | 编译与体系结构 | 铺垫概念：编译流程、调试信息、用户态/内核态、虚拟内存、寄存器/编码/字节序/栈帧 | 概念章，但第 5、6 章的寄存器表对不上时要回来查调用约定 |
| 3 | 附加到进程 | `fork`+`exec`/`PTRACE_ATTACH` → `waitpid`；libedit 做交互；重构成 `process` 类并用 RAII 管理 | **`ptrace` 权限**：现代 Ubuntu/Debian 要 `echo 0 > /proc/sys/kernel/yama/ptrace_scope` 或给二进制 `setcap CAP_SYS_PTRACE` |
| 4 | 管道 / procfs / 自动化测试 | 用 pipe 捕获被调试进程 stdout；用 `/proc/<pid>/...` 只读访问状态 | **缓冲**：被调试进程 stdout 到管道是块缓冲的，测试要 `fflush`/`setvbuf` 行缓冲，否则"输出永远读不到" |
| 5 | 寄存器 | **X-宏**一次性生成寄存器描述符表；区分 GPR / SSE(AVX 的 xsave 布局) / x87(st_space) | FPR 布局依赖 CPU 的 XSAVE 状态常量（`g_user_fpregs_offset` 等），换机器可能要重算 |
| 6 | 用汇编测试寄存器 | 手写 x64 汇编目标程序，避免编译器优化干扰 | 注意 Intel vs AT&T 语法；`printf` 前要对齐栈（SysV ABI 要求调用前 16 字节对齐） |
| 7 | 软件断点 | `0xCC` 覆写内存保存原字节；site 管理；**continue 时先禁用→单步→恢复→再继续** | 命中 int3 后 `rip` 停在 int3 之后，必须回退；PIE/ASLR 需要 load bias；命中后要处理"重新单步到断点所在指令" |
| 8 | 内存与反汇编 | `process_vm_readv/writev` 读写；Zydis 反汇编 | 用户看到的地址要先按 load bias 做换算再下发给内存层；`--snip--` 是书里的代码接续标记，不是真实语法 |
| 9 | 硬件断点与观察点 | DR0–DR3 存地址，DR7 控制（L/G + R/W + LEN 位） | **只有 4 个槽位**且必须按 1/2/4/8 字节对齐（8 字节观察点要 8 字节对齐）；换线程要重新写调试寄存器；观察点是在访问**之后**才陷入，报告时指令已执行完 |
| 10 | 信号与系统调用 | `PTRACE_SYSCALL`；syscall 号表用 `unistd_64.h` 生成；stop reason 统一模型 | 要区分 signal-delivery-stop 与 group-stop；`SIGCONT` 会让人误判成"继续"；sed 抽取 syscall 表的命令是平台相关的 |
| 11 | 目标文件 | ELF 头/节头/符号表解析；**三种地址换算**；引入 `target` 类型 | auxv（`AT_PHDR`、`AT_ENTRY`）是拿段表的入口；`.symtab` 会被 strip，`.dynsym` 才有部分符号 |
| 12 | 调试信息 | DWARF 二进制布局：abbrev 表 → CU header → DIE 树；cursor + form skipping | ULEB/SLEB128 变长整数容易实现错；原书代码有 `DW_CHLIDREN_yes` 拼写笔误（应为 `DW_CHILDREN_yes`） |
| 13 | 行表 | 抽象机执行行表程序；特殊操作码的算式、`end_sequence` | 序列结束时不要漏了最后一行；早期 GCC 输出的是 DWARF 3 格式行表，需要兼容处理 |
| 14 | 源码级断点与单步 | 内联约束下的位点展开；step in/over/out 三种策略 | **step out 依赖第 16 章的栈回溯**（书里先给了一版基于 `rbp` 的临时实现，后面才替换）；step over 要处理递归/信号中断 |
| 15 | 调用帧信息 | CIE/FDE 结构；`.eh_frame_hdr` 二分查找表 | `augmentation` 数据的长度与编码字段（`DW_EH_PE_*`）极易弄错；`.eh_frame` 与 `.debug_frame` 差异 |
| 16 | 栈回溯 | 执行 CFI 指令得到每帧的寄存器规则表，再逐帧求值 | **经典陷阱**：上一帧的返回地址指向 `call` 之后那条指令，查 FDE 时要 `-1`；最外层帧要有终止条件；signal trampoline 帧特殊处理 |
| 17 | 共享库 | `_dl_debug_state` 下断点 → 读 `r_debug` → 遍历 `link_map` | 每增删一个库要重新解析 ELF 并重建符号索引；RT_ADD/RT_DELETE 状态机要正确处理 |
| 18 | 多线程 | `PTRACE_O_TRACECLONE`；all-stop 模型；线程启停/清理/生命周期事件 | **group-stop vs signal-stop 的区分**是最容易写错的地方；测试多线程必然有竞态，需要同步点；`PTRACE_INTERRUPT` 异步性 |
| 19 | DWARF 表达式 | 栈式虚拟机求值；位置描述/位置列表；给栈回溯器补上 expression 规则 | `DW_OP_breg`/`fbreg` 依赖当前帧的寄存器值顺序；`DW_OP_piece` / `DW_OP_bit_piece` 的分片拼装顺序容易搞反；求值依赖当前帧已恢复好的寄存器值 |
| 20 | 变量与类型 | 类型 DIE → 统一的 `type`；按类型可视化（含位域、成员指针、指针解引用） | 位域的 bit offset 编码方向（大端/小端位数叠加不同）；`volatile`/`const` 要剥掉 |
| 21 | 表达式求值 | SysV ABI 参数分类（**eightbyte → INTEGER/SSE/MEMORY**）、传参、返回值；inferior call | 返回值 MEMORY 类要走隐藏指针（`rdi`）；NTFPOC 判断与构造/析构识别；调用前必须保存/恢复全部寄存器；要用一个含 `int3` 的跳板页伪造返回地址 |
| 22 | 高级话题 | 远程调试、GDB/MI、DAP、TLS、时光回溯调试、follow-fork、non-stop | 全是导览，没有代码；适合作为后续扩展路线图读 |

---

## 五、动手做这个项目时的 8 条硬提示

1. **跟着书的分支走**：作者每章一个分支（`github.com/TartanLlama/sdb`）。你的代码编译不过时，先 checkout 对应分支做 diff，比读译文快。
2. **不要跳过第 4 章的自动化测试**。后面每一章都依赖 Catch2 + 管道 + 手写汇编目标的测试脚手架，跳过会在第 7 章（breakpoint 测试）开始雪崩。
3. **汇编是关键武器**：第 6 章要求你手写 `.S` 测试目标。这是这套学习路线的精髓——因为 C 编译器会帮你优化掉想测的东西。
4. **DWARF 不是一个整体**：`.debug_info` / `.debug_abbrev` / `.debug_line` / `.debug_str` / `.eh_frame` 分三章讲，各自是一个独立的 mini-parser。第 12 章是瓶颈，务必写单元测试（书里第 12 章末就有）。
5. **测试要关掉 ASLR**：第 7 章用 `personality(ADDR_NO_RANDOMIZE)` 或 setarch 固定地址，否则手写汇编目标的地址会漂移；这生产出了大量"时灵时不灵"的 bug。
6. **先让「贫血版」跑通再打磨**：第 14 章先用 `rbp` 实现 step out，第 16 章才换成 CFI。这是作者刻意的教学顺序，你也应该照做。
7. **`sdb::error` 要到处抛**：信号/系统调用失败的地方统一抛异常、统一在 `main` 里兜住，能让后面几十处的错误处理简单三个数量级。
8. **目标程序一定要用 `clang++ -g -O0` 编译**：等你的断点/单步/变量全绿之后，再逐档提高优化级别；`-O2` 会引入内联，会一次性触发第 14 章论及的几乎所有问题。

---

## 六、译者汇总：原书疑似勘误（读书时留意）

翻译过程中各位译者报告的原书（第一版第一次印刷）疑似笔误，**照书打代码会编译不过或行为异常**：

| 位置 | 问题 | 处理建议 |
|---|---|---|
| 第 4 章 测试目标 CMake | 写作 `sdb/test/target/CMakeLists.txt` | 按你的实际目录选择 `test/target/` |
| 第 7 章 二进制示意图 | 有些字节写成 7 位（如 `0001111`） | 按 8 位理解即可 |
| 第 7 章 断点示例地址 | PIE 环境下地址每次运行都不同 | 测试务必锁 ASLR |
| 第 12 章 示例代码 | `DW_CHLIDREN_yes` 拼写错误 | 应为 `DW_CHILDREN_yes` |
| 第 16 章 CFI | `DW_CFA_def_cfa_offset_sf` 被误写为 `DW_CFA_def_cfa_offset` | 按语义纠正 |
| 第 16 章 `stack_frame` | 源码给 `bool inlined;` 未给初值 | 写 `bool inlined = false;` |
| 第 18 章 多线程 | 正文写 `PTRACE_EVENT_EXEC` 而代码是 `PTRACE_EVENT_CLONE` 场景 | 以 clone/trace-clone 为准 |
| 第 20 章 名字查找 | `(tag == DW_TAG_variable or tag == DW_TAG_formal_parameter and ...)` 缺括号 | 按意图补括号（隐式运算符优先级易错） |
| 第 21 章 示例会话 | `bigg 5 6 7` 为笔误 | 应为函数名 `big` |
| 目录页 | 小节名 `Identifiying` 拼写错误 | — |

> 中译本在译文里保留了原文写法，并在这些位置加了「译者注」。看到译者注请停下来核对。

---

## 七、中译本文件清单

| 文件 | 内容 |
|---|---|
| `README-阅读指南与架构要点.md` | 本文件 |
| `Building-A-Debugger-中文版.md` / `.html` / `.pdf` | 全书合并版（含前言、目录、引言、术语表、22 章、附录） |
| `00-术语对照表.md` | 中英术语基准 + 翻译原则 + 易犯机翻错误清单 |
| `00-前言.md` | 版权页、作者简介、**中文版全书详细目录（带原书页码）** |
| `00-引言.md` | 引言：什么是调试器、要做什么、22 章章节地图、目标平台 |
| `ch01 … ch22-*.md` | 各章全文译文 |
| `附录-自测题答案.md` | 第 2–21 章 Check Your Knowledge 答案 |

翻译口径：**代码、命令、寄存器名、ELF/DWARF 常量、文件路径一律保留原文**；术语全书统一，以术语表为准；译文参照原书排版（标题层级、图注、代码块、`--snip--` 续接标记、❶❷❸ 行文锚点都保留）。
