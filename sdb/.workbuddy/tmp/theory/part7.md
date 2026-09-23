# 第七篇　DWARF 调试信息（上）：编码体系与信息模型

> 本篇内容摘自原书第 12、14、20 章（中译本 `ch12-调试信息.md`、`ch14-源码级断点与单步.md`、`ch20-变量与类型.md`）。

DWARF 是 Linux 上使用的主流调试信息格式。它把二进制文件与其产生的源代码关联起来，让我们能够把机器指令匹配到源代码行、在运行中的被调试进程（inferior）里定位源函数与变量、描述程序中存在的类型，等等。调试器必须能够解读 DWARF，才能执行那些需要理解源代码与机器码之间关系的操作，例如在源文件上设置断点、逐源代码行单步执行。

本篇聚焦 DWARF 4（x64 上主流编译器默认生成 32 位 DWARF），集中讲清三件事：DWARF 如何在 ELF 里落盘（编码体系）、它用来描述程序的信息模型（编译单元、DWARF 信息项、标签、属性、形式）、以及几个最理论化的子领域——类型系统、内联的表达方式。凡是服务于讲清理论的位布局、字段表、编码规则和速查表，一律完整保留。

---

## 7.1　DWARF 是什么

写书时，DWARF 信息有两种格式：32 位和 64 位。一个常见的误解是「为 64 位系统写调试器就必须用 64 位 DWARF」，但 32 位 DWARF 完全能够表示 64 位系统的调试信息，而且大多数编译器默认生成 32 位 DWARF，因为它的表示更紧凑。因此本篇聚焦 32 位 DWARF。

DWARF 标准的不同版本之间并不向后兼容：用于 DWARF 5 的解析器无法解析 DWARF 4、3、2 或 1。这让 DWARF 标准能够演化而不必背负表示上的额外开销，但也带来一个权衡：消费者必须根据给定文件所采用的 DWARF 版本改变自己的行为（有时改动相当大）。DWARF 4 既足够新以教授现代技术，又足够旧，使系统上安装的编译器应当已经支持它。

按设计，DWARF 与 ELF 文件配合良好，但并没有什么能阻止编译器把 DWARF 信息编码进另一种目标文件格式。目标文件只需提供一种方式，把数据存放在一组名字预先定义好的节（section）中，并在它们之间进行交叉引用。换句话说，DWARF 本身不是一种独立的文件格式，而是一组「嵌在 ELF 里的节 + 它们之间的交叉引用约定」。

### 7.1.1　各 `.debug_*` 节的分工

DWARF 4 规定了如下一组节。它们各司其职，彼此通过偏移量相互引用：

| 节 | 说明 |
|---|---|
| `.debug_info` | 核心 DWARF 数据，包含 DWARF 信息项（DIE） |
| `.debug_abbrev` | 用于简化 `.debug_info` 节的缩写（abbreviation） |
| `.debug_aranges` | 一张查找表，用于加速定位与某个地址范围相关的调试信息 |
| `.debug_frame` | 关于如何回溯（unwind）栈的信息；通常为空，因为 SYSV ABI 规定改用 `.eh_frame` 节 |
| `.debug_line` | 机器指令到源代码级指令的映射（行表） |
| `.debug_loc` | 变量所在位置的描述 |
| `.debug_macinfo` | 宏的描述 |
| `.debug_ranges` | DIE 所引用的地址范围 |
| `.debug_str` | 一个被 `.debug_info` 使用的字符串表；格式与 ELF 字符串表相同 |
| `.debug_types` | 类型描述；也可能直接放在 `.debug_info` 节里 |
| `.debug_pubnames` | 全局对象与函数的查找表；属于遗留机制，基本已不再使用 |
| `.debug_pubtypes` | 全局类型的查找表；属于遗留机制，基本已不再使用 |

本篇聚焦于 `.debug_info`、`.debug_abbrev` 和 `.debug_ranges` 节。解析 `.debug_info` 将使我们能够执行诸如「在某个函数名上设置断点」以及「查询当前身处哪个函数之中」这样的操作。符号表对上述操作已经能帮上大半的忙，但它们无法支持像函数内联这样重要的任务。`.debug_info` 节中的某些元素依赖于存放在 `.debug_abbrev` 或 `.debug_ranges` 节中的信息，因此也要一并解析它们以获取必要的数据。

### 7.1.2　层级结构与源码的对应关系

`.debug_info` 节把信息按程序中涉及的每个编译单元（compile unit，CU）分门别类。在 C++ 中，一个编译单元就是一个实现文件（通常以 `.cpp` 为后缀），加上该实现文件中所包含的头文件。对于每个编译单元，`.debug_info` 把所有相关源代码级实体的调试信息表示为一张 DWARF 信息项（DIE）的图。每个 DIE 表示一个单独的程序实体，比如命名空间、变量、函数或参数。

DWARF 把 DIE 组织成一种树形结构；嵌套更深的 DIE 是前面那个嵌套更浅的 DIE 的逻辑子节点。可以用 `dwarfdump` 命令查看文本表示，其中最左列尖括号里的数字，第一个是嵌套层级，第二个是从 `.debug_info` 节开头算起的 DIE 字节偏移。每个 DIE 都有一个标签（tag，例如 `DW_TAG_compile_unit` 或 `DW_TAG_namespace`），用来标识这个 DIE 所表示的源代码程序实体的类型；DIE 把自身的信息存为一个属性（attribute）列表，属性的类型指明了所表达信息的种类（例如 `DW_AT_name` 或 `DW_AT_language`），其后面跟着一个值。

利用这些信息，我们可以重建关于源程序的大量事实。例如从一个编译单元的 `DW_AT_name` 属性得知本次编译涉及了哪个源文件，`DW_AT_language` 属性告诉我们文件用哪种语言写成，`DW_AT_low_pc` / `DW_AT_high_pc` 给出包含该编译单元代码的地址范围，嵌套的 DIE 则描述命名空间、导入声明、`using` 语句等。

以 `dwarfdump` 输出的一个真实片段为例：`DW_TAG_compile_unit` 之下有一个 `DW_TAG_namespace`（名为 `std`），再其下是一个嵌套的 `DW_TAG_namespace`（名为 `__cxx11`），以及一个 `DW_TAG_imported_module`（通常对应一条 `using namespace` 语句）。有意思的是，最后这两个 DIE 指向了**完全相同的源代码位置**——它们的 `DW_AT_decl_file`、`DW_AT_decl_line`、`DW_AT_decl_column` 全都相同。这正对应了 C++11 的**内联命名空间（inline namespace）**特性：程序员声明了一个命名空间，并让它里面的内容对包含它的命名空间可见。片段里还出现了 `DW_AT_low_pc`、`DW_AT_high_pc` 与 `DW_AT_sibling`：`DW_AT_low_pc` / `DW_AT_high_pc` 给出包含该编译单元代码的地址范围，而 `DW_AT_sibling` 则为解析器提供了一种快速定位某个给定 DIE 的**兄弟（sibling）**的办法，而不必去解析它的子节点（本例中兄弟就是偏移 `0x00000125` 处的 DIE）。这种「兄弟指针」正是 7.5.4 所讲遍历优化的数据基础。

