# 第五篇　ELF 目标文件格式

> 本篇内容摘自原书第 11 章（中译本 `ch11-目标文件.md`）。

ELF（Executable and Linkable Format，可执行与可链接格式）是 Linux 上描述目标文件的事实标准，其规范由 System V ABI 基础规范以及规定 x64 专属部分的 x64 补篇共同定义。调试器要解析与正在运行的进程相关的 ELF 文件，才能取出调试信息、为某个给定函数定位代码。本篇不讨论如何把 ELF 解析器写进代码，只把格式本身的理论依据讲清楚：文件由哪些部件构成、两套视图为何并存、三种地址如何换算、符号与字符串如何组织，以及调试器究竟会从 ELF 里取走哪些信息。

---

## 5.1　ELF 是什么：一种格式的三种用途

ELF 文件可以表示不止一种形态的二进制产物。原书列举了四种：

| 形态 | 规范中的称呼 | 说明 |
|---|---|---|
| 可执行程序 | executable | 可以直接由操作系统加载运行的程序 |
| 共享库 | shared library | 运行时才被动态链接进来的库（动态库） |
| 静态库 | relocatable file（重定位文件） | 链接器把多个这样的文件合并成最终产物 |
| 核心转储 | core dump | 为调试崩溃进程而抓取的内存与寄存器快照 |

也就是说，ELF 这一个格式要同时服务「链接期」和「执行期」两种截然不同的场景。为了容纳所有这些形态，ELF 使用**节（section）**和**段（segment）**来传达与链接和执行二进制文件都相关的信息。节负责告诉链接器如何把多个文件拼在一起，段负责告诉操作系统如何把程序放进内存。理解这二者的分工，是理解整个 ELF 格式的钥匙。（原书 §什么是 ELF？）

---

## 5.2　双视图：链接视图（节）vs 执行视图（段）

### 节与段的定义

ELF 在**节（section）**中传达链接期信息。节是二进制文件中带有相应标志（flag）和属性（attribute）的**命名区域**。这些标志包含诸如「该节存放的是代码还是字符串」，以及「链接器能否把它与正在链接的其他 ELF 文件中相同的节合并」之类的信息。

ELF 文件在执行期信息方面则通过**段（segment）**来传达。段**没有名字**，但包含与程序执行相关的标志和属性，例如应该把程序加载到内存的什么位置、那块内存应当具有怎样的访问权限（permission）。

关键在于：节和段提供了**对同一份数据的不同视图（view）**。原书用一个 `readelf --sections --segments` 的实际输出来说明。下面截取其中的节头、程序头以及节到段的映射三部分：

```text
Section Headers:
  [Nr] Name              Type            Address           Offset
  [ 1] .interp           PROGBITS        0000000000000318 00000318
  [ 2] .note.gnu.pr[...] NOTE            0000000000000338 00000338
  [ 5] .gnu.hash         GNU_HASH        00000000000003b0 000003b0

Program Headers:
  Type            Offset             VirtAddr           PhysAddr
  PHDR            0x0000000000000040 0x0000000000000040 0x0000000000000040
  INTERP          0x0000000000000318 0x0000000000000318 0x0000000000000318
  LOAD           0x0000000000000000 0x0000000000000000 0x0000000000000000
  LOAD           0x0000000000001000 0x0000000000001000 0x0000000000001000
  LOAD           0x0000000000002000 0x0000000000002000 0x0000000000002000

 Section to Segment mapping:
  Segment Sections...
   01     .interp
   02     .interp .note.gnu.build-id .gnu.hash .dynsym .dynstr
   03     .text
   04     .eh_frame
   05     .dynamic
```

以文件偏移 `0x318` 到 `0x334` 之间的字节为例：这些字节既属于 `.interp` 节（节头给出其跨越文件偏移 `0x318`），也属于段 1（类型为 `INTERP`，跨越同样的文件偏移）。节到段的映射表明，段 1 与 `.interp` 节对应的是**同一份数据**。

