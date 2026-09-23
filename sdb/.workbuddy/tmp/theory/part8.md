> 本篇内容摘自原书第 13、15、16、19 章（中译本 `ch13-行表.md`、`ch15-调用帧信息.md`、`ch16-栈回溯.md`、`ch19-DWARF表达式.md`）。

# 第八篇　DWARF 调试信息（下）：行表、调用帧信息与表达式

本篇集中讨论 DWARF 里三个彼此独立、却都服务于「把机器世界映射回源世界、并能在机器世界里安全往返于栈帧之间」的机制：

- **行表（line table）**：机器指令地址 ↔ 源文件：行号 的双向映射。
- **调用帧信息（call frame information，CFI）**：以规范帧地址（canonical frame address，CFA）为锚点，描述如何从一个栈帧回溯到它的调用者。
- **DWARF 表达式（DWARF expression）**：一套栈式虚拟机的指令，用来描述一个变量「值在哪里、是什么」。

三者都遵循同一设计哲学——因为体量巨大，DWARF 不存表格，而是存一段**针对该目的专门设计的、二进制编码的、由抽象机解释的程序**（行表程序、CFI 程序、表达式字节流）。调试器要做的事，就是建模各自的抽象机、解释各自的指令。

---

## 8.1 行表解决什么问题

被调试进程（inferior）实际执行的是机器指令；调试者阅读的是源代码。要让两者对得上，调试器必须能回答两类查询：

1. **正向（地址 → 源码）**：给定当前程序计数器（PC）的值，告诉我它对应哪个源文件的哪一行、哪一列——这样断点命中、单步停下来时，才能把光标摆到正确的源码位置。
2. **反向（源码 → 地址）**：给定「`foo.cpp` 第 42 行」，告诉我应该在哪些机器地址上放置断点——一行源码可能对应多条机器指令，也可能因为内联、宏展开等对应多段不连续的地址。

行表编码的就是这个映射：每一行（矩阵行）记录一条机器指令的起始地址，以及它所属的源文件、行号、列号，外加若干标记（是否一条新语句、是否函数序言结束、等等）。

被编码的信息本身并不复杂，问题在于**体量**。把 sdb 自己的行表 dump 成文本约 2MB；Clang 调试构建的行表可高达 640MB。原样存表不可行，于是 DWARF 把「地址↔源码」的映射压缩成一段二进制程序，放在 `.debug_line` 节里。这段程序由两大部分定义：

- 一个**抽象机（abstract machine）**：描述程序运行所依赖的状态（寄存器），解析器必须在自己内部建模它；
- 一门**语言及其编码**：解析器通过解释它来操纵抽象机，从而「吐出」行表的每一行。

（原书 ch13 §行表的内容、§解释行表程序）

行表「机器地址 ↔ 源文件+行号」的映射，从 `dwarfdump` 文本视角看非常直白：

```text
0x0003386c [   64, 5] NS uri: "/usr/include/c++/11/bits/exception.h"
0x00033878 [   64,34] NS
0x00033886 [   64,36] NS
```

第一列是映射所对应的机器指令地址；方括号内是源代码的行号与列号；`NS` 标记该条目代表源代码中一条新语句的开始；`uri` 标记这段代码所属的文件。被编码的信息本身不复杂，真正的难点在于体量——正因如此 DWARF 才把它压成一段领域特定语言（行表程序）而非一张明表。

---

## 8.2 行表程序头字段表

每个编译单元（compile unit）对应的行表程序以一个**程序头（program header）**开始，头里放的是关于整张表的元数据，让生产者能够声明表的尺寸、版本，并调整编码方式以最小化内存占用。行表程序头由 12 个字段组成：

| 字段 | 类型 | 说明 |
|---|---|---|
| `unit_length` | uint32_t | 本行号信息的字节大小，**不含** `unit_length` 字段自身。 |
| `version` | uint16_t | 行号信息的版本。DWARF 4 此值为 4。 |
| `header_length` | uint32_t | 从 `header_length` 字段末尾到行表程序开始之间的字节数。 |
| `minimum_instruction_length` | uint8_t | 最小机器指令的字节大小。x64 上为 1。 |
| `maximum_operations_per_instruction` | uint8_t | 一条指令中可编码的最大操作（operation）数。非超长指令字（VLIW）架构恒为 1；x64 不是 VLIW，恒为 1。 |
| `default_is_stmt` | uint8_t | 矩阵中的行是否默认被解释为「源代码语句的开始」。生产者对未优化的代码（大多数指令都按源码语句顺序排列）常设为真，以节省空间。 |
| `line_base` | int8_t | 特殊操作码（special opcode）能给 `line` 寄存器增加的**最小值**。 |
| `line_range` | uint8_t | 特殊操作码能给 `line` 寄存器增加的**值范围**（列数）。 |
| `opcode_base` | uint8_t | 分配给第一个特殊操作码的数字。 |
| `standard_opcode_lengths` | 一组 uint8_t | 每个标准操作码（standard opcode）所带操作数的个数。第 i 个元素对应第 i 个标准操作码，让生产者能把「额外使用的标准操作码」告知消费者。 |
| `include_directories` | 一串以 null 结尾的字符串 | 搜索被包含文件所用的路径。每个条目要么是绝对路径，要么是相对于编译目录（由根编译单元 DIE 的 `DW_AT_comp_dir` 指定）的路径。序列以一个单独的 null 字节结束。 |
| `file_names` | 一串文件条目 | 本次编译涉及的源文件。每个条目含：一个以 null 结尾的文件名字符串；一个 ULEB128 给出该路径所相对的目录（0 表示编译目录，大于 0 表示 `include_directories` 中的索引，从 1 开始编号）；一个 ULEB128 文件最后修改时间；一个 ULEB128 文件字节大小。一个单独的 null 字节结束序列。 |

头里的 `opcode_base` 尤其关键：标准操作码从 1 开始编号，DWARF 4 共 12 个标准操作码，因此 `opcode_base` 最大为 13。其余从 `opcode_base` 到 255（uint8_t 上限）留给特殊操作码。生产者可以故意少用一个或几个标准操作码，把 `opcode_base` 压低，从而把更多编码空间让给特殊操作码——这是一个「用更少的特殊操作码编码空间换更小的行表体积」的权衡。

`standard_opcode_lengths` 则让生产者哪怕不按标准全集使用标准操作码，消费者也能正确跳过每个标准操作码的操作数。DWARF 4 期望的 12 个标准操作码长度依次为 `0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1`。