---

## 7.2　信息模型：编译单元、DIE 树、tag / attribute / form 三元组

DWARF 描述源程序的信息模型可以归纳为三层嵌套的抽象：

1. **编译单元（CU）**：`.debug_info` 节被拆分成程序中每个编译单元所涉及的信息；每个编译单元以编译单元头开头，随后是它自己的 DIE 树。每个编译单元恰好使用一张缩写表（详见 7.3），但不同的编译单元可以共享同一张表。
2. **DIE 树**：每个编译单元的根节点，就是表示这个编译单元本身的那个 DIE。其余 DIE 是它的后代，构成一棵树。树形结构表达了源代码实体的嵌套关系（命名空间 ⊂ 类 ⊂ 成员，函数 ⊂ 内联实例，等等）。
3. **DIE 内部的三元组**：每个 DIE 由「标签（tag）+ 一组属性（attribute）+ 每个属性的形式（form）」构成。
   - **标签（tag）**：指明这个 DIE 表示哪一类源代码实体，如 `DW_TAG_compile_unit`、`DW_TAG_namespace`、`DW_TAG_subprogram`、`DW_TAG_base_type`。
   - **属性（attribute）**：类型（`DW_AT_*`）+ 值。一个 DIE 不能定义多个同类型的属性（不能有两个名字、两个位置、两个兄弟）。
   - **形式（form，`DW_FORM_*`）**：指明每个属性值是如何编码的（定宽整数、LEB128、地址、字符串、引用、块、表达式……）。同一个属性类型，编译器可以用多种不同形式编码。

关键信息在于：**为什么需要「形式」这一层？** 编译器可以用不同的方式来编码同一个属性类型。例如它既可以把 `DW_AT_high_pc` 编码成一个直接的地址常量，也可以编码成相对同一个 DIE 的 `DW_AT_low_pc` 属性的一个偏移量；并且还可以把这个偏移量编码成 1、2、4、8 字节的整数，或者多字节整数。如果一个地址范围非常小，编译器就可以选择用 8 个字节表示低 PC，然后用单个字节表示高 PC——每个 DIE 省下区区几个字节，但成千上万个 DIE 累积起来就是几千字节。由于编译器能以多种方式编码属性，因此每个属性值都带有一个相关的形式，用来指明它的编码方式。

#### 7.2.1　形式选择的存储权衡（实例）

形式这一层带来的，是贯穿 DWARF 始终的「空间 vs 复杂度」权衡。用一个真实片段可以看清：

```text
DW_TAG_namespace
  DW_AT_name      std <form DW_FORM_string>          ❶
  DW_AT_decl_file 0x00000003 ... <form DW_FORM_data1>
  DW_AT_decl_line 0x00000116   <form DW_FORM_data2>
  DW_AT_decl_column 0x0000000b <form DW_FORM_data1>
  DW_AT_sibling   <0x00000125> <form DW_FORM_ref4>
DW_TAG_namespace
  DW_AT_name      __cxx11 <form DW_FORM_strp>        ❷
  ...（其余属性形式与上者相同）
```

例子里的大多数整数都很小，所以编译器选择用 1 字节和 2 字节整数表示它们（`DW_FORM_data1`、`DW_FORM_data2`）。有趣的是，它把 `std` 这个字符串**直接表示在 DIE 内部**（`DW_FORM_string`）❶，却把 `__cxx11` 编码成了一个**字符串表引用**（`DW_FORM_strp`）❷。原因在于：当 `std` 被编码成以 null 结尾的字符串时占用 4 个字节（每个字符一个字节，再加一个 null 终止符），而 `__cxx11` 则会占用 8 个字节。编译器决定为 `__cxx11` 使用一个 4 字节的字符串表偏移，以在 `.debug_info` 节中省下 4 个字节的存储空间，代价是要求消费者必须去引用 `.debug_str` 节那张字符串表。DWARF 里到处都是这样的权衡：更紧凑的编码，往往需要解析器多走一步间接引用。

实践中，同一个结构相同的 DIE 会大量重复出现（相同的标签、相同的属性类型、相同的形式，只有值不同）。这就是 7.3 要讲的缩写表存在的根本原因。

---

## 7.3　缩写表：为什么需要它、表项结构、LEB128 编码

### 7.3.1　为什么需要缩写表

考虑这样三个 DIE：它们拥有相同的标签、相同的属性类型，以及相同的形式；只有属性值不同。这是一个非常常见的模式，在一个庞大的 `.debug_info` 节里，它会导致海量的、不必要的重复。为了消除这种重复，DWARF 使用了缩写表（abbreviation table）。

下面这个来自真实调试信息的例子直观地说明了重复有多严重：

```text
DW_TAG_imported_declaration
  DW_AT_decl_file                0x00000002 /usr/include/c++/11/cstdio <form DW_FORM_data1>
  DW_AT_decl_line                0x00000062 <form DW_FORM_data1>
  DW_AT_decl_column              0x0000000b <form DW_FORM_data1>
  DW_AT_import                   <0x000003d6> <form DW_FORM_ref4>
DW_TAG_imported_declaration
  DW_AT_decl_file                0x00000002 /usr/include/c++/11/cstdio <form DW_FORM_data1>
  DW_AT_decl_line                0x00000063 <form DW_FORM_data1>
  DW_AT_decl_column              0x0000000b <form DW_FORM_data1>
  DW_AT_import                   <0x0000043d> <form DW_FORM_ref4>
DW_TAG_imported_declaration
  DW_AT_decl_file                0x00000002 /usr/include/c++/11/cstdio <form DW_FORM_data1>
  DW_AT_decl_line                0x00000065 <form DW_FORM_data1>
  DW_AT_decl_column              0x0000000b <form DW_FORM_data1>
  DW_AT_import                   <0x00000477> <form DW_FORM_ref4>
```

注意，这三个 DIE 拥有**完全相同的标签、完全相同的属性类型、完全相同的形式**；只有属性值不同。在一个庞大的 `.debug_info` 节里，这会演变成「荒谬数量级」的、不必要的重复。缩写表的核心思想就是把「标签 + 是否有子节点 + 属性类型与形式的配对列表」抽出来只存一份（放在 `.debug_abbrev`），然后每个 DIE 只存一个指向该抽离项的索引（缩写码）外加自己的属性值。