### 为什么不是一一对应

节与段之间的映射**并不是一一对应的**，原因有三：

- 段 0（即程序头 `PHDR`）不映射到任何节；它是描述段本身的元数据，不属于任何数据节。
- 段 2 覆盖了多个节（`.interp`、`.note.gnu.build-id`、`.gnu.hash`、`.dynsym`、`.dynstr`），这些节会被当成一个整体块一起加载进内存。
- `.interp` 节出现在多个段中：它既在 `INTERP` 段里给出动态加载器（dynamic loader）的路径，又在 `LOAD` 段里被加载进内存。

所以，节是「细粒度、按用途命名」的链接视图单元，段是「粗粒度、按加载与权限聚合」的执行视图单元。一个段可以聚合若干节，一个节也可以出现在多个段里。

### 文件整体布局与两种视图

每个 ELF 文件都以一个 **ELF 文件头（ELF header）** 开头，它给出关于文件的高层信息：去哪里找节头和程序头、文件面向什么架构、它属于哪一种目标文件（可执行文件、共享库、可重定位文件，还是核心转储）。通常程序头紧随其后，描述各个段；其后是文件的主要数据，这些数据既可以被看作节，也可以被看作段；最后是节头，描述各个节。因此，我们可以对同一个 ELF 文件取两种视图——**链接视图（linking view）**与**执行视图（execution view）**：

```text
                                       ELF header
                  Linking                               Execution
                   view         Program headers           view

                    Section 1                               Segment 1


                    Section 2
                                              Data              Segment 2

                    Section 3
                                                                Segment 3


                                     Section headers
```

（原书 §节与段、§文件结构）

---

## 5.3　ELF 文件头 Elf64_Ehdr：字段表与 magic number

解析 ELF 的第一步是读取文件头。Linux 的 `elf.h` 头文件已经定义好贯穿全文件所用的基础数据类型，免去了记忆每种整型宽度的麻烦：

```cpp
typedef uint64_t       Elf64_Addr;    // 地址
typedef uint16_t       Elf64_Half;    // 半字（16 位）
typedef int16_t        Elf64_SHalf;   // 有符号半字
typedef uint64_t       Elf64_Off;     // 文件偏移
typedef uint32_t       Elf64_Sword;   // 有符号字
typedef uint32_t       Elf64_Word;    // 字
typedef uint64_t       Elf64_Xword;   // 扩展字
typedef int64_t        Elf64_Sxword;  // 有符号扩展字
```

64 位 ELF 文件头由 `Elf64_Ehdr` 结构描述：

```cpp
typedef struct elf64_hdr {
    unsigned char e_ident[EI_NIDENT]; // ELF "magic number"
    Elf64_Half e_type;          // Executable, shared lib, relocatable, core
    Elf64_Half e_machine;       // Architecture, e.g., EM_X86_64 for x64
    Elf64_Word e_version;       // Version, must be 1
    Elf64_Addr e_entry;         // Entry point virtual address
    Elf64_Off e_phoff;          // Program header table file offset
    Elf64_Off e_shoff;          // Section header table file offset
    Elf64_Word e_flags;         // Processor-specific flags
    Elf64_Half e_ehsize;        // ELF header size
    Elf64_Half e_phentsize;     // Program header size
    Elf64_Half e_phnum;         // Number of program headers
    Elf64_Half e_shentsize;     // Section header size
    Elf64_Half e_shnum;         // Number of section headers
    Elf64_Half e_shstrndx;      // Section that holds the string table
} Elf64_Ehdr;
```

各字段的含义整理如下：