（原书 ch13 §行表程序头）

---

## 8.3 抽象机：状态寄存器清单与推进规则

行表抽象机持有「一行行表条目所需的全部状态」。规范将这些字段称为**寄存器（register）**，以类比 CPU 寄存器——行表程序的指令就是去操纵这些寄存器。注意寄存器未必始终持有完整的一行信息：把寄存器置入正确的状态可能需要多条指令，只有在执行到某些特定指令（如 `DW_LNS_copy`、`DW_LNE_end_sequence`、特殊操作码）时，才会「发出（emit）」一行矩阵行。

| 寄存器 | 说明 | 初始值 |
|---|---|---|
| `address` | 程序计数器值，标记正在提供映射的机器指令的起始位置。 | 0 |
| `op_index` | VLIW 指令内部操作的索引。非 VLIW 架构恒为 0。 | 0 |
| `file` | 被映射地址对应代码的源文件；表示为头里 `file_names` 字段的一个索引。 | 1 |
| `line` | 源代码行号。从 1 开始编号；0 表示不映射到任何源代码行的指令。 | 1 |
| `column` | 源行内的列号。从 1 开始编号。 | 0 |
| `is_stmt` | 此指令是否标记一条语句的开始（从而是断点的推荐位置）。初始值由头的 `default_is_stmt` 决定。 | 由 `default_is_stmt` 决定 |
| `basic_block` | 是否标记一个基本块（一段无分支的指令序列）的开始。 | false |
| `end_sequence` | 此条目是否特殊，标记「一段指令序列紧后面的那个字节」。 | false |
| `prologue_end` | 是否标记函数序言（prologue）结束，用于函数入口断点。 | false |
| `epilogue_begin` | 是否标记函数尾声（epilogue）开始，用于函数退出断点。 | false |
| `isa` | 此指令所用指令集，由 ABI 定义。假定 x64 时可忽略。 | 0 |
| `discriminator` | 一个标识符，向性能剖析器说明某条指令属于哪个基本块。调试器无需处理。 | 0 |

**推进规则（interpretation rules）的核心直觉**：指令逐条执行，每条指令修改上表中的若干寄存器，但不一定发出行。只有少数「发出指令」会把当前寄存器快照成一行矩阵行，并做若干重置：

- `DW_LNS_copy`：发出一行，`discriminator` 归 0，`basic_block` / `prologue_end` / `epilogue_begin` 归 false。
- `DW_LNE_end_sequence`：把 `end_sequence` 设为 true，发出一行，然后**整个寄存器集重置回默认值**（仅 `is_stmt` 依头的 `default_is_stmt` 重设）。每个行表程序都以它结束。
- **特殊操作码**：同时推进 `address` 与 `line`、重置若干标志、并发出一行（详见 8.4）。

之所以需要「发出才成行」，是因为同一源码位置往往由多条连续机器指令实现，它们共享同样的文件/行/列，仅 `address` 在变。把共同状态留在寄存器里、只在地址前进后一次性「吐」出多行，正是行表能被压得这么小的原因。

（原书 ch13 §抽象机）

---

## 8.4 操作码三类：特殊操作码算式、标准操作码表、扩展操作码表

行表程序头之后是一串指令。每条指令必属以下三类之一：

- **标准操作码（standard opcode）**：一个 uint8_t 操作码，命名一个操作（如 `DW_LNS_advance_line` 把当前行按给定量推进）。编号在 1 到 `opcode_base − 1` 之间。每个标准操作码带多少个、什么类型的操作数，由 `standard_opcode_lengths` 给出。
- **扩展操作码（extended opcode）**：用于编码更复杂、出现频率低的指令。以一个 null 字节（0）开始，后跟一个 ULEB128 给出指令长度，再跟一个 uint8_t 给出扩展操作码本身，最后是操作数。
- **特殊操作码（special opcode）**：在一个 uint8_t 内**同时推进当前地址与当前行，并发出一行矩阵行**，全程不带任何操作数。这是行表体积优化的核心。

### 8.4.1 特殊操作码算式

**为什么需要它**：对未优化代码，矩阵中相邻的每一行通常和上一项非常相似——地址前进一点、行号浮动几行（也可能倒退，例如 `if` 条件被拆散在多行）。特殊操作码就是为这种「小幅调整 + 发出一行」的高频情形而生的，只占一个字节。

**它如何编码「调整多少」**：生产者先选定一个可由特殊操作码表达的行调整范围（例如 −3 到 +3），由此构造一张表——行是地址前进量、列是行前进量，每个单元格递增编号，从 `opcode_base` 一直编到 255。表中行数 = `line_range`，列索引从 `line_base` 起算。例如 `line_base = −3`、`line_range = 7` 时，特殊操作码 13 表示「地址 +0、行 −3」，特殊操作码 106 表示「地址 +13、行 −1」。

**解释器求值的算式**（每个特殊操作码做如下事情）：

1. 令 `adjusted_opcode = opcode − opcode_base`。
2. 把 `adjusted_opcode / line_range` 加到 `address` 寄存器。
3. 把 `line_base + (adjusted_opcode % line_range)` 加到 `line` 寄存器。
4. 用抽象机寄存器的当前值发出一行矩阵行。
5. 把 `basic_block` 设为 false、`prologue_end` 设为 false、`epilogue_begin` 设为 false、`discriminator` 设为 0。

作为对照，标准操作码 `DW_LNS_const_add_pc` 会让 `address` 前进「与特殊操作码 255 相同」的量，即 `(255 − opcode_base) / line_range`——相当于「什么行都不动、只把地址推进到本编码方案能达到的最大步长」，常用于填补大跳跃。

### 8.4.2 标准操作码清单（`DW_LNS_*`）