缩写表的每一项包含：

- 一个**标签（tag）**；
- 一个**指明该 DIE 是否有子节点**的位；
- 一组**属性规范**：每个规范是一个「属性类型 + 形式」的配对。

DIE 随后只需存储一个**指向缩写表的索引（缩写码 abbreviation code）**，再加上自身的属性值。DWARF 把缩写表放在 `.debug_abbrev` 节中。

### 7.3.2　缩写表的存储与标识

`.debug_abbrev` 节包含若干个缩写表。DWARF 用「从 `.debug_abbrev` 节开头算起的字节偏移」来标识每个缩写表，并给每个表项分配一个**缩写码（abbreviation code）**：一个从 1 开始、随表中后续每一项递增的整数。因此整体可用一个「偏移 →（缩写码 → 表项）」的嵌套映射来建模。

不同编译单元通过各自编译单元头里的 `abbrev_offset` 字段，指向它在 `.debug_abbrev` 中的那张表。

### 7.3.3　表项结构

每个缩写表项按如下顺序编码：

1. **缩写码**：一个 ULEB128 整数，用于引用该表项。
2. **标签（tag）**：另一个 ULEB128，编码该表项的标签（例如 `DW_TAG_compile_unit` 映射到 `0x11`）。
3. **是否有子节点的位**：一个单独的位（在二进制里表现为 1 字节，`DW_CHILDREN_yes` = 1 或 `DW_CHILDREN_no` = 0），表明该 DIE 是否拥有子 DIE。这个位方便了 DIE 树形结构的表示。
4. **属性规范列表**：每个规范是一个编码属性类型的 ULEB128，后面跟着一个编码形式的 ULEB128。列表以一个「类型和形式都为 0」的表项作为终止。

对于那些大多数属性与形式都相同、但又有一两个属性不同的 DIE，属性会使用 `DW_FORM_indirect` 这种形式。举例来说，假设大多数属性值能放进单字节整数，但有些需要 2 个字节。`DW_FORM_indirect` 形式让编译器能为这些 DIE 保留同一个缩写表项，同时要求 DIE 自身为任何「离群」的属性以 ULEB128 编码的前缀来提供其实际形式。

### 7.3.4　LEB128 与 ULEB128 变长整数编码规则

由于 DWARF 非常在意内存占用，它力求以尽可能合理的方式高效地编码整数。一个常见的难点是：它必须存储的大多数整数都很小，但又有一些比较大。以 `DW_TAG_compile_unit` 这样的标签为例，标准规定标签的编码最高值为 `0x43`，但保留了 `0x4080` 到 `0xffff` 供编译器实现者自行使用。因此标签通常能放进单个字节，但偶尔也可能需要 2 个字节。DWARF 的回答是 LEB128（Little Endian Base 128，小端序基 128）——一种针对整数的变长编码方案，它试图在尽量减小小整数存储开销的同时，又能编码较大的整数。

**ULEB128（无符号）**：把二进制表示按 7 位一组切分，并在每一组前面加一个 1 位，**只有最高那一组例外——它前面加的是 0 位**。这样一来，一个 LEB128 编码的整数，相对于正常编码该整数所需的每 7 位，要多出 1 位的开销。

把整数 624,485 编码成 ULEB128 的步骤：

1. 把整数编码成二进制：`10011000011101100101`
2. 把数值补齐到 7 位的整数倍：`010011000011101100101`
3. 把数值按 7 位一组切分：`0100110 0001110 1100101`
4. 给每组加上 0 或 1 前缀：`00100110 10001110 11100101`

**SLEB128（有符号）**：方案是先用一个恰好能被 7 整除的位宽、以二进制补码（two's complement）来编码这个整数；然后遵循与无符号整数相同的切分和加前缀流程。

把数字 –123,456 编码成 SLEB128 的步骤：

1. 把 123,456 编码成二进制：`11110001001000000`
2. 把数值补齐到 7 位的整数倍：`000011110001001000000`
3. 把所有位翻反（flip）：`111100001110110111111`
4. 给数值加 1：`111100001110111000000`
5. 把数值按 7 位一组切分：`1111000 0111011 1000000`
6. 给每组加上 0 或 1 前缀：`01111000 10111011 11000000`

LEB128 在 DWARF 标准中无处不在。解码时（即游标要做的事情）：一次读一个字节，去掉这个字节的第一位，把剩下的 7 位移到正确的位置上；当我们读到一个以 0 开头的字节时就停止。SLEB128 的解码与之相似，但如果我们还没有把整个结果整数填满位、且这个数是负数，就必须通过把剩余位都填为 1 来执行符号扩展（sign extension）。

### 7.3.5　DWARF 游标（cursor）模型

为了辅助解析来自各个位置的「形式」，解析器引入一个游标（cursor）类型。游标指向 DWARF 信息中的某个位置，让我们可以轻松地从那个位置访问信息；游标负责解析数据，并推进它所指向的位置。它对外暴露的能力（概念上）包括：

- 固定宽度整数解析：`u8` / `u16` / `u32` / `u64`、以及对应的有符号版本 `s8` / `s16` / `s32` / `s64`；
- 字符串解析：读到下一个 null 终止符为止；
- 变长整数解析：`uleb128()`（ULEB128）、`sleb128()`（SLEB128，含符号扩展）；
- 位置管理与推进：取当前位置、判断是否读完（`finished`）、手动前移（`++cur`、`cur += n`）；
- 形式跳过：`skip_form(form)`，按给定形式把游标向前推进相应的字节数（见 7.5 与 7.6）。

游标是解析器内部的概念工具；它把「从某处读一个 ULEB128、再读一个 64 位整数、再读一个字符串」这类操作表达得直白而紧凑。

---

## 7.4　编译单元头：字段表、DWARF32 vs DWARF64

每个编译单元的 `.debug_info` 数据都以一个**编译单元头（compile unit header）**开头，它描述了该单元的四个重要特征。DWARF 32 与 DWARF 64 的差异首先体现在这个头上。

### 7.4.1　字段表（DWARF 32）

| 字段 | 类型 | 说明 |
|---|---|---|
| `unit_length` | 4 字节无符号整数 | 该编译单元信息的字节大小（**不包含这个字段本身**，但包含头的其余部分） |
| `version` | 2 字节无符号整数 | 该编译单元信息的 DWARF 版本（本书为 4） |
| `abbrev_offset` | 4 字节无符号整数 | 本编译单元的缩写表在 `.debug_abbrev` 节中的起始偏移（传给 `get_abbrev_table`） |
| `address_size` | 1 字节无符号整数 | 系统上一个地址的字节大小（x64 上为 8） |