| 字段 | 类型 | 中文说明 |
|---|---|---|
| `e_ident` | `unsigned char[EI_NIDENT]` | ELF 魔数（magic number）及识别信息数组 |
| `e_type` | `Elf64_Half` | 文件类型：可执行文件、共享库、可重定位文件、核心转储 |
| `e_machine` | `Elf64_Half` | 目标架构，例如 x64 为 `EM_X86_64` |
| `e_version` | `Elf64_Word` | 版本号，必须为 1 |
| `e_entry` | `Elf64_Addr` | 入口点（entry point）的虚拟地址 |
| `e_phoff` | `Elf64_Off` | 程序头表（program header table）的文件偏移量 |
| `e_shoff` | `Elf64_Off` | 节头表（section header table）的文件偏移量 |
| `e_flags` | `Elf64_Word` | 处理器相关的标志 |
| `e_ehsize` | `Elf64_Half` | ELF 文件头自身的大小 |
| `e_phentsize` | `Elf64_Half` | 单个程序头的大小 |
| `e_phnum` | `Elf64_Half` | 程序头的数量 |
| `e_shentsize` | `Elf64_Half` | 单个节头的大小 |
| `e_shnum` | `Elf64_Half` | 节头的数量 |
| `e_shstrndx` | `Elf64_Half` | 存放节名字符串表的那个节的索引 |

### magic number 与如何区分 32/64 位、字节序

魔数（magic number）是一串固定的字节序列，用来标识这块二进制数据确实是一个 ELF 文件。`e_ident` 数组的前几个字节就是魔数，固定为 `0x7F` 后跟 `'E'`、`'L'`、`'F'` 三个字符——任何解析器都应先校验这三个字节，再继续读取其余内容。

`e_ident` 数组中其余字节承载了识别文件「身份」的关键信息，由此区分文件的**类别（class）**与**字节序（endianness）**：

- **32 位还是 64 位**：由 `e_ident` 中的类（class）字节决定。本篇所讨论的全部结构与类型（`Elf64_Addr`、`Elf64_Ehdr`、`Elf64_Shdr`、`Elf64_Sym` 等）都属于 **64 位 ELF**；若类字节指示为 32 位，则对应的结构名为 `Elf32_*`。从类型名带不带 `64` 即可判断文件位宽。
- **字节序**：由 `e_ident` 中的数据编码（data encoding）字节决定，取值为小端序（little-endian）或大端序（big-endian）。x64 上实际使用的是小端序（little-endian）。

正是因为 `e_ident` 同时记录了魔数、位宽类别和字节序，一个正确的 ELF 解析器才能在读取任何后续字段之前，先确定该按多大的整数宽度、以何种字节序去解释整个文件。（原书 §ELF 文件头解析）

---

## 5.4　节头表与 Elf64_Shdr：字段表与常见节清单

### 节头表

节头表（section header table）位于从文件开头起算、偏移量为 **`e_shoff`** 的地方——`e_shoff` 字段给出的就是节头表的文件偏移量。表中的每个表项都是 `Elf64_Shdr` 类型：

```cpp
typedef struct elf64_shdr {
    Elf64_Word sh_name;        // Section name as string table index
    Elf64_Word sh_type;        // Type, e.g., code, string/symbol table
    Elf64_Xword sh_flags;      // Section attributes, e.g., writable during execution
    Elf64_Addr sh_addr;        // Virtual load address
    Elf64_Off sh_offset;       // File offset
    Elf64_Xword sh_size;       // Section size in bytes
    Elf64_Word sh_link;        // Index of an associated section
    Elf64_Word sh_info;        // Additional info, e.g., section group info
    Elf64_Xword sh_addralign;  // Section alignment
    Elf64_Xword sh_entsize;    // Entry size if the section holds a table
} Elf64_Shdr;
```

字段含义如下：