| 操作码 | 操作数 | 含义 |
|---|---|---|
| `DW_LNS_copy` | 无 | 用抽象机寄存器当前值发出一行矩阵行，然后把 `discriminator` 归 0，`basic_block` / `prologue_end` / `epilogue_begin` 归 false。唯一会发出行的标准操作码。 |
| `DW_LNS_advance_pc` | ULEB128 | 把操作数加到 `address` 寄存器。 |
| `DW_LNS_advance_line` | SLEB128 | 把操作数加到 `line` 寄存器。 |
| `DW_LNS_set_file` | ULEB128 | 把操作数存入 `file` 寄存器（文件索引）。 |
| `DW_LNS_set_column` | ULEB128 | 把操作数存入 `column` 寄存器。 |
| `DW_LNS_negate_stmt` | 无 | 把 `is_stmt` 寄存器取反。 |
| `DW_LNS_set_basic_block` | 无 | 把 `basic_block` 寄存器设为 true。 |
| `DW_LNS_const_add_pc` | 无 | 把 `address` 前进 `(255 − opcode_base) / line_range`。 |
| `DW_LNS_fixed_advance_pc` | uint16_t | 把操作数加到 `address`。唯一接受定长操作数的标准操作码，用于不支持 LEB128 的汇编器。 |
| `DW_LNS_set_prologue_end` | 无 | 把 `prologue_end` 寄存器设为 true。 |
| `DW_LNS_set_epilogue_begin` | 无 | 把 `epilogue_begin` 寄存器设为 true。 |
| `DW_LNS_set_isa` | ULEB128 | 把操作数存入 `isa` 寄存器。 |

### 8.4.3 扩展操作码清单（`DW_LNE_*`）

| 操作码 | 操作数 | 含义 |
|---|---|---|
| `DW_LNE_end_sequence` | 无 | 把 `end_sequence` 设为 true，用寄存器当前值发出一行，然后把寄存器重置为默认值。每个行表程序都以它结束。 |
| `DW_LNE_set_address` | uint64_t | 把操作数存入 `address` 寄存器。 |
| `DW_LNE_define_file` | 一个文件条目 | 向头的 `file_names` 字段追加一个文件条目（格式同 `file_names` 头字段），作为另一种编码本次编译所用文件集合的方式。 |
| `DW_LNE_set_discriminator` | ULEB128 | 把操作数存入 `discriminator` 寄存器。 |

（原书 ch13 §行表程序的指令、§标准操作码、§扩展操作码、§特殊操作码）

---

## 8.5 序列与检索语义

**序列（sequence）**：`end_sequence` 为 true 的条目是特殊条目——它标记「一段指令序列紧后面的那个字节」（即该序列的末尾之后），而不是序列中真正可执行的指令。因此，真正的行表条目是居于两个 `end_sequence` 标记之间的那些；检索时应当跳过 `end_sequence` 为真者。

**按地址检索（`get_entry_by_address`）**：不能简单地找「地址等于给定值」的条目，因为给定地址可能落在两条已发出行之间。正确做法是寻找「**前一个条目的地址 ≤ 给定地址，且其直接后继条目地址 > 给定地址**」的那个前驱条目，并且该前驱**不能是 `end_sequence`**。该条目即覆盖目标地址的行表行。

**按行号检索（`get_entries_by_line`）**：单独一行源码可能对应多个行表条目（例如 `pet_cat(get_cat("Marshmallow"));` 这种嵌套调用表达式）。因此返回的是一个迭代器向量。为交互友好，既要支持绝对路径精确相等，也要支持相对路径作为条目路径的后缀匹配（这样 `find_treats.cpp:42` 与 `/home/x/find_treats.cpp:42` 都能命中）。

这两类查找正是第 14 章「源码级单步」与「源码行断点」的底层支撑：单步需要从 PC 反查行表以判断是否越过函数序言；断点需要从文件：行正查到所有应下断的机器地址。

（原书 ch13 §按行号或文件地址检索行表条目）

---

## 8.6 为什么需要 CFI：帧指针的局限

考虑一个简单程序：

```cpp
void say_hello() { puts("Hello"); puts("My name is Marshmallow"); }
void say_hello_twice() { say_hello(); say_hello(); }
int main() { say_hello_twice(); say_hello(); }
```

在 `say_hello` 上反复命中后，调试器能生成多份调用栈回溯（backtrace），每行是一个栈帧（stack frame），前缀的十六进制值即该帧的程序计数器：

```text
*[0]: 0x...5151 say_hello
 [1]: 0x...517a say_hello_twice
 [2]: 0x...518f main
```

前两份回溯的差别只在于 `say_hello_twice` 里 PC 不同——因为它内部有两条 `call say_hello` 指令，PC 分别落在第一条或第二条 `call` 上。

要从任一栈帧走到它的调用者，仅靠传统的**帧指针链（`rbp` → 上一层 `rbp`）**并不可靠：在不保存帧指针的优化构建（如 `-fomit-frame-pointer`）下，`rbp` 可能被挪作通用寄存器；叶子函数、手写的汇编、或某些调用约定也可能不建立标准帧指针链。调试器不能假设「`rbp` 指向调用者的帧」永远成立。

DWARF 因此改用**调用帧信息（CFI）**：它本质上定义一张巨大的表，每一行列出一个 PC 值，以及「从那个地址开始、到下一行 PC（或函数末尾）为止的指令」所适用的规则。这些规则编码两件事：

- 当前栈帧起始处的 **CFA**——一个用作所有计算的「基础地址」的特定位置；
- 一组**寄存器规则**，描述「如果当前函数立即返回到其调用者，各寄存器应当恢复到的值」。

由于整表巨大，目标文件同样把它编码成一段空间利用率很高的二进制程序（CFI 程序），交由解析器运行——就像行表程序那样。利用「导致当前函数的那条 `call` 指令的地址」，解析器可重复应用同一逻辑逐帧回溯，直到抵达程序起点（实战中通常是工具链提供的 `_start`）。

需要特别注意：CFI **体系结构相关**。DWARF 规范说 CIE/FDE 应放在 `.debug_frame` 节，但面向 Linux 与 SysV ABI 的编译器往往让该节为空，转而把一种「相似但略有不兼容」的 EH 格式放进 `.eh_frame` 节（由 SysV ABI 规定、LSB 扩展）。更麻烦的是，较新的编译器可能输出基于较新 DWARF 版本的 EH 格式，且它输出的 CFI 版本与 `.eh_frame` 之外的 DWARF 版本并不绑定（例如 GCC 可能输出 DWARF 4 调试信息，却用基于 DWARF 2 的 EH 格式）。因此须支持基于 DWARF 2/3/4 的 CFI。

（原书 ch15 §一个调用栈回溯的例子、§DWARF 调用帧信息）

---

## 8.7 CIE 字段表与 FDE 字段表

许多 FDE 含有相同的公共部分（例如都把返回地址放在距 CFA 相同偏移处）。为避免重复，CFI 把这些公共部分放进**公共信息项（common information entry，CIE）**；多个 FDE 可链接到同一个 CIE。CIE 与 FDE 各编码一串 CFI 指令，描述如何算出 8.6 提到的那张表。

### 8.7.1 公共信息项（CIE）字段表