因此一个 DWARF 32 编译单元头固定为 4 + 2 + 4 + 1 = **11 字节**。根 DIE 位于编译单元数据开头之后 11 字节处。

### 7.4.2　DWARF32 与 DWARF64 的格式差异

DWARF 32 与 DWARF 64 的关键区别在于 `unit_length` 字段的编码：

- **DWARF 32**：`unit_length` 是一个 **32 位**无符号整数。如果它的值恰好是 `0xffffffff`，则这是一个 DWARF 64 单元的标记，而不是真实的 32 位长度。
- **DWARF 64**：以魔数 `0xffffffff` 作为前 4 个字节开头，紧接着是一个 **64 位**无符号整数来表示真正的单元长度。

换句话说，解析器在读到 `unit_length` 后，若发现它是 `0xffffffff`，就知道当前是 DWARF 64 格式，接下来应按 64 位长度、以及相应的 64 位偏移与地址宽度来解读后续字段。本书把自身限制在 DWARF 32，遇到 `size == 0xffffffff` 会直接报错（「Only DWARF32 is supported」）。此外，解析器还会校验 `version == 4` 与 `address_size == 8`，否则同样报错。

需要特别留意：编译单元头里报告的 `unit_length` **不包含 `unit_length` 字段自身**。因此在用「头起始位置 + 长度」来界定一个编译单元的数据边界时，必须把那 4 个字节的 `unit_length` 重新加回去。

---

## 7.5　DIE 的物理编码与遍历

### 7.5.1　DIE 的物理布局

回想 DWARF 把 DIE 编码成一种树形结构。每个编译单元的根节点，就是表示这个编译单元本身的那个 DIE。一个 DIE 在 `.debug_info` 中的二进制布局为：

1. 一个 **缩写码**（ULEB128）—— 指向 `.debug_abbrev` 中对应的表项；
2. 紧随其后的一组**属性值**（每个值按缩写表项规定的形式编码）。

**空 DIE（null entry）**：仅由一个值为 0 的缩写码组成。它不携带任何属性，只用作树的「终止符」。

### 7.5.2　兄弟、子节点与树的编码规则

DIE 是否有子节点，由它的缩写表项里「是否有子节点」这位决定（`DW_CHILDREN_yes` = 1 或 `DW_CHILDREN_no` = 0）。由此推出遍历规则：

- 如果一个 DIE **没有子节点**，那么紧跟在它后面、位于 `.debug_info` 节中的那个 DIE 就是它的**兄弟（sibling）**。
- 如果一个 DIE **有子节点**，那么紧跟在它后面的那个 DIE 就是它的**第一个子节点**；额外的子节点则是第一个子节点的兄弟。
- 为了终止一串兄弟表项，DWARF 使用了一个**空表项（null entry）**，它仅仅由一个值为 0 的缩写码组成。

下图（原书图 12-1）给出一个简化后的 DIE 树编码示意，左侧是 `.debug_info` 中的 DIE 序列，右侧是 `.debug_abbrev` 中对应的缩写表项：

```text
.debug_info                                                  .debug_abbrev

 1                                                          DW_TAG_compile_unit
 "hello_sdb.cpp"                                            DW_CHILDREN_yes
                                                             DW_AT_name

       2                                                   DW_TAG_namespace
       "std"                                               DW_CHILDREN_yes
                                                             DW_AT_name

               "__cxx11"                                   DW_TAG_imported_module
                                                             DW_CHILDREN_no
                                                             DW_AT_decl_file

                     "c++config.h"                         DW_TAG_typedef
                                                             DW_CHILDREN_no
                                                             DW_AT_name


                                     "size_t"
```

其解读如下：

- 根节点（表示编译单元）由缩写码 1 组成，指向 `.debug_abbrev` 的第一个表项，外加一个与缩写表项中 `DW_AT_name` 对应的属性值。因为缩写表项是 `DW_CHILDREN_yes`，所以它有子节点，后面紧跟的那个 DIE 是它的第一个子节点。
- 第二个 DIE 指向第二个缩写表项，表示 `std` 命名空间，同样拥有子节点；它的第一个子节点也指向第二个缩写表项（结构相同），表示 `__cxx11` 命名空间。这个 DIE 唯一的子节点，是对应于 `c++config.h` 头文件的 `DW_TAG_imported_module` DIE。`__cxx11` 命名空间 DIE 的子节点列表以一个仅由缩写码 0 组成的 DIE 作为终止。
- 在 `__cxx11` DIE 的子节点列表终止之后，跟着一个表示 `size_t` typedef 的 DIE。由于一个 0 表项还没有终止 `std` DIE 的子节点列表，所以这个 `size_t` DIE 是 `std` DIE 的一个子节点。最后，两个 0 表项分别终止了 `std` DIE 和编译单元 DIE 的子节点列表。

### 7.5.3　如何跳过一个属性值（form skipping）

解析一个 DIE 时，解析器需要预先算好「下一个 DIE 的位置」以及「本 DIE 每个属性的位置」。为此，它对每个属性按缩写表项规定的形式，**跳过（skip）**该属性值所占的字节。跳过逻辑按形式类别分组：

- **固定宽度形式**：无论内容如何，总是同样大小（例如 `DW_FORM_data1` = 1 字节，`DW_FORM_addr` = `address_size` 字节，x64 上为 8）。
- **LEB128 形式**：`DW_FORM_udata` / `DW_FORM_sdata` / `DW_FORM_ref_udata` 的大小隐含在字节的最高位里，需解析该变长整数才能确定跳过多少。
- **显式带大小的形式**：大小就编码在属性值自身里。`DW_FORM_block1` / `block2` / `block4` 分别用 1/2/4 字节整数给出块大小，`DW_FORM_block` / `DW_FORM_exprloc` 用 ULEB128 给出大小，需要解析该长度后再跳过相应字节。
- **字符串 / 间接形式**：`DW_FORM_string` 是连续非 null 字节后跟一个 null 字节，读到 null 为止（并越过它）；`DW_FORM_indirect` 先读一个 ULEB128 得到实际形式，再按实际形式递归跳过。

跳过的本质是：给定一个形式，游标就把当前位置向前推进「该形式在此处所占的字节数」。这是遍历 DIE 树、在 O(1) 内定位到下一个 DIE 以及各个属性起点的基础。

### 7.5.4　遍历 DIE 树：前序 / 深度遍历规则

由于程序中的 DIE 树都从每个编译单元的根节点开始，解析器通常只把根 DIE 暴露给用户，再提供「取子节点」的能力。树的遍历是**深度优先的前序（preorder）遍历**：