| 字段 | 类型 | 中文说明 |
|---|---|---|
| `sh_name` | `Elf64_Word` | 节名，以字符串表索引（偏移量）形式给出 |
| `sh_type` | `Elf64_Word` | 节的类型，例如代码、字符串表、符号表 |
| `sh_flags` | `Elf64_Xword` | 节属性，例如执行期间是否可写 |
| `sh_addr` | `Elf64_Addr` | 虚拟加载地址（virtual load address） |
| `sh_offset` | `Elf64_Off` | 文件偏移（file offset） |
| `sh_size` | `Elf64_Xword` | 节的大小（字节数） |
| `sh_link` | `Elf64_Word` | 相关联的节的索引 |
| `sh_info` | `Elf64_Word` | 附加信息，例如节组（section group）信息 |
| `sh_addralign` | `Elf64_Xword` | 节的对齐要求 |
| `sh_entsize` | `Elf64_Xword` | 若节内放的是一张表，给出表项大小 |

节头的数量由 `e_shnum` 给出。需要注意一个特殊情况：ELF 保留了一段节索引区间供特殊用途使用，如果一个文件含有 `0xff00` 个或更多节，它会把 `e_shnum` 置为 0，并把真正的节数量存进**第一个节头**的 `sh_size` 字段。解析时必须先检查 `e_shnum` 是否为 0：若是，则去读第一个节头的 `sh_size` 来得到真实数量。

### 常见节名及其作用

有些节是特殊的，ELF 规范详细规定了它们的编码方式。下面列出调试器最关心的若干节：

| 节名 | 作用 |
|---|---|
| `.text` | 存放可执行机器码（代码节） |
| `.data` | 存放已初始化的全局变量与静态变量 |
| `.bss` | 存放未初始化或零初始化的静态数据（不占文件空间，仅占内存） |
| `.symtab` | 完整符号表，描述函数、变量等供链接之用的实体 |
| `.strtab` | 与 `.symtab` 配套的字符串表 |
| `.shstrtab` | 专门存放「节名」的字符串表 |
| `.dynsym` | 动态符号表，只含动态链接所需的符号 |
| `.dynstr` | 与 `.dynsym` 配套的动态字符串表 |
| `.debug_*` | 以 `.debug_info`、`.debug_line`、`.debug_abbrev` 等命名的 DWARF 调试信息节 |
| `.interp` | 存放动态加载器（dynamic loader）的路径 |
| `.dynamic` | 动态链接所需的控制信息 |
| `.eh_frame` / `.note.*` | 异常处理帧信息、各种 note 段 |

（原书 §节头解析）

---

## 5.5　程序头表与 PT_LOAD：段的类型、权限、为什么调试器关心它

虽然本篇把重心放在节上，但程序头（program header）描述的**段**对调试器同样重要，尤其是 `LOAD` 类型的段。

程序头表由 `e_phoff` 给出偏移、`e_phnum` 给出数量。每个程序头描述一个段，段带有类型（`Type`）和权限标志（`Flags`）。从前面的 `readelf` 输出可以看到几种类型：

- **`PHDR`**：描述程序头表自身所在的位置。
- **`INTERP`**：给出动态加载器的路径（对应 `.interp` 节）。
- **`LOAD`**：告诉操作系统把文件的某一段内容加载进内存。这才是真正「把程序放进内存」的段。

`LOAD` 段的关键字段是偏移（`Offset`）、虚拟地址（`VirtAddr`）、文件大小（`FileSiz`）和内存大小（`MemSiz`），以及权限 `Flags`（`R` 读、`W` 写、`E` 执行）。例如：

```text
LOAD           0x0000000000000000 0x0000000000000000 0x0000000000000000
               0x00000000000005f0 0x00000000000005f0 R       0x1000
LOAD           0x0000000000001000 0x0000000000001000 0x0000000000001000
               0x0000000000000149 0x0000000000000149 R E     0x1000
```

第一个 `LOAD` 段只读（`R`），第二个可读可执行（`R E`）。