EH 格式中，CIE 由下列字段组成：

| 字段 | 类型 | 说明 |
|---|---|---|
| `length` | uint32_t | 本 CIE 的字节大小，不含 `length` 字段自身。 |
| `CIE_id` | uint32_t | 区分 CIE 与 FDE。DWARF 标准规定 CIE 为 `0xffffffff`，EH 格式规定为 `0`。 |
| `version` | uint8_t | 本 CIE 所描述的 CFI 版本。基于 DWARF 2 为 1，DWARF 3 为 3，DWARF 4 为 4。 |
| `augmentation_string` | 以 null 结尾的字符串 | ABI 相关的增强数据（augmentation）。具体选项见下方说明符表。 |
| `address_size` | uint8_t | 目标机器上地址的字节大小。x64 上为 8。仅 DWARF 4 及更高版本 CIE 含此字段。 |
| `segment_size` | uint8_t | 段选择子（segment selector）的字节大小。x64 上为 0。仅 DWARF 4 及更高版本含此字段。 |
| `code_alignment_factor` | ULEB128 | 调整某些 CFI 指令（如 `DW_CFA_advance_loc`）的行为。 |
| `data_alignment_factor` | SLEB128 | 调整某些 CFI 指令（如 `DW_CFA_offset`）的行为。 |
| `return_address_register` | DWARF 2 为 uint8_t，否则 ULEB128 | 存放返回地址的寄存器的 DWARF 寄存器编号。x64 上为寄存器 16（专为返回地址编造的编号），实践中赋给 `rip`，使恢复 `rip` 就像函数返回一样。 |
| `augmentation_data` | uint8_t 数组 | `augmentation_string` 所描述的增强数据。仅 EH 格式有，DWARF 无。 |
| `initial_instructions` | uint8_t 数组 | 一串 CFI 指令，指定如何回溯栈，被前置到所有链接到本 CIE 的 FDE 之前。 |

**增强字符串（augmentation string）说明符**：

| 说明符 | 含义 |
|---|---|
| `z` | 存在一个 ULEB128，给出增强数据的大小（不含该 ULEB128 自身）。若有增强数据，必须是第一个条目。 |
| `L` | 存在一个字节，给出指向异常处理所用的语言特定数据区（LSDA）指针的编码。本调试器不用。 |
| `R` | 存在一个字节，给出所链接 FDE 的 FDE 代码指针的编码。 |
| `P` | 存在一个字节给出某指针的编码，后跟该编码后的指针本身，指向 personality 函数。本调试器不用。 |

指针编码字节由「整数类型（第 0–2 位）」「符号性（第 3 位）」「相对性（其余位）」按位或组合：

| 值 | 含义 |
|---|---|
| `0x0` | 以指针大小整数存储（x64 为 8 字节）。对应 `DW_EH_PE_absptr`。 |
| `0x1` | 以 LEB128 存储。 |
| `0x2` | 以 2 字节整数存储。对应 `DW_EH_PE_udata2`。 |
| `0x3` | 以 4 字节整数存储。对应 `DW_EH_PE_udata4`。 |
| `0x4` | 以 8 字节整数存储。对应 `DW_EH_PE_udata8`。 |
| `0x8` | 带符号。 |
| `0x10` | （PC 相对）相对于当前解析器位置（非 SysV ABI/LSB 规定的当前 PC）。 |
| `0x20` | （`.text` 相对）相对于 `.text` 节起始。GCC 不为 x64 生成此编码，但仍实现之。 |
| `0x30` | （数据节相对）最棘手，完全依赖体系结构且几乎无文档；在 `.eh_frame_hdr` 中时相对该节起始，否则（x64）相对 0。 |
| `0x40` | （函数相对）相对于回溯信息所适用函数的起始。 |
| `0x50` | （对齐的绝对地址）指针被填充到字大小边界。x64 从不使用。 |
| `0x80` | （间接）该值给出一个内存地址，其中存放实际要用的指针值。x64 上仅用于 personality 例程指针。 |

> 注：间接编码（0x80）并非来自 DWARF 标准、SysV ABI 或 LSB，而是 GCC 的未文档化扩展，因 GCC 普及而全生态依赖。

### 8.7.2 帧描述项（FDE）字段表

与 CIE 相比，FDE 只有 6 个字段：

| 字段 | 类型 | 说明 |
|---|---|---|
| `length` | uint32_t | 本 FDE 的字节大小，不含 `length` 字段自身。 |
| `CIE_id` | int32_t | 从当前解析位置到所链接 CIE 的**负向**距离。例如值为 40 表示 CIE 在当前位置之前 40 字节处。 |
| `initial_location` | 编码后的指针 | 指向本 FDE 所适用第一条指令的指针。编码方式由所链接 CIE 的 `R` 增强数据指定，无则为 64 位绝对值。 |
| `address_range` | 编码后的整数 | 本 FDE 所适用代码的字节大小。编码方式同 `R`，但无论 `R` 如何规定，该值始终被解释为**绝对整数**。 |
| `augmentation_data` | uint8_t 数组 | 所链接 CIE 的 `augmentation_string` 所描述的增强数据。仅 EH 格式有。 |
| `instructions` | uint8_t 数组 | 一串 CFI 指令，指定如何回溯栈。 |

（原书 ch15 §公共信息项、§帧描述项）

---

## 8.8 CFI 指令与寄存器规则：规则种类表

### 8.8.1 抽象机的状态

CFI 程序运行在一台与行表程序类似的抽象机上，但它没有规范显式列出的「寄存器集合」，而是通过对指令清单的通读可拼出下列状态字段：

- **location（位置）**：表行所适用指令的文件地址。
- **cfa_rule（CFA 规则）**：如何计算 CFA。
- **register_rules（寄存器规则）**：用于恢复寄存器的规则集合。
- **cie_register_rules**：仅用所链接 CIE 的 `initial_instructions` 运行所得到的寄存器恢复规则集合，用于把某寄存器规则重置回 CIE 初值。
- **register_rule_stack（寄存器规则栈）**：可压入/弹出的「寄存器规则 + CFA 规则」栈，供保存/恢复 `register_rules` 用。

### 8.8.2 寄存器规则（register rule）种类表

恢复某个寄存器的规则可是下列之一（表 16-1）：