- 访问一个 DIE；
- 若它有子节点，则进入它的第一个子节点（即 `.debug_info` 中紧跟其后的 DIE），递归遍历该子树；
- 子树以空表项终止后，回到该 DIE 的下一个兄弟，继续遍历。

一个实用的优化是 **`DW_AT_sibling` 属性**：编译器可以为一个 DIE 编码一个指向其兄弟的引用。当迭代器在一个「有子节点」的 DIE 上递增、而这个 DIE 又带有 `DW_AT_sibling` 时，解析器可以直接跳到那个兄弟，而不必逐个解析成百上千个嵌套子 DIE——这对庞大的 DIE 树是巨大的性能提升。注意：`DW_AT_sibling` 指向的是「该 DIE 所有子节点之后的那个兄弟」，而不是「第一个子节点」。

---

## 7.6　属性形式 DW_FORM_* 完整清单表

每个 DIE 属性都带有一个形式（`DW_FORM_*`），指明属性值如何编码。下表汇总本书（DWARF 4）涉及的完整形式清单，按编码类别分组。常量名保留原文，中文说明放「说明」列。

### 7.6.1　固定宽度形式（大小恒定）

| 形式 | 大小 / 编码 | 说明 |
|---|---|---|
| `DW_FORM_flag_present` | 0 字节 | 标志，总是表示「属性存在」，因此不占任何存储字节 |
| `DW_FORM_flag` | 1 字节 | 标志：单字节，1 表示属性存在、0 表示不存在 |
| `DW_FORM_data1` | 1 字节 | 固定宽度的常量整数，1 字节 |
| `DW_FORM_data2` | 2 字节 | 固定宽度的常量整数，2 字节 |
| `DW_FORM_data4` | 4 字节 | 固定宽度的常量整数，4 字节 |
| `DW_FORM_data8` | 8 字节 | 固定宽度的常量整数，8 字节 |
| `DW_FORM_addr` | `address_size` 字节 | 机器地址，宽度等于系统地址字节大小（x64 上为 8） |
| `DW_FORM_ref1` | 1 字节 | 编译单元局部引用：1 字节偏移，相对于当前编译单元头开头 |
| `DW_FORM_ref2` | 2 字节 | 编译单元局部引用：2 字节偏移，相对于当前编译单元头开头 |
| `DW_FORM_ref4` | 4 字节 | 编译单元局部引用：4 字节偏移，相对于当前编译单元头开头 |
| `DW_FORM_ref8` | 8 字节 | 编译单元局部引用：8 字节偏移，相对于当前编译单元头开头 |
| `DW_FORM_ref_addr` | 4 字节（DWARF 32） | 全局引用：4 字节偏移，指向 `.debug_info` 节中的任意位置（可跨编译单元） |
| `DW_FORM_sec_offset` | 4 字节（DWARF 32） | 节偏移：4 字节，指向 `.debug_info` 或 `.debug_str` 之外的某个节 |
| `DW_FORM_strp` | 4 字节（DWARF 32） | 字符串引用：4 字节偏移，指向 `.debug_str` 节中字符串所在位置 |

### 7.6.2　LEB128 形式（大小隐含在字节最高位）

| 形式 | 编码 | 说明 |
|---|---|---|
| `DW_FORM_udata` | ULEB128 | 无符号常量整数，按 ULEB128 编码 |
| `DW_FORM_sdata` | SLEB128 | 有符号常量整数，按 SLEB128 编码 |
| `DW_FORM_ref_udata` | ULEB128 | 编译单元局部引用：以 ULEB128 编码的偏移，相对于当前编译单元头开头 |

### 7.6.3　显式带大小的形式（大小编码在值自身里）

| 形式 | 大小前缀 | 说明 |
|---|---|---|
| `DW_FORM_block1` | 1 字节 | 数据块：先 1 字节长度，后跟数据 |
| `DW_FORM_block2` | 2 字节 | 数据块：先 2 字节长度，后跟数据 |
| `DW_FORM_block4` | 4 字节 | 数据块：先 4 字节长度，后跟数据 |
| `DW_FORM_block` | ULEB128 | 数据块：先 ULEB128 长度，后跟数据 |
| `DW_FORM_exprloc` | ULEB128 | DWARF 表达式（用于计算变量位置等）：先 ULEB128 给出表达式大小，后跟表达式字节 |

### 7.6.4　字符串与间接形式

| 形式 | 编码 | 说明 |
|---|---|---|
| `DW_FORM_string` | 内嵌以 null 结尾的字符串 | 直接内嵌在 DIE 中的、以 null 结尾的字符串（连续非 null 字节 + 一个 null 字节） |
| `DW_FORM_indirect` | ULEB128 + 实际形式的值 | 间接形式：先读一个 ULEB128 给出它实际的形式，其后跟着以该实际形式编码的属性值 |

> 说明：以上为本书（DWARF 4）覆盖的形式全集。DWARF 5 引入的 `DW_FORM_strx`、`DW_FORM_addrx` 等以查找表索引表示字符串 / 地址的形式，不在本书讨论范围（原书聚焦 DWARF 4）。

---

## 7.7　类型系统：类型 DIE 与成员布局

DWARF 用 DIE 来表达类型。不同的 DIE 标签（tag）适用于不同类型的类别。类型 DIE 通常通过它们的 `DW_AT_type` 属性互相引用，从而构成一棵「类型树」。例如 C++ 声明 `const int* const i;` 在 DWARF 中表示为如下一组相互引用的 DIE：

```text
<0x0000002e>    DW_TAG_variable
                                    DW_AT_name                     i
                                    DW_AT_type                     <0x00000042>
<0x00000042>    DW_TAG_const_type
                                    DW_AT_type                     <0x00000047>
<0x00000047>    DW_TAG_pointer_type
                                    DW_AT_byte_size                0x00000008
                                    DW_AT_type                     <0x0000004d>
<0x0000004d>    DW_TAG_const_type
                                    DW_AT_type                     <0x00000053>
<0x00000053>    DW_TAG_base_type
                                    DW_AT_byte_size                0x00000004
                                    DW_AT_encoding                 DW_ATE_signed
                                    DW_AT_name                     int
```

变量 `i` 的 DIE 指向 `0x42` 处的 `DW_TAG_const_type` DIE，它再引用指针类型 DIE，指针类型再引用第二个 `DW_TAG_const_type` DIE，最终引用到 `int` 基础类型 DIE。

### 7.7.1　类型 DIE 标签清单