**为什么调试器关心段？** 调试器需要把「磁盘上 ELF 文件的某段字节」与「被调试进程（inferior）内存中实际运行的某块内容」对应起来。节头给出的是链接视图下的 `sh_addr` / `sh_offset`，但真正决定一块内容被加载到哪个虚拟地址、带有什么权限的，是程序头里的 `PT_LOAD` 段。调试器在把文件地址换算成运行时虚拟地址、定位代码与数据落在进程内存何处时，都必须依赖 `LOAD` 段所描述的加载区间与权限。段与节之间的映射（见 5.2 的 `Section to Segment mapping`）正是把这两套视图缝合起来的桥梁。（原书 §节与段 的程序头部分；更深入的段与程序加载内容见原书第 17 章）

---

## 5.6　字符串表：间接存储与偏移量寻址

字符串表（string table）是一串以空字符（null）结尾的字符串的列表。它的设计动机是：让 ELF 文件的其余部分**通过一个指向字符串表的字节偏移量**来引用某个字符串，而无需把字符串本身内联拷贝到每个引用处。

通常一个 ELF 文件至少有两个字符串表：

- **通用字符串表**，存放在 `.strtab` 节中；
- **节名字字符串表**，存放在 `.shstrtab` 节中，由文件头的 `e_shstrndx` 字段指名是哪一个节。

某些文件还会有一个 `.dynstr` 表，其中包含用于动态链接的字符串。表 11-1 展示了一个字符串表的例子：

| 索引 | +0 | +1 | +2 | +3 | +4 | +5 | +6 | +7 | +8 | +9 |
|---|---|---|---|---|---|---|---|---|---|---|
| 0  | \0 | M  | i  | l  | k  | s  | h  | a  | k  | e  |
| 10 | \0 | s  | h  | a  | k  | e  | \0 | n  | o  | \0 |

字符串表**总是以一个空终止符开头**，这意味着对索引 0 的引用编码的是一个空字符串。表中可以重复字符串，也允许引用子串。在上例中，能够引用到的字符串包括 `"Milkshake"`（索引 1）、`"shake"`（索引 5）、`"shake"`（索引 11）以及 `"no"`（索引 17）。

这种「偏移量寻址」机制使得节名、符号名等都只存一个整数偏移，真正取名字时再去字符串表里从对应偏移读起，直到遇到 `\0`。例如取节名的逻辑是：先用 `e_shstrndx` 找到 `.shstrtab` 节，再读出该节节头，从 `sh_offset + 偏移量` 处起按 `\0` 截断即得字符串。取通用字符串（如符号名）时，则优先取 `.strtab`，若不存在则退而取 `.dynstr`。

更稳健的做法是：读取引用字符串的那个节头的 `sh_link` 字段，它会给出「该节对应的字符串表」的节索引，从而支持不同节使用不同的字符串表。本章为简单起见假设存在一个通用字符串表。（原书 §字符串表）

---

## 5.7　三种地址与加载偏置：定义、换算公式与示例推演

### 三种地址的定义

要从 ELF 文件抽取信息，必须分清三种地址。原书把它们分别对应到三个 C++ 类型：

| 地址类型 | 对应类型 | 定义 |
|---|---|---|
| 文件偏移（file offset） | `sdb::file_offset` | 从目标文件开头算起的绝对偏移量 |
| 文件地址（file address） | `sdb::file_addr` | ELF 文件中**指定**的虚拟地址（文件内声称的加载地址） |
| 虚拟地址（virtual address） | `sdb::virt_addr` | 正在执行的程序中**实际**的虚拟地址（运行时地址） |

注意 `file_offset` 与 `file_addr` 的差异：前者是「距离文件开头的字节数」，后者是「ELF 文件内部写明的那个地址值」。符号表以 **file_addr**（文件地址）的形式提供函数地址信息，而下一章要解析的 DWARF 信息会大量使用 **file_offset**（文件偏移）。两者容易混淆，所以用不同的类型加以区分。

### 为什么需要加载偏置（load bias）