| 规则 | 含义 |
|---|---|
| `undefined` | 无法恢复该寄存器的值。 |
| `register(R)` | 旧值保存在 DWARF 编号为 R 的另一个寄存器中。 |
| `same_value` | 该寄存器相对旧值未被修改（`register(R)` 在 R 等于自身时的特例）。 |
| `offset(N)` | 旧值保存在距当前 CFA 偏移 N 的位置（即从内存读出）。 |
| `val_offset(N)` | 旧值**就是**当前 CFA 加上 N（即值本身，而非从内存读出）。 |
| `expression(E)` | 旧值位于执行 DWARF 表达式 E 所得地址处（需第 19 章的表达式求值）。 |
| `val_expression(E)` | 旧值**就是**执行 DWARF 表达式 E 所得的值。 |
| `architectural` | 由体系结构特定方式决定（本手册未展开，列为 DWARF 规范定义的保留类别）。 |

> 其中 `expression` 与 `val_expression` 依赖第 19 章的 DWARF 表达式求值；在栈回溯上下文中它们执行前会先把 CFA 压入表达式栈。

### 8.8.3 CFA 规则种类表

| 规则 | 含义 |
|---|---|
| `register_and_offset(R,N)` | CFA = 寄存器 R 中的地址 + N。 |
| `expression(E)` | CFA = 执行 DWARF 表达式 E 的结果。 |

### 8.8.4 CFI 指令语义表

DWARF 4 共有 25 条 CFI 指令，操作于上述抽象机。第一字节的最高 2 位编码**主操作码**，其余 6 位可放**扩展操作码**或操作数。本章实现的指令（表 16-3）汇总如下：

| 指令 | 语义说明 |
|---|---|
| `DW_CFA_advance_loc` | 当前位置前进「低 6 位操作数 × `code_alignment_factor`」。 |
| `DW_CFA_offset` | 设寄存器规则为 `offset(N)`，N = 6 位操作数外的 ULEB128 × `data_alignment_factor`。 |
| `DW_CFA_restore` | 把该寄存器规则重置为 CIE 寄存器规则中的原始值。 |
| `DW_CFA_set_loc` | 用编码指针直接设置当前位置（location），只增不减。 |
| `DW_CFA_advance_loc1` | 当前位置前进一个 1 字节宽的整数。 |
| `DW_CFA_advance_loc2` | 当前位置前进一个 2 字节宽的整数。 |
| `DW_CFA_advance_loc4` | 当前位置前进一个 4 字节宽的整数。 |
| `DW_CFA_def_cfa` | 定义 CFA 规则为 `register_and_offset(R, N)`（R、N 均为 ULEB128）。 |
| `DW_CFA_def_cfa_sf` | 定义 CFA 规则为 `register_and_offset(R, N × data_alignment_factor)`（N 为 SLEB128）。 |
| `DW_CFA_def_cfa_register` | 替换 CFA 规则的寄存器编号，保留偏移。 |
| `DW_CFA_def_cfa_offset` | 替换 CFA 规则的偏移，保留寄存器。 |
| `DW_CFA_def_cfa_offset_sf` | 把 CFA 规则的偏移替换为 N × `data_alignment_factor`（N 为 SLEB128），保留寄存器。 |
| `DW_CFA_def_cfa_expression` | 把 CFA 规则设为 `expression(E)`（本章未实现）。 |
| `DW_CFA_undefined` | 设寄存器规则为 `undefined`。 |
| `DW_CFA_same_value` | 设寄存器规则为 `same_value`。 |
| `DW_CFA_offset_extended` | 设寄存器规则为 `offset(N × data_alignment_factor)`（N 为 ULEB128）。 |
| `DW_CFA_offset_extended_sf` | 同上，N 为 SLEB128。 |
| `DW_CFA_val_offset` | 设寄存器规则为 `val_offset(N × data_alignment_factor)`（N 为 ULEB128）。 |
| `DW_CFA_val_offset_sf` | 同上，N 为 SLEB128。 |
| `DW_CFA_register` | 设寄存器规则为 `register(R)`。 |
| `DW_CFA_expression` | 设寄存器规则为 `expression(E)`（本章未实现，执行前会把 CFA 压栈）。 |
| `DW_CFA_val_expression` | 设寄存器规则为 `val_expression(E)`（本章未实现）。 |
| `DW_CFA_restore_extended` | 把寄存器规则恢复为 `cie_register_rules` 中的值。 |
| `DW_CFA_remember_state` | 把当前寄存器规则与 CFA 规则压入规则栈。 |
| `DW_CFA_restore_state` | 从规则栈顶恢复寄存器规则与 CFA 规则，并弹出。 |

其余指令（如 `DW_CFA_nop`）由默认分支当作无操作（no-op）处理。

（原书 ch16 §表示规则、表 16-1、表 16-2、表 16-3、§执行简单位置描述）

---

## 8.9 用 CFI 回溯一帧：以 CFA 为锚点的推演

### 8.9.1 执行寄存器规则：从 CFA 求出上一帧

回溯单帧的算法，是把「当前帧的寄存器集合」变换成「调用者帧的寄存器集合」，锚点就是 **CFA**。具体推演如下：

1. **复制旧寄存器**：先在副本上操作，不污染原集合。
2. **算 CFA**：读取 CFA 规则中指定的那个寄存器（即 `register_and_offset(R,N)` 里的 R）的当前值，加上偏移 N，得到 CFA。这个 CFA 既标记**当前栈帧的起始**，也标记**上一个栈帧的结束**——它本就是上一个栈帧的栈指针值，因此把 `rsp` 恢复到 CFA。
3. **逐条套用寄存器规则**（遍历 `register_rules`）：
   - `undefined`：把该寄存器在新集合里标记为未定义。
   - `same_value`：什么都不做（恢复即无操作）。
   - `register(R)`：旧值就在另一个寄存器 R 里，从旧集合读出、写入正在恢复的寄存器。
   - `offset(N)`：从内存地址 `CFA + N` 处读出 8 字节，写入该寄存器。
   - `val_offset(N)`：该寄存器的新值**直接**就是 `CFA + N`（不读内存）。
   - `expression(E)` / `val_expression(E)`：依赖 DWARF 表达式求值（第 19 章）。

如此得到的寄存器集合，就是「如果当前函数此刻返回到其调用者，各寄存器应有的样子」。其中尤其重要的是 `return_address_register`（x64 上即 `rip` 的伪装编号 16）：它按某条规则恢复，给出的就是返回地址——即调用者里那条 `call` 之后的指令地址。

### 8.9.2 返回地址要 −1 的原因