| 标签 | 含义 |
|---|---|
| `DW_TAG_base_type` | 语言内建类型，如 `int`、`float`、`char` |
| `DW_TAG_unspecified_type` | 不指名具体类型的「类型」，C++ 中用于 `auto`、`decltype(auto)`、`decltype(nullptr)` |
| `DW_TAG_const_type` | const 限定类型 |
| `DW_TAG_pointer_type` | 指针类型 |
| `DW_TAG_ptr_to_member_type` | C++ 指向成员的指针（pointer-to-member）类型 |
| `DW_TAG_reference_type` | 左值引用类型（T&） |
| `DW_TAG_rvalue_reference_type` | 右值引用类型（T&&） |
| `DW_TAG_volatile_type` | volatile 限定类型 |
| `DW_TAG_typedef` | typedef 或类型别名（例如 `using T = int;`） |
| `DW_TAG_array_type` | 数组类型（可能是多维的） |
| `DW_TAG_class_type` | 用 `class` 关键字定义的类 |
| `DW_TAG_structure_type` | 用 `struct` 关键字定义的结构体 |
| `DW_TAG_union_type` | 联合体类型 |
| `DW_TAG_subrange_type` | 数组每一维的边界描述（作为 `DW_TAG_array_type` 的子 DIE） |
| `DW_TAG_member` | 类 / 联合体 / 结构体的成员（作为 `DW_TAG_class_type` 等的子 DIE） |
| `DW_TAG_variable` | 变量（通过其 `DW_AT_type` 指向类型 DIE） |

### 7.7.2　基础类型与编码

基础类型有一个名字、一个大小（编码为 `DW_AT_byte_size` 或 `DW_AT_bit_size` 属性），以及一个编码（encoding），编码由 `DW_AT_encoding` 属性给出，取值如下：

| `DW_ATE_*` 编码 | 含义 |
|---|---|
| `DW_ATE_boolean` | 布尔类型 |
| `DW_ATE_float` | 浮点类型（包括 `double` 和 `long float`） |
| `DW_ATE_signed` | 有符号整数类型 |
| `DW_ATE_signed_char` | 有符号字符类型；在 x64 上包含 `char` 和 `signed char`（尽管它们是不同类型） |
| `DW_ATE_unsigned` | 无符号整数类型 |
| `DW_ATE_unsigned_char` | 无符号字符类型 |
| `DW_ATE_UTF` | Unicode 字符类型；在 C++17 中用于 `char16_t` 和 `char32_t` |

### 7.7.3　数组类型

数组 DIE 有一个 `DW_AT_type` 属性，给出数组元素的类型，还有类型为 `DW_TAG_subrange_type` 的**子 DIE**，用于指定数组每一维的边界：第一个子 DIE 指定第一维的边界，第二个子 DIE 指定第二维的边界，依此类推。这些子 DIE 带有 `DW_AT_upper_bound` 属性，给出该维最大的有效下标（即「该维大小减一」）。例如 `int my_ints[3][5];` 生成如下 DIE 子树：

```text
DW_TAG_array_type
    DW_AT_type        (0x0000004b "int")

    DW_TAG_subrange_type
        DW_AT_type    (0x00000044 "long unsigned int")
        DW_AT_upper_bound     (0x02)

    DW_TAG_subrange_type
        DW_AT_type    (0x00000044 "long unsigned int")
        DW_AT_upper_bound     (0x04)
```

元素的类型是 `int`，所以数组类型的 `DW_AT_type` 指向 int 基础类型 DIE。该 DIE 有两个子 DIE，给出数组两维的上界（2 与 4，即大小为 3 与 5）。C++ 中数组下标类型为 `std::size_t`，在 x64 上就是 `long unsigned int`，所以子范围 DIE 的 `DW_AT_type` 指向 `long unsigned int` 的 DIE。

### 7.7.4　类、结构体与联合体：成员布局

DWARF 用 `DW_TAG_member` 子 DIE 来描述类类型和联合体类型的成员。这些 DIE 通常带有：

- `DW_AT_name`：成员的名字；
- `DW_AT_type`：引用该成员的类型 DIE；
- `DW_AT_data_member_location`：给出该成员在外层对象中的字节偏移。

例如：

```text
DW_TAG_structure_type
    DW_AT_name      ("cat")
    DW_AT_byte_size (0x10)

    DW_TAG_member
        DW_AT_name    ("name")
        DW_AT_type    (0x00000072 "const char *")
        DW_AT_data_member_location    (0x00)
    DW_TAG_member
        DW_AT_name    ("age")
        DW_AT_type    (0x00000043 "int")
        DW_AT_data_member_location    (0x08)
```

`name` 成员是第一个成员，位于字节偏移 0；它大小为 8 字节，因此 `age` 从偏移 8 开始。`DW_AT_data_member_location` 已经把对象内部的任何填充（padding）都考虑在内，所以引用这个属性总是比简单地把前面各成员的大小加起来更准确。外层类型自身的整体大小则由 `DW_AT_byte_size` 给出（上例中的 `0x10`）。

### 7.7.5　位域（bitfield）的表达

位域是 C++ 的一个特性，它允许整型占用不在字节边界上对齐的若干比特，通常用于把数据打包得非常紧凑。考虑：

```cpp
struct cat {
    const char* name;
    std::uint8_t age : 5;
    std::uint8_t color : 3;
};
```

这里 `age` 和 `color` 分别占用 5 位和 3 位。DWARF 有两种方式编码这个事实，其中一种在 DWARF 4 中已被弃用，但编译器有时仍会输出。

**（1）已弃用的方式：使用 `DW_AT_bit_offset`**

```text
DW_TAG_member
    DW_AT_name                  age
    DW_AT_byte_size             0x00000001
    DW_AT_bit_size              0x00000005
    DW_AT_bit_offset            0x00000003
    DW_AT_data_member_location 8
```

`DW_AT_bit_offset` 存储的是：对齐后的存储空间（其大小由 `DW_AT_byte_size` 给出）的**最高有效位**，与该数据最高有效位之间的距离（以比特为单位）。这对小端序（little-endian）机器来说很别扭，因为该属性表达的是「从存储末尾到数据末尾」的距离，你需要做额外的计算才能找到数据的起始位置。

**（2）推荐的方式：使用 `DW_AT_data_bit_offset`**

```text
DW_TAG_member
    DW_AT_name                   age
    DW_AT_bit_size               0x00000005
    DW_AT_data_bit_offset        64
DW_TAG_member
    DW_AT_name                   color
    DW_AT_bit_size               0x00000003
    DW_AT_data_bit_offset        69
```

`DW_AT_data_bit_offset` 存储的是：**从外层类型起点到数据起点之间的距离（以比特为单位）**。这两种编码位域的方式都要处理。位域成员通常不再给出 `DW_AT_data_member_location`，而是改用 `DW_AT_data_bit_offset` 描述其比特级起点，并用 `DW_AT_bit_size` 描述占用位数。

成员布局相关属性小结：