ELF 文件中连续的节，映射到内存时**不一定连续**——它们之间可能存在空隙。当这些节所对应的段被赋予不同的内存访问权限时，这种情况很常见。例如存放 `.data` 节的段应当被映射为可读/可写，而存放 `.text` 节的段通常被映射为可读/可执行。Linux 以**页（page）**为单位赋予内存访问权限，在 x64 上页大小是 4096 字节，所以如果带有不同权限的节没有按 4096 字节对齐，系统就必须让它们在加载时彼此之间留有空隙。

位于不同段中的 ELF 文件部分，可能会使用文件地址来相互引用，而我们需要这些地址**无论在段被加载到内存的什么位置都保持有效**。因此 ELF 规范规定了每个段被加载时所用的文件地址；并且，为了保证段之间的交叉引用能够正常工作，**文件地址和真实的虚拟地址在整个 ELF 文件中只会相差一个单一的偏移量**——这个偏移量就叫做**加载偏置（load bias）**。换言之：ELF 文件中规定的空隙，与加载后的段之间的空隙，总是相同的。

### 换算公式

设 `load_bias` 为加载偏置，则有两条基本公式：

```text
文件地址 → 虚拟地址：  virt_addr = file_addr + load_bias
虚拟地址 → 文件地址：  file_addr = virt_addr − load_bias
```

在代码中，`file_addr::to_virt_addr()` 返回 `addr_ + load_bias`，而 `virt_addr::to_file_addr()` 返回 `addr_ − load_bias`。只要先确定 `load_bias`，文件地址与运行时虚拟地址之间就能互转。

### 示例推演（图 11-2）

原书图 11-2 形象化地展示了文件偏移、文件地址、虚拟地址三者之间的关系：

```text
              文件偏移              文件地址              虚拟地址
            0x1000               0x1000             0x55555556000
              .text                .text                .text

            0x2400               0x2400             0x55555557400
              .data                .data
                                 0x3000             0x55555558000
                                                      .data

            0x3400                                  0x55555559000
                                                       .data
```

读这张图要抓住两点：

1. 在文件里，`.text` 的 file_offset 与 file_addr 是一致的（都是 `0x1000` 起）；`.data` 的 file_offset 与 file_addr 也一致（`0x2400` 起）。也就是说，对 ELF 文件自身而言，它「以为」自己会被加载到文件地址所指的位置。
2. 一旦加载进内存，所有内容都被整体加上了同一个 `load_bias`（本例中约为 `0x55555555000`）。注意 file_addr 列里 `.data` 被安排在 `0x3000` 而非 `0x2400` 之后紧贴 `.text`，说明文件里 `.text` 与 `.data` 之间存在空隙；这个空隙在虚拟地址列里同样存在（`.data` 从 `0x55555558000` 起，而非紧贴 `.text` 的 `0x55555557400`）。**文件内的空隙与内存中的空隙大小相同**——这正是「只差一个单一偏移量」的体现。

因此，只要知道 `load_bias`，任何 file_addr 都能直接加偏置得到运行时 virt_addr，任何 virt_addr 都能减偏置得到 file_addr，且节与节之间的相对间隙在两种视图下完全对齐。

### 为什么 PIE + ASLR 下必须算 load bias

现代 Linux 程序多为**地址无关可执行文件（PIE）**，配合**地址空间布局随机化（ASLR）**，每次运行时操作系统的加载器都会把程序放到一个随机的基址上。于是文件中写死的 file_addr 与运行时真实的 virt_addr 之间的差值（`load_bias`）**每次运行都不同**，无法事先假设为 0 或某个常量。

调试器必须动态求出 `load_bias`，否则从符号表拿到的 file_addr 永远换算不出正确的运行时地址，也就无法在被调试进程的内存里下断点或读取数据。求法（详见 5.9）是借助**辅助向量（auxv）**：内核在启动进程时把真实入口点（`AT_ENTRY`）告诉用户空间，调试器用「真实入口点 − 文件头里记录的入口点 `e_entry`」即可得到 `load_bias`：