回溯单个帧后，被回溯帧的 PC（返回地址）指向的是「那条函数调用**之后**的指令」，而不是调用指令本身。但用户期望调试器把位于最深帧之上的那些函数报告成「**停在了函数调用上**」。于是要在做行表查找前，把返回地址减 1：减 1 之后该地址落入上一条指令的范围内，行表解析器就能找到一个给出「那条 `call` 指令起始地址」的行表条目（通过 8.5 的 `get_entry_by_address` 逻辑）。

例如，回溯出 `main` 的返回地址为 `0x119a`，减 1 得 `0x1199`，行表据此定位到条目 `0x00001195 [14,16] NS`，于是把 `main` 这一帧报告为 `force_inline.cpp:14`（即 `not_inlined()` 调用点所在行）。

### 8.9.3 回溯循环的终止条件

整个栈的回溯是一个循环：从当前 PC 出发，用 CFI 求出调用者帧，再以调用者帧的 PC 重复，直到满足终止条件。其判定为：

- **PC 归零**（`virt_pc.addr() == 0`）：已到栈底。
- **PC 落在本 ELF 文件之外**：调用者属于某个共享库，或已抵达最顶层（`_start`），本上下文不再拥有 DWARF 信息。

循环体内，每回溯一帧后都把新 PC 减 1 转成文件地址、取回它关联的 ELF，作为下一轮输入。若某帧的 PC 关联不到 ELF（例如指向即时编译代码或共享库），即停止。

### 8.9.4 stack_frame 与「当前选中帧」

回溯结果被表示为一组 `stack_frame` 对象，每个封装：该帧的寄存器集合、在 backtrace 中报告的地址（`backtrace_report_address`）、所属函数的 DIE、是否内联、以及源位置。之所以要单独保存「backtrace 报告地址」，是因为回溯得到的 PC 是「`call` 之后」，而我们希望报告的是那条 `call` 指令的地址——这个值在回溯过程中专门计算（见 8.9.2）。

调试器还维护一个「当前帧（current frame）」的游标。`up()` / `down()` 改变当前正在检查的栈帧；`frames()` 返回栈帧集合（剔除那些被编译器内联掉、我们假装进程尚未进入的内联帧）。内联场景下，一个物理栈帧会展开成多个逻辑帧，桩数量上限无界（内联函数自身又被内联时层层叠加）。

### 8.9.5 走查示例：非内联与内联两种情形

以如下程序为例（含一个 `always_inline` 内联函数、一个非内联函数）：

```cpp
__attribute__((always_inline)) void inlined() { puts("I am inlined"); }
void not_inlined() { inlined(); puts("I am not inlined"); }
int main() { not_inlined(); }
```

其非内联函数 `not_inlined` 的 DWARF 中，`0x116b–0x117a` 这段地址正是被内联进来的 `inlined` 函数体，且存在一个 `DW_TAG_inlined_subroutine` DIE 覆盖该范围（带 `DW_AT_call_file` / `DW_AT_call_line` / `DW_AT_call_column`）。

**非内联情形**：进程停在 `0x1185`（即 `not_inlined` 内的第二条 `call`）。该 PC 落在 `not_inlined` 的 `DW_AT_low_pc`(0x1163)–`DW_AT_high_pc`(0x118d) 之间，且不落在任何内联子程序 DIE 范围内，故无内联帧。查行表得最后一个地址不超过 0x1185 的条目为 `0x0000117b [10,9] NS`，于是当前帧报告 `force_inline.cpp:10`。回溯一帧得到返回地址 `0x119a`；按 8.9.2 减 1 得 `0x1199`，行表定位到 `0x00001195 [14,16] NS`，故 `main` 帧报告 `force_inline.cpp:14`。再往上的 PC 落在本 ELF 之外，停止回溯。

**内联情形**：进程停在 `0x1175`（`inlined` 内部的 `call`）。该 PC 落在 `DW_TAG_inlined_subroutine` DIE 的 `0x116b–0x117b` 范围内，故此处存在内联帧，需要为这一物理帧报告**两个**逻辑栈帧（若内联函数自身又被内联，则要报告的帧数无上限）。内层帧：取行表 `0x0000116b [5,9] NS`，报告 `force_inline.cpp:5`、`Inlined = true`。外层帧的 PC 不是 `0x1175`，而应是内联帧开头 `DW_AT_low_pc = 0x116b`；其源位置不从行表取（否则会取到内联函数自身的源码），而从内联子程序 DIE 的 `DW_AT_call_*` 属性取，即 `force_inline.cpp:9`、`Inlined = false`。随后照非内联情形继续回溯出最外层 `main` 帧。

这段走查说明：`stack_frame` 的「内联与否」标记、以及 `frames()` 对 `inline_height` 的剔除，正是为了把「一个物理帧拆成多个逻辑帧、且假装进程尚未进入被内联掉的那几层」这件事表达清楚。

（原书 ch16 §执行寄存器规则、§回溯整个栈、§理解回溯算法）

---

## 8.10 `.eh_frame_hdr` 与二分查找

FDE 可能成千上万甚至数十万，线性查找不切实际。ELF 文件中的 `.eh_frame_hdr` 节提供了一张**快速查找表**，让调试器在 `initial_location` 上做二分查找，直接定位给定指令对应的 FDE。

### 8.10.1 EH 帧头字段表

该节由 7 个字段组成：

| 字段 | 类型 | 说明 |
|---|---|---|
| `version` | uint8_t | `.eh_frame_hdr` 格式版本（必须为 1）。 |
| `eh_frame_ptr_enc` | uint8_t | `eh_frame_ptr` 字段的编码格式。 |
| `fde_count_enc` | uint8_t | `fde_count` 字段的编码格式。 |
| `table_enc` | uint8_t | 二分查找表中条目的编码格式。该值**始终为定长编码**（非 ULEB128），否则无法跳转到任意条目。 |
| `eh_frame_ptr` | 编码后的指针 | 指向 `.eh_frame` 节起始的指针。 |
| `fde_count` | 编码后的整数 | 二分查找表中的条目数量，始终为绝对编码。 |
| `binary_search_table` | 依 `table_enc` 编码的整数数组 | 含 `fde_count` 个条目。每个条目对应一个 FDE，由两个编码整数组成：FDE 的 `initial_location`，以及 FDE 距目标文件起始的偏移。条目按 `initial_location` 升序排列。 |

指定编码格式的字段遵循 CIE/FDE 增强数据中那套方案（即 8.7.1 的指针编码字节）。编码字节的最低 3 位决定值的存储宽度：