| 属性 | 作用 |
|---|---|
| `DW_AT_byte_size` | 类型或成员的整体大小（字节） |
| `DW_AT_bit_size` | 位域成员占用的位数 |
| `DW_AT_bit_offset` | （已弃用）存储最高有效位到数据最高有效位的距离（比特），小端序下不便 |
| `DW_AT_data_bit_offset` | （推荐）从外层类型起点到数据起点的比特距离 |
| `DW_AT_data_member_location` | 成员在外层对象中的字节偏移（复杂情形可为 DWARF 表达式 / 块） |
| `DW_AT_encoding` | 基础类型的编码（见 7.7.2 表） |

### 7.7.6　成员指针类型

成员指针（member pointer）是 C++ 中一个不常用的特性，让你可以间接引用某个类型的成员数据或成员函数。它用 `DW_TAG_ptr_to_member_type` 标签表达，并通常通过 `DW_AT_type`（指向被指向成员的类型）等属性描述。成员指针并不指向某个具体类实例的成员；它们必须作用于一个类实例，才能提取出该实例相关的成员。

---

## 7.8　内联的 DWARF 表达

### 7.8.1　内联给调试带来的难题

函数内联（function inlining）是一种编译器优化，它把对某个函数的调用替换成该函数本身的函数体——编译器不再生成一条指向待跳转代码的调用指令，而是把函数体复制到调用点。内联会增大代码体积，但省掉了一次函数调用的开销（函数序言 prologue 与函数尾声 epilogue），并让编译器能对外层函数的语境下的 callee 做更激进的优化。即便在通常不做优化的调试构建里，编译器也会内联一些函数（例如被标记为 `always_inline` 的函数），以及某些函数模板特化。

内联会给调试器带来麻烦，因为它模糊了函数之间的边界。设想程序计数器（PC）指向内联后的 `call_puts` 函数第一行的那条调用指令。我们应该向用户报告说正处于 `main` 里，还是 `call_puts` 里？从逻辑上讲，那条机器码指令**同时属于这两个函数**。

调试器遵循的模型是：当程序停在内联函数顶部的指令上时，调试器应当维持「那里存在一条真正的函数调用指令」这种假象——它显示**调用方（caller）**的源代码；然后，如果用户单步进入（step in）这个函数调用，再显示**被调用方（callee）**的源代码。即使实际上 PC 根本没有移动，调试器也要在不存在调用的地方，营造出常规调用的假象（逐层深入：`main` → `c` → `b` → `a`）。

内联还会影响单步跳出（step out）、在函数入口处下断点等操作，因此调试器必须构建设施来识别内联函数并追踪它们的状态。

用一个多层内联的例子可以看清这套假象的运作方式。有如下调用链：`main` 调用 `c`，`c` 调用 `b`，`b` 调用 `a`，`a` 调用 `puts`，而 `a`、`b`、`c` 都被标记为 `always_inline`：

```cpp
__attribute__((always_inline)) void a() { std::puts("Hello"); }
__attribute__((always_inline)) void b() { a(); }
__attribute__((always_inline)) void c() { b(); }
int main() { c(); }
```

如果用户在 `main` 上设了断点并 `continue`，调试器应当报告程序停在 `main` 里：

```text
sdb> break set main
sdb> c
Process 937 stopped with signal TRAP at 0x5555555551a2,
force_inline.cpp:4 (main) (breakpoint 1)
  17 int main() {
> 18     c();
  19 }
```

由于编译器内联了 `a`、`b`、`c`，紧跟在 `main` 函数序言之后的第一条指令在技术上同时也属于那几个函数。但是，调试器应当假装执行只发生在 `main` 内部。如果用户随后在函数调用处做一次源码级单步进入，调试器应当假装程序状态发生了变化、现在执行已经到了 `c` 里面——尽管实际上它不需要执行任何指令就能到达那里：

```text
sdb> step
Process 937 stopped with signal TRAP at 0x5555555551a2,
force_inline.cpp:4 (main) (single step)
  12 __attribute__((always_inline))
  13 void c() {
> 14     b();
  15 }
```

注意**程序计数器（0x5555555551a2）并没有改变**，但调试器现在显示执行位于 `c` 内部。如果用户再单步一次，执行应该进入 `b`；再一步进入 `a`——同样，程序计数器始终不变。调试器在不存在调用的地方，营造出了常规调用的假象。要支撑这一切，调试器必须能针对给定的 PC 取回「内联函数栈」（例如偏移 `0x116b` 应当推算出我们正处在被内联进 `main` 的 `call_puts` 内部），并应对任意深度的内联链。这套设施正依赖 7.8.2、7.8.3 所描述的 DIE 结构。

### 7.8.2　抽象实例与具体实例

DWARF 用带有 `DW_TAG_inlined_subroutine` 标签的 DIE 来表示一次内联。关键的建模概念是**抽象实例（abstract instance）**与**具体实例（concrete instance）**：

- **抽象实例**：被内联函数本身的 `DW_TAG_subprogram` DIE（描述该函数的名字、参数、返回类型等共享信息）。
- **具体实例**：在调用方函数体内生成的 `DW_TAG_inlined_subroutine` DIE，代表「这一次把该函数内联进来的具体副本」。

二者通过 **`DW_AT_abstract_origin`** 属性关联：具体实例的 `DW_AT_abstract_origin` 引用了被内联函数的抽象实例（即那个 `DW_TAG_subprogram` DIE）。具体实例的 `DW_AT_low_pc` / `DW_AT_high_pc` 则给出这一次内联代码所占据的程序计数器范围。

例如 `call_puts` 被内联进 `main` 时，DWARF 大致如下：

```text
DW_TAG_subprogram
  DW_AT_name      ("main")
  DW_AT_low_pc     (0x0000000000001163)
  DW_AT_high_pc    (0x0000000000001182)
  DW_AT_sibling    (0x00000744)

  DW_TAG_inlined_subroutine
    DW_AT_abstract_origin (0x00000744 "call_puts")
    DW_AT_low_pc (0x000000000000116b)
    DW_AT_high_pc (0x000000000000117b)
    DW_AT_call_file       ("test/targets/force_inline.cpp")
    DW_AT_call_line       (9)
    DW_AT_call_column     (0x0e)
```

`main` 函数的 DIE 有一个子节点，代表那个被内联的 `call_puts`。这个子 DIE 的 `DW_AT_abstract_origin` 属性引用了被内联函数 `call_puts` 的 `DW_TAG_subprogram` DIE（上例中位于 `0x744`），`DW_AT_low_pc` / `DW_AT_high_pc` 告诉我们内联代码的 PC 范围（此处为 `0x116b`–`0x117b`）。

### 7.8.3　调用点属性