```text
load_bias = 真实入口点 (auxv[AT_ENTRY]) − 文件头入口点 (e_entry)
```

（原书 §文件地址、文件偏移与虚拟地址；§辅助向量）

---

## 5.8　符号表：.symtab vs .dynsym、Elf64_Sym、类型与绑定

### 两个符号表

符号表（symbol table）包含关于全局程序实体（如变量和函数）的、与链接相关的信息——它比调试信息里的高层源代码细节更基本，例如：

- 该实体的大小（对象大小，或一个函数的机器码所占字节数）；
- 该实体是否对其他可能会链接它的 ELF 文件可用；
- 该实体所属的种类（函数、变量、ELF 节，还是文件）。

一个 ELF 文件可能有两个符号表，**每种最多一个，也可能根本没有**：

| 符号表 | 节名 | 节类型 `sh_type` | 说明 |
|---|---|---|---|
| 完整符号表 | `.symtab` | `SHT_SYMTAB` | 包含全部符号，用于链接与调试 |
| 动态符号表 | `.dynsym` | `SHT_DYNSYM` | 仅含动态链接所需的那部分符号 |

许多开发者会把可执行文件中的符号**剥离（strip）**掉以免占用空间，所以文件可能没有任何符号表。解析时优先取 `.symtab`，若不存在则退而取 `.dynsym`。

### Elf64_Sym 结构

在 64 位 ELF 文件中，单个符号的布局由 `Elf64_Sym` 描述：

```cpp
typedef struct {
    Elf64_Word st_name;     // Symbol name (string table offset)
    unsigned char st_info;  // Symbol's type (e.g., function, variable)
                            // and binding (e.g., local, global)
    unsigned char st_other; // Symbol's visibility
    Elf64_Half st_shndx;    // Which section the symbol is defined in
    Elf64_Addr st_value;    // Value of the symbol (e.g., address)
    Elf64_Xword st_size;    // Size of the symbol in bytes
} Elf64_Sym;
```

字段含义：

| 字段 | 类型 | 中文说明 |
|---|---|---|
| `st_name` | `Elf64_Word` | 符号名，即字符串表中的偏移量 |
| `st_info` | `unsigned char` | **打包**了符号的类型（如函数、变量）与绑定（如局部、全局） |
| `st_other` | `unsigned char` | 符号的可见性（visibility） |
| `st_shndx` | `Elf64_Half` | 该符号定义在哪一个节（节索引） |
| `st_value` | `Elf64_Addr` | 符号的值，例如其地址 |
| `st_size` | `Elf64_Xword` | 符号的大小（字节数） |

### 符号类型（STT_*）与绑定（STB_*）

`st_info` 这一个字节里同时编码了「类型」与「绑定」。原书用 `ELF64_ST_TYPE` 宏来取出其中的**类型**比特位。常见的类型包括（以 `STT_*` 常量表示）：

| 类型常量 | 含义 |
|---|---|
| `STT_FUNC` | 该符号代表一个函数 |
| `STT_TLS` | 该符号指向线程局部存储（thread-local storage） |
| 其他 | 变量、ELF 节、文件等种类 |

绑定（binding）则描述符号的「可见性/可覆盖性」，以 `STB_*` 常量表示：

| 绑定常量 | 含义 |
|---|---|
| `STB_LOCAL` | 局部符号，仅在本文件内可见 |
| `STB_GLOBAL` | 全局符号，可被其他文件链接 |
| `STB_WEAK` | **弱符号（weak symbol）**，可被同名的强符号覆盖 |

### 弱符号

多个符号可能拥有相同的名字——例如它们类型不同，或者是可以被覆盖的**弱符号（weak symbol）**。弱符号的特殊之处在于：若链接时存在同名的强符号（全局符号），弱符号会被覆盖；若不存在，则退而使用弱符号。因此按名字查符号时，一个名字可能对应**一组**符号，而非唯一一个。

### 名字改编（name mangling）与解体重排