| 编码 | 字节大小 |
|---|---|
| `DW_EH_PE_absptr` | 8（x64） |
| `DW_EH_PE_udata2` | 2 |
| `DW_EH_PE_udata4` | 4 |
| `DW_EH_PE_udata8` | 8 |

表每行存两个值，故行大小 = 编码宽度 × 2。

### 8.10.2 二分查找算法

这不是精确匹配查找：我们要找的未必是某个 FDE 的初始地址，而可能是一个落在该 FDE 地址范围内的地址。算法如下：

1. 令 `low = 0`，`high = fde_count − 1`。
2. 求 `low` 与 `high` 的中点 `mid`。
3. 解码索引为 `mid` 的表条目的初始地址。
4. 若解码地址 < 目标地址，则 `low = mid + 1`；若 > 目标地址，则 `high = mid − 1`；否则 `high = mid` 并停止。
5. 只要 `low <= high`，回到第 2 步。

结束时，`high` 即「初始地址最接近、但不超出目标地址」的那个条目的索引。随后再解析该条目中的第二个指针（跳过 `encoding_size` 即 `initial_location` 宽度），取回目标 FDE 的文件偏移。

之所以要这样「允许不精确」：因为目标地址常落在某 FDE 的 `[initial_location, initial_location + address_range)` 区间内部；算法保证最终收敛到的 `high` 所代表的 FDE 恰好覆盖目标地址。调试器用它来**加速查找**——把 O(N) 的线性扫描降到 O(log N)，对几十万个 FDE 至关重要。

（原书 ch15 §查找帧描述项、§解析 EH 帧头、§在 EH 帧表中查找）

---

## 8.11 DWARF 表达式：位置描述分类

DWARF 表达式编码在 DIE 的 `DW_AT_location` 等属性里（对变量即 `DW_TAG_variable` / `DW_TAG_formal_parameter` 的 `DW_AT_location`）。它的分类如图 19-1：

```text
                      DWARF 表达式

       单一位置描述               位置列表

         简单          复合

    地址    寄存器     隐含      空
```

- **单一位置描述（single location description）**：定位「整个生命周期使用单一地址」的变量。用 `DW_FORM_exprloc` 编码（一个 ULEB128 给出字节大小，后跟表达式数据）。
- **位置列表（location list）**：定位「位置随 PC 当前值而变」的变量。由多个单一位置描述 + 各自生效的 PC 范围组成，用 `DW_FORM_sec_offset` 编码（指向 `.debug_loc` 节的偏移）。

### 8.11.1 简单位置描述（simple location description）

单一位置描述分两类，是否复合取决于是否出现 `DW_OP_piece` / `DW_OP_bit_piece`：**用了即复合，否则即简单**。简单位置描述又有四个子类：

- **寄存器（Register）**：由单条指令指定存放变量的寄存器。DWARF ID 在 0–31 用 `DW_OP_reg0`…`DW_OP_reg31`；超出范围用 `DW_OP_regx`（ULEB128 给出寄存器 ID）。注意：在 CFI 上下文（`.eh_frame` 或 `DW_AT_frame_base`）中，这些操作码改为「把寄存器的值压入栈」，从而得到一个地址位置描述。
- **隐含（Implicit）**：变量没有存储位置，表达式直接算出其值。可用 `DW_OP_implicit_value`（ULEB128 长度 + 数据块）编码；或用地址类栈操作指令求值后，以 `DW_OP_stack_value` 结尾，表示栈顶是值而非地址。
- **地址（Address）**：变量位于表达式算出的地址处。所有不使用上述特殊操作码的非空表达式，编码的都是地址位置描述——执行完毕后栈顶即变量地址。
- **空（Empty）**：表达式长度为 0 即空位置描述，意味着变量的地址与内容都未知（通常发生在编译器把变量优化掉时）。

### 8.11.2 复合位置描述（composite location description）

由一系列简单位置描述组成，每个都以单个 `DW_OP_piece` 或 `DW_OP_bit_piece` 结尾。`DW_OP_piece` 带一个 ULEB128，给出前面那个简单位置处数据的**字节**大小；`DW_OP_bit_piece` 带两个 ULEB128，分别给出数据的 **bit** 大小与相对前面的位置的 **bit** 偏移（主要用于带位域成员的类型）。例如 `DW_OP_reg3 DW_OP_piece 4 DW_OP_reg10 DW_OP_piece 2` 表示：寄存器 3 存对象前 4 字节，寄存器 10 存最后 2 字节。

（原书 ch19 §DWARF 表达式的分类、§简单位置描述、§复合位置描述）

几个具体表达式有助于把上述分类落到实处：

```text
DW_OP_reg3
DW_OP_fbreg -50
DW_OP_bregx 54 32 DW_OP_deref
DW_OP_reg3 DW_OP_piece 4 DW_OP_reg10 DW_OP_piece 2
```

- `DW_OP_reg3`：变量在 DWARF ID 为 3 的寄存器里（寄存器类）。
- `DW_OP_fbreg -50`：变量在距帧基址（CFA 的另一种叫法）字节偏移 −50 处（地址类）。
- `DW_OP_bregx 54 32 DW_OP_deref`：变量地址 = 寄存器 54 内容 + 32，再解引用（地址类）。
- `DW_OP_reg3 DW_OP_piece 4 DW_OP_reg10 DW_OP_piece 2`：寄存器 3 存前 4 字节、寄存器 10 存最后 2 字节（复合类，因出现 `DW_OP_piece`）。

---

## 8.12 栈式求值模型与操作码语义总表

### 8.12.1 栈式虚拟机求值模型

DWARF 表达式由一台**栈式虚拟机（stack machine）**求值。其模型如下：

- **值栈**：一个 `uint64_t` 向量。若 `push_cfa` 为真，求值前先把 CFA 压入栈底（用于执行 `val_expression` / `expression` 类寄存器恢复规则时的栈回溯）。
- **游标（cursor）**：在表达式字节流上移动的解析游标，逐字节读出操作码与操作数。
- **最近位置（most_recent_location）**：记录最近一次算出的简单位置描述。
- **分片向量（pieces）**：收集所有 `DW_OP_piece` / `DW_OP_bit_piece` 产生的分片，每个分片含「位置 + 数据 bit 大小 + 相对该位置起始的 bit 偏移」。
- **结果是否为地址（result_is_address）**：默认 `true`（即结果是地址）；`DW_OP_stack_value` 会把它翻转为「结果就是值」。