为了能够把一个具体内联实例回溯到它是「从哪个源码位置被调用」的，`DW_TAG_inlined_subroutine` DIE 携带一组**调用点（call site）属性**：

| 属性 | 含义 |
|---|---|
| `DW_AT_abstract_origin` | 指向被内联函数的抽象实例（`DW_TAG_subprogram` DIE） |
| `DW_AT_low_pc` | 这一次内联副本的起始 PC |
| `DW_AT_high_pc` | 这一次内联副本的结束 PC |
| `DW_AT_call_file` | 发起这次内联调用的源文件 |
| `DW_AT_call_line` | 发起这次内联调用的源行 |
| `DW_AT_call_column` | 发起这次内联调用的源列 |

这些属性让调试器能够：给定某个 PC，先找到覆盖它的具体内联实例，再顺着 `DW_AT_abstract_origin` 找到被内联函数本身，并顺着 `DW_AT_call_file` / `DW_AT_call_line` / `DW_AT_call_column` 找到这次内联发生在调用方的哪个源码位置。对多层内联链（`main` → `c` → `b` → `a`），调试器依次向上回溯每一层具体实例，就能重建出一个任意深度的「内联函数栈」。

### 7.8.4　为什么一个源码位置会对应多个机器地址

内联的核心后果是：**同一个源码位置会在机器码里出现多次**。因为内联是把函数体「复制」到每一个调用点，所以被内联函数里的某一行源代码，会在每个 call site 各生成一份机器指令副本——它们拥有各不相同的机器地址。反过来，某一个机器地址（内联副本里的那条指令）在逻辑上「同时属于」调用方和被调用方，这正是 7.8.1 中「PC 没动却要报告进入不同函数」的根源。调试器正是依赖 7.8.2、7.8.3 的 DIE 结构，才能在这多对多的映射里维持一个一致、符合用户直觉的源码级调试视图。

---

## 7.9　常用 DW_TAG_* 与 DW_AT_* 速查表

下表汇总本篇各章出现的标签、属性与编码常量，供查表使用。所有常量名保留原文。

### 7.9.1　常用 DW_TAG_* 标签

| 标签 | 含义 |
|---|---|
| `DW_TAG_compile_unit` | 编译单元（CU 根 DIE） |
| `DW_TAG_namespace` | 命名空间 |
| `DW_TAG_imported_module` | 导入的模块（通常对应 `using namespace`） |
| `DW_TAG_imported_declaration` | 导入的声明（通常对应 `using X`） |
| `DW_TAG_subprogram` | 子程序（函数） |
| `DW_TAG_inlined_subroutine` | 内联的具体实例 |
| `DW_TAG_variable` | 变量 |
| `DW_TAG_base_type` | 基础类型 |
| `DW_TAG_unspecified_type` | 未指名具体类型的类型（auto 等） |
| `DW_TAG_const_type` | const 限定类型 |
| `DW_TAG_volatile_type` | volatile 限定类型 |
| `DW_TAG_pointer_type` | 指针类型 |
| `DW_TAG_reference_type` | 左值引用类型 |
| `DW_TAG_rvalue_reference_type` | 右值引用类型 |
| `DW_TAG_ptr_to_member_type` | 指向成员的指针类型 |
| `DW_TAG_typedef` | typedef / 类型别名 |
| `DW_TAG_array_type` | 数组类型 |
| `DW_TAG_subrange_type` | 数组某一维的边界 |
| `DW_TAG_class_type` | 类类型 |
| `DW_TAG_structure_type` | 结构体类型 |
| `DW_TAG_union_type` | 联合体类型 |
| `DW_TAG_member` | 类 / 结构体 / 联合体的成员 |

### 7.9.2　常用 DW_AT_* 属性

| 属性 | 含义 |
|---|---|
| `DW_AT_name` | 名字 |
| `DW_AT_language` | 源语言（如 `DW_LANG_C_plus_plus`） |
| `DW_AT_producer` | 生成该调试信息的编译器 |
| `DW_AT_comp_dir` | 编译目录 |
| `DW_AT_low_pc` | 起始 PC |
| `DW_AT_high_pc` | 结束 PC（或相对 `DW_AT_low_pc` 的偏移） |
| `DW_AT_stmt_list` | 关联的行表（`DW_AT_stmt_list`）在 `.debug_line` 中的偏移 |
| `DW_AT_sibling` | 指向兄弟 DIE 的引用 |
| `DW_AT_type` | 指向类型 DIE 的引用 |
| `DW_AT_decl_file` | 声明所在的源文件 |
| `DW_AT_decl_line` | 声明所在的源行 |
| `DW_AT_decl_column` | 声明所在的源列 |
| `DW_AT_import` | 导入所指向的 DIE |
| `DW_AT_export_symbols` | 是否导出符号（如内联命名空间） |
| `DW_AT_external` | 是否为外部可见符号 |
| `DW_AT_byte_size` | 字节大小 |
| `DW_AT_bit_size` | 位域位数 |
| `DW_AT_bit_offset` | （已弃用）位偏移 |
| `DW_AT_data_bit_offset` | （推荐）从类型起点起的比特偏移 |
| `DW_AT_data_member_location` | 成员在外层对象中的字节偏移 |
| `DW_AT_encoding` | 基础类型编码（`DW_ATE_*`） |
| `DW_AT_upper_bound` | 数组某维的上界（大小减一） |
| `DW_AT_frame_base` | 帧基址（DWARF 表达式，如 `DW_OP_call_frame_cfa`） |
| `DW_AT_abstract_origin` | 指向抽象实例（被内联函数） |
| `DW_AT_call_file` | 内联调用点所在文件 |
| `DW_AT_call_line` | 内联调用点所在行 |
| `DW_AT_call_column` | 内联调用点所在列 |
| `DW_AT_GNU_all_tail_call_sites` | （GNU 扩展）标记所有尾调用点 |

### 7.9.3　基础类型编码 DW_ATE_* 与语言常量

| 常量 | 含义 |
|---|---|
| `DW_ATE_boolean` | 布尔类型 |
| `DW_ATE_float` | 浮点类型 |
| `DW_ATE_signed` | 有符号整数 |
| `DW_ATE_signed_char` | 有符号字符 |
| `DW_ATE_unsigned` | 无符号整数 |
| `DW_ATE_unsigned_char` | 无符号字符 |
| `DW_ATE_UTF` | Unicode 字符 |
| `DW_LANG_C_plus_plus` | 源语言为 C++ |

---

*本篇为《sdb 理论基础手册》第七篇（上），聚焦 DWARF 的编码体系与信息模型。DWARF 的另一个半壁江山——行表（`.debug_line`）、位置描述（`.debug_loc`）与栈回溯（CFI）——将在后续篇章展开。*