C++ 支持函数重载与模板，导致「同一个函数名可能对应许多个不同的物理函数」。为此 C++ 的符号名会被**改编（name mangling / mangle）**，以同时携带命名空间、返回类型、函数参数、模板参数等信息。例如 `sdb::elf::build_symbol_maps` 会被改编成 `_ZN3sdb3elf17build_symbol_mapsEv`。该方案定义于 C++ 的 Itanium ABI 之中，可用 `<cxxabi.h>` 里的 `abi::__cxa_demangle` 函数把改编名**解体重排（demangle）**回可读形式。调试器按名字查符号时，往往同时登记「改编名」和「解体重排后的名字」，这样用户输入 `main` 也能匹配到改编后的 `_Z4main...`。

### 按名查址与按址查符

符号表支持两类查询，且每类都为「文件地址」和「虚拟地址」提供重载：

- **按名字查**：通过名字到符号的映射（一个名字可对应多个符号，故用 multimap），返回所有匹配的符号指针。例如按 `"_start"` 查找，可定位到程序入口函数。
- **按地址查**：
  - `get_symbol_at_address`：查找**起始于**给定地址的那个符号；
  - `get_symbol_containing_address`：查找**包含**给定地址的那个符号（例如「当前正在执行的是哪个函数」）。

实现时，为「有地址的符号」（排除文件符号、未定义符号、`STT_TLS` 线程局部符号等）建立「地址范围 → 符号」的映射。由于只关注范围起点，可用 `std::map` 的 `lower_bound` 同时处理「符号恰好起始于该地址」和「符号起始于该地址之前并跨越过它」两种情况：先找第一个起始地址 ≥ 给定地址的表项，若精确匹配则返回；否则回退到前一个表项，检查给定地址是否落在其 `[起点, 起点+大小)` 区间内。

（原书 §符号表解析）

---

## 5.9　调试器实际会用到 ELF 的哪些信息

把前面几节串起来，一个调试器在解析被调试进程相关的 ELF 文件时，实际依赖以下几块信息：

1. **入口点（entry point）**：来自文件头 `e_entry`。它既是程序真正开始执行的地址，也是计算加载偏置的基准。
2. **节范围**：来自节头表的 `sh_addr` 与 `sh_size`。调试器据此判断某个地址落在哪个节内（如 `.text`、`.data`、`.debug_*`），并在文件地址与虚拟地址互转时定位「包含该地址的节」。
3. **符号地址**：来自 `.symtab` / `.dynsym` 与 `Elf64_Sym`。调试器据此把程序计数器（program counter）换算成函数名——例如命中断点时打印出 `(main)`。这要用到 `st_value`（地址）、`st_size`（大小）、`st_name`（字符串表偏移）以及 `ELF64_ST_TYPE(st_info) == STT_FUNC` 的类型判断。
4. **辅助向量（auxv）**：来自内核在 `/proc/<pid>/auxv` 提供、由标识符/值对组成的数组。其中 `AT_ENTRY` 给出「程序真实的入口点」。调试器用它减去文件头 `e_entry`，得到 **load_bias**：

   ```text
   load_bias = auxv[AT_ENTRY] − e_entry
   ```

   随后把 `load_bias` 通知给 ELF 对象（`notify_loaded`），此后所有 file_addr 与 virt_addr 的换算才正确——这在 **PIE + ASLR** 下尤其关键，因为每次运行的基址都不同。

整体数据流是：通过 `AT_ENTRY` 求出 `load_bias` → 把 ELF 符号表里的 file_addr 加上 `load_bias` 得到运行时 virt_addr → 结合节范围判断地址归属、结合符号表把地址解析成函数名。入口点、节范围、符号、auxv 四者环环相扣，共同支撑起调试器「在正确的内存位置停下，并说出它停在了哪个函数」这一核心能力。（原书 §辅助向量、§目标，以及 §符号表解析 末尾的停止原因打印逻辑）