求值结果是 `simple_location`（地址 / 寄存器 / 数据 / 字面量 / 空 的 `std::variant`）或 `pieces_result`（复合）。值得注意的是 `DW_OP_piece <字节大小>` 完全等价于 `DW_OP_bit_piece (<字节大小> × 8) 0`，二者可统一表示。

简单位置描述求值后可能落到的具体结果类型如下：

| 结果类型 | 对应位置描述 | 说明 |
|---|---|---|
| `address_result` | 地址 | 结果是一个 `virt_addr`，即变量所在地址。 |
| `register_result` | 寄存器 | 结果是一个 DWARF 寄存器编号，变量就存于该寄存器。 |
| `data_result` | 隐含（数据块） | 由 `DW_OP_implicit_value` 产生，存放一段长度可变的数据块。 |
| `literal_result` | 隐含（字面量） | 由 `DW_OP_stack_value` 产生，x64 上始终是 64 位值。 |
| `empty_result` | 空 | 变量地址与内容均未知（常被优化掉）。 |

`pieces_result` 则保存一个分片向量，每个分片含「一个简单位置 + 数据的 bit 大小 + 相对该位置起始的 bit 偏移」，可同时表示 `DW_OP_piece` 与 `DW_OP_bit_piece` 两种结果。

### 8.12.2 操作码语义总表

下表汇总本书实现（或显式跳过）的 DWARF 表达式操作码语义，操作码名保留原文：

| 操作码 | 语义说明 |
|---|---|
| `DW_OP_reg0` … `DW_OP_reg31` | 指定变量所在的寄存器（DWARF ID 0–31）；在 CFI 上下文中改为把该寄存器的值压栈。 |
| `DW_OP_regx` | 同上，但寄存器编号由 ULEB128 操作数给出。 |
| `DW_OP_lit0` … `DW_OP_lit31` | 把编号 0–31 直接压入栈。 |
| `DW_OP_breg0` … `DW_OP_breg31` | 把指定寄存器的值加上一个 SLEB128 偏移后压栈。 |
| `DW_OP_bregx` | 同 `DW_OP_bregN`，但寄存器编号由 ULEB128 给出。 |
| `DW_OP_fbreg` | 把帧基址（当前函数的 `DW_AT_frame_base` 求值结果）加上一个 SLEB128 偏移后压栈。 |
| `DW_OP_addr` | 把单个 64 位文件地址压栈。 |
| `DW_OP_const1u` / `const1s` | 压入 1 字节无符号 / 有符号立即数。 |
| `DW_OP_const2u` / `const2s` | 压入 2 字节无符号 / 有符号立即数。 |
| `DW_OP_const4u` / `const4s` | 压入 4 字节无符号 / 有符号立即数。 |
| `DW_OP_const8u` / `const8s` | 压入 8 字节无符号 / 有符号立即数。 |
| `DW_OP_constu` | 压入 ULEB128 无符号整数。 |
| `DW_OP_consts` | 压入 SLEB128 有符号整数。 |
| `DW_OP_dup` | 复制栈顶的值。 |
| `DW_OP_drop` | 弹出并丢弃栈顶的值。 |
| `DW_OP_pick` | 把距栈顶 N（u8 操作数）处的值压栈。 |
| `DW_OP_over` | 复制栈顶下面那个值。 |
| `DW_OP_swap` | 交换栈顶的两个值。 |
| `DW_OP_rot` | 旋转栈顶三个值。 |
| `DW_OP_deref` | 弹出栈顶地址，读取该地址处的 64 位值并压栈。 |
| `DW_OP_deref_size` | 弹出栈顶地址，读取由 u8 操作数指定字节数的值（零扩展至 64 位）并压栈。 |
| `DW_OP_xderef` / `DW_OP_xderef_size` | 带地址空间的扩展解引用（x64 不支持）。 |
| `DW_OP_push_object_address` | 压入对象地址（Fortran 动态类型用，不支持）。 |
| `DW_OP_form_tls_address` | 把栈顶地址翻译成 TLS 地址（不支持）。 |
| `DW_OP_call_frame_cfa` | 把当前栈帧的 CFA 压栈。 |
| `DW_OP_plus` / `minus` / `mul` / `mod` | 弹出栈顶两值，做加法 / 减法 / 乘法 / 取模并压栈。 |
| `DW_OP_and` / `or` / `xor` | 弹出栈顶两值，做按位与 / 或 / 异或并压栈。 |
| `DW_OP_shl` | 逻辑左移（对无符号整数）。 |
| `DW_OP_shr` | 逻辑右移（移出位补 0）。 |
| `DW_OP_shra` | 算术右移（负数补 1，正数补 0）。 |
| `DW_OP_div` | 弹出栈顶两值，按有符号整数相除并压栈。 |
| `DW_OP_abs` | 把栈顶值替换为它的绝对值（有符号解释）。 |
| `DW_OP_neg` | 把栈顶值替换为它的相反数（有符号解释）。 |
| `DW_OP_plus_uconst` | 把栈顶值加上一个 ULEB128 常量。 |
| `DW_OP_not` | 对栈顶值做按位取反。 |
| `DW_OP_le` / `ge` / `eq` / `lt` / `gt` / `ne` | 关系运算，弹出栈顶两值（有符号解释），结果为 1 或 0 压栈。 |
| `DW_OP_skip` | 无条件分支，游标按有符号 2 字节偏移移动。 |
| `DW_OP_bra` | 条件分支，若栈顶非 0 则按有符号 2 字节偏移移动，随后弹出栈顶。 |
| `DW_OP_call2` / `call4` / `call_ref` | 子表达式调用（本章不支持）。 |
| `DW_OP_implicit_value` | 变量无位置但有已知值，值由 ULEB128 长度加数据块给出。 |
| `DW_OP_stack_value` | 栈顶的值即变量的值（而非地址）。 |
| `DW_OP_nop` | 空操作（地址对齐用）。 |
| `DW_OP_piece` | 结束一个分片，操作数为该分片的字节大小（参见 8.11.2）。 |
| `DW_OP_bit_piece` | 结束一个分片，操作数为该分片的 bit 大小，以及相对前一分片位置的 bit 偏移（用于位域成员）。 |

这张表与 8.11 的分类互为表里：分类回答「一个表达式最终是什么类型的位置描述」，本表回答「每一条指令对值栈做了什么」，二者结合即可完整理解 DWARF 表达式如何精确描述变量的存储与取值。

（原书 ch19 §DWARF 表达式的分类、附表：DWARF 表达式操作码语义一览）
