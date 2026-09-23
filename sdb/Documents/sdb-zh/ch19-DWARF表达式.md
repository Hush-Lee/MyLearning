## 第 19 章　DWARF 表达式

> 本章对应原书第 553–590 页。

**图 19-0：章节题图**

```
DWARF EXPRESSIONS
        A figure
        of speech
      guiding you
      to the forest.
```

我们目前写好的 DWARF 解析器能够定位函数，却还无法定位变量。找到函数相当容易，因为它们在程序运行的整个生命周期里都从二进制文件加载到内存中的同一个位置；而变量则要飘忽得多：它们在函数的某一段可能存放在寄存器里，之后为了腾出寄存器去做别的事而移到栈上，然后再搬回寄存器。此外，正如你在第 16 章学到的，定位当前函数的栈帧也并非易事，这进一步增加了定位变量的难度。

DWARF 表达式提供了一种机制，让编译器能够为「如何在运行时定位变量」编码出任意复杂的方案。它们用一种自定义的二进制方案编码，维护一个值栈，每条指令都以某种方式操作这个栈：把值压入栈、从栈中弹出值、把栈顶的两个值相加，等等。

这门语言足够强大，你可以用它完成任何算法计算。我们把具备这种性质的语言称为图灵完备（Turing-complete），以纪念早期计算机科学家 Alan Turing。你大概没想到，为了定位一个变量，居然要去写一个图灵完备编程语言的解释器，但我保证它不会太难。在本章里，你将实现一个 DWARF 表达式的解释器，并为你的调试器添加读取全局变量的基础支持。


### DWARF 表达式的分类

在深入细节之前，我们先看几个 DWARF 表达式的例子：

```
DW_OP_reg3
DW_OP_fbreg -50
DW_OP_bregx 54 32 DW_OP_deref
DW_OP_reg3 DW_OP_piece 4 DW_OP_reg10 DW_OP_piece 2
```

每一行代表一个表达式。第一个表示值存放在 DWARF ID 为 3 的寄存器里；第二个表示值存放在距帧基址（frame base）字节偏移为 –50 的位置，帧基址是你在第 16 章学过的规范帧地址（CFA）的另一个叫法。第三个表达式表示，值所存储的地址位于寄存器 54 的内容加上 32 字节偏移处。最后一个表达式表示，寄存器 3 存放该对象的前 4 字节，寄存器 10 存放最后的 2 字节。

这些 DWARF 表达式位于编码位置的 DIE 属性里。对变量而言，这就是代表该变量的 `DW_TAG_variable` 或 `DW_TAG_formal_parameter` DIE 中的 `DW_AT_location` 属性。

本节我将详细介绍 DWARF 表达式的分类，如图 19-1 所示。

**图 19-1：DWARF 表达式的分类**

```
                      DWARF 表达式

       单一位置描述               位置列表

         简单          复合

    地址    寄存器     隐含      空
```

一个 DWARF 表达式编码的要么是单一位置描述（single location description），要么是位置列表（location list）。单一位置描述定位在其整个生命周期中使用单一地址的变量，而位置列表则定位那些位置随程序计数器当前值而变化的变量。位置列表由多个单一位置描述组成，并附带它们各自生效的程序计数器值范围。


#### 单一位置描述

单一位置描述有两种类型：简单位置描述（simple location description）和复合位置描述（composite location description）。简单位置描述定位存放在一个连续块中的变量（例如单个寄存器或一段连续的内存区域），而复合位置描述定位那些存储分散在多个区域之间的变量（例如两个成员分别位于不同寄存器中的结构体）。复合位置描述由两个或更多简单位置描述组成，每个都附带存储在该位置的数据的大小。

一个表达式有时显式声明其类型；否则，我们可以从上下文中推导出来。目前只需知道，DWARF 用 `DW_FORM_exprloc` 这种形式编码单一位置描述，它是一个 ULEB128，保存表达式的字节大小，后面跟着表达式的数据；而位置列表则用 `DW_FORM_sec_offset` 这种形式编码，它是一个指向 `.debug_loc` 节的偏移量，该节存储了位置列表的数据。

DWARF 使用一系列操作栈上值的表达式指令来编码单一位置描述，而单个位置的类型取决于表达式中使用的指令种类。如果一个表达式使用了 `DW_OP_piece` 或 `DW_OP_bit_piece` 指令，它就表示一个复合位置描述；否则，它表示一个简单位置描述。


#### 简单位置描述

简单位置描述本身又有多个类别：

- **寄存器（Register）** 由单条指令组成，指定存放相关变量的寄存器。DWARF ID 在 0 到 31（含）之间的寄存器用 `DW_OP_reg0` 到 `DW_OP_reg31` 之间的操作码编码。也就是说，操作码 `DW_OP_reg0` 表示变量存放在 DWARF ID 为 0 的寄存器中，操作码 `DW_OP_reg15` 表示它存放在 DWARF ID 为 15 的寄存器中，依此类推。DWARF ID 超出该范围的寄存器用操作码 `DW_OP_regx` 编码，它带有一个 ULEB128 操作数，给出存放变量的寄存器的 DWARF ID。但是，如果表达式处于调用帧信息上下文中（无论是在 `.eh_frame` 节中，还是在 `DW_AT_frame_base` 属性里），那么这些操作码就转而用于通过计算得到一个地址位置描述——做法是把相关寄存器的值压入栈。

- **隐含（Implicit）** 表示变量没有存储位置；表达式计算出变量的值。隐含位置描述可以用两种方式之一来编码位置。最简单的是用 `DW_OP_implicit_value` 操作码，它带一个 ULEB128 参数，给出变量数据的长度，后面跟着一块该大小的数据块，编码数据本身。更复杂的方案是使用那些用于表示地址位置描述时的栈操作操作码，然后用 `DW_OP_stack_value` 操作码结束 DWARF 表达式，该操作码表示栈顶的值是变量的实际值，而不是它的地址。

- **地址（Address）** 表示变量位于由表达式计算出的地址处。所有不使用前面提到的那些操作码的非空 DWARF 表达式，编码的都是地址位置描述。在 DWARF 表达式的所有指令执行完毕之后，栈顶的值给出变量的地址。

- **空（Empty）** 一个空位置描述。如果一个 DWARF 表达式的长度为 0，它就表示一个空位置描述，意味着被描述的变量的地址和内容都未知。这通常发生在编译器把某个变量优化掉的时候。


#### 复合位置描述

DWARF 把复合位置描述编码为一系列简单位置描述，每个都以单个 `DW_OP_piece` 或 `DW_OP_bit_piece` 操作码结尾。`DW_OP_piece` 操作码带一个 ULEB128 操作数，给出由它前面的简单位置描述所指定的位置处存储数据的字节大小。`DW_OP_bit_piece` 操作码有两个操作数：一个 ULEB128 给出数据的 bit 大小（不是字节大小），另一个 ULEB128 给出相对于前面简单位置描述所给位置的 bit 偏移，数据就存储在该偏移处。你会主要发现 `DW_OP_bit_piece` 操作码用于带有位域成员的类型。


### 执行简单位置描述

我们来编写代码，解析并执行简单位置描述。我们将创建一个 `sdb::dwarf_expression` 类型来表示这些描述，并能对它们求值。


#### 定义结果类型

首先定义一些类型，表示简单位置描述求值后可能出现的各种结果。把下面的代码添加到 `sdb/include/libsdb/dwarf.hpp`，放在 `sdb::attr` 的定义之前：

```cpp
namespace sdb {
    class dwarf;
    class dwarf_expression {

public:
        struct address_result {
            virt_addr address;
        };
        struct register_result {
            std::uint64_t reg_num;
        };
        struct data_result {
            span<const std::byte> data;
        };
        struct literal_result {
            std::uint64_t value;
        };
        struct empty_result {};
        using simple_location = std::variant<
            address_result, register_result,
            data_result, literal_result, empty_result>;

        struct pieces_result {
            struct piece {
                simple_location location;
                std::uint64_t bit_size;
                std::uint64_t offset = 0;
            };
            std::vector<piece> pieces;
        };
        using result = std::variant<simple_location, pieces_result>;
    };
}
```

我们创建了 `address_result`、`register_result` 和 `empty_result` 这几个类型，它们分别对应地址、寄存器和空位置描述。`data_result` 和 `literal_result` 这两个类型，对应编码隐含位置描述的两种不同方式：`data_result` 用于 `DW_OP_implicit_value` 操作码（它保存的数据大小可变），而 `literal_result` 用于 `DW_OP_stack_value` 操作码，在 x64 上其结果始终是 64 位大小。我们定义了一个 `simple_location` 类型别名，它是所有可能出现的简单位置描述类型的 `std::variant`。

接着我们创建了 `pieces_result` 类型，它保存一个分片（piece）描述的向量，每个分片描述都保存一个位置、数据的 bit 大小，以及数据真正存储于其中的、相对该位置成员起始处的 bit 偏移。我们可以用同一个类型来表示 `DW_OP_piece` 与 `DW_OP_bit_piece` 两种操作码的结果，因为 `DW_OP_piece <字节大小>` 等价于 `DW_OP_bit_piece (<字节大小>*8) 0`。


#### 求值表达式

接下来，我们添加数据成员、一个构造函数，以及一个 `eval` 成员函数，该函数将对表达式求值并返回结果：

```cpp
namespace sdb {
    class dwarf;
    class dwarf_expression {
    public:
        --snip--
        dwarf_expression(const dwarf& parent,
                         span<const std::byte> expr_data,
                         bool in_frame_info)
            : parent_(&parent)
            , expr_data_(expr_data)
            , in_frame_info_(in_frame_info) {}

        result eval(
            const sdb::process& proc,
            const registers& regs,
            bool push_cfa = false) const;
    private:
        const dwarf* parent_;
        span<const std::byte> expr_data_;
        bool in_frame_info_;
    };
}
```

我们保存一个指向父对象 `sdb::dwarf` 的指针，以便向它查询求值表达式所需的额外信息，同时也保存表达式的数据。有些指令需要根据表达式是位于 `.eh_frame` 节中还是在 `DW_AT_frame_base` 属性里，而采取不同的解释方式，因此我们还保存了一个 `in_frame_info_` 成员来记录这一点。`eval` 函数需要能够读取内存和寄存器，所以它把这些值作为参数传入。它还接受一个可选参数，用来指示在求值表达式之前是否应当把 CFA 压入栈。这用于在执行表达式以及执行 `val_expression` 寄存器恢复规则（register restore rule）时进行栈回溯（unwinding）。

我们从在 `sdb/src/dwarf.cpp` 中实现 `eval` 开始。这个函数比较长，所以我们分块来做，先写一些初始化代码：

```cpp
#include <functional>

sdb::dwarf_expression::result
sdb::dwarf_expression::eval(
      const sdb::process& proc, const registers& regs, bool push_cfa) const {
    cursor cur({ expr_data_.begin(), expr_data_.end() });

    std::vector<std::uint64_t> stack;
    if (push_cfa) stack.push_back(regs.cfa().addr());

    std::optional<simple_location> most_recent_location;
    std::vector<pieces_result::piece> pieces;

    bool result_is_address = true;
```

我们创建一个游标（cursor）来解析所需的数据。我们初始化一个空的值栈，并在需要时把 CFA 压入其中。我们还初始化一个变量，用于保存最近计算出的位置，以及一个向量，用于保存收集到的所有分片。默认情况下，我们假设 DWARF 表达式的结果是一个地址，但 `DW_OP_stack_value` 操作码可能会改写这个值，所以我们用一个布尔变量来跟踪它。


#### 执行栈操作

接下来，我们为一些栈操作定义辅助函数。有若干栈操作会对栈顶的两个元素执行算术或逻辑运算。我们创建一对 lambda 函数，让这段代码更简洁：

```cpp
    --snip--
    auto binop = [&](auto op) {
        auto rhs = stack.back();
        stack.pop_back();
        auto lhs = stack.back();
        stack.pop_back();
        stack.push_back(op(lhs, rhs));
    };

    auto relop = [&](auto op) {
        auto rhs = static_cast<std::int64_t>(stack.back());
        stack.pop_back();
        auto lhs = static_cast<std::int64_t>(stack.back());
        stack.pop_back();
        stack.push_back(op(lhs, rhs) ? 1 : 0);
    };
```

这两个 lambda 都接受一个代表算术或关系运算符的函数。算术版本从栈中弹出顶部两个值，并把用这两个值调用给定运算符所得的结果压回栈中。关系版本从栈中弹出顶部两个值，把它们解释成有符号整数，然后根据给定运算符返回真还是假，压回 1 或 0。

有些运算需要当前的程序计数器值，以及当前正在执行的那个函数所对应的 DIE，所以我们把它们取出来：

```cpp
        --snip--
        auto virt_pc = virt_addr{
            regs.read_by_id_as<std::uint64_t>(register_id::rip)
        };
        auto pc = virt_pc.to_file_addr(*parent_->elf_file());
        auto func = parent_->function_containing_address(pc);
```

我们读取当前的程序计数器值，把它转换成文件地址（file address），然后查找出包含该地址的函数。


#### 找到当前的简单位置描述

在开始执行指令之前的最后一点准备工作中，我们要写一个 lambda，用来判断表达式解释器的当前状态代表的是哪个简单位置描述：

```cpp
        --snip--
        auto get_current_location = [&]() {
            simple_location loc;
            if (stack.empty()) {
                loc = most_recent_location.value_or(empty_result{});
                most_recent_location.reset();
            }
            else if (result_is_address) {
                loc = address_result{ virt_addr{stack.back()} };
                stack.pop_back();
            }
            else {
                loc = literal_result{ stack.back() };
                stack.pop_back();
                result_is_address = true;
            }
            return loc;
        };
```

如果栈当前为空，那么当前位置要么是最近计算出的位置（一个变量或隐含数据位置），要么是一个空位置。在检查了最近的位置之后，我们把这个位置复位。如果结果是一个地址，那么当前位置就是一个地址位置，我们在栈顶找到它的值。否则，当前位置就是一个隐含的字面量位置，我们把 `result_is_address` 复位成默认值。


#### 处理操作码区间

现在我们可以开始执行指令了。我们循环直到游标抵达数据的末尾，边走边执行每条指令。我们先从覆盖一段值区间的操作码开始。这些包括你已经见过的 `DW_OP_reg0` 到 `DW_OP_reg31` 操作码；`DW_OP_lit0` 到 `DW_OP_lit31` 操作码，它们把指定的整数压入栈；以及 `DW_OP_breg0` 到 `DW_OP_breg31` 操作码，它们把给定寄存器中所存的值加上单个 SLEB128 操作数之后的偏移，压入栈：

```cpp
    --snip--
    while (!cur.finished()) {
        auto opcode = cur.u8();

        if (opcode >= DW_OP_lit0 and opcode <= DW_OP_lit31) {
            stack.push_back(opcode - DW_OP_lit0);
        }
        else if (opcode >= DW_OP_breg0 and opcode <= DW_OP_breg31) {
            auto reg = opcode - DW_OP_breg0;
            auto reg_val = regs.read(sdb::register_info_by_dwarf(reg));
            auto offset = cur.sleb128();
            stack.push_back(std::get<std::uint64_t>(reg_val) + offset);
        }
        else if (opcode >= DW_OP_reg0 and opcode <= DW_OP_reg31) {
            auto reg = opcode - DW_OP_reg0;
            if (in_frame_info_) {
                auto reg_val = regs.read(sdb::register_info_by_dwarf(reg));
                stack.push_back(std::get<std::uint64_t>(reg_val));
            }
            else {
                most_recent_location = register_result{
                    static_cast<std::uint64_t>(reg)
                };
            }
        }
```

我们解析操作码，它是一个无符号 8 位整数。如果操作码是某个 `DW_OP_lit<数字>` 操作码，我们就把 `<数字>` 压入栈。如果它是某个 `DW_OP_breg_<DWARF 寄存器 ID>` 操作码，我们就以 64 位整数形式读取具有该寄存器 ID 的寄存器，用 SLEB128 操作数对值做偏移，然后把结果压入栈。如果它是某个 `DW_OP_reg_<DWARF 寄存器 ID>` 操作码，我们需要根据这个表达式是否处于调用帧信息上下文而改变行为。如果是，我们就读取该寄存器的值并把结果压入栈；这等价于参数为 0 的 `DW_OP_bregN`，但编码占用更少空间。如果表达式不在调用帧信息上下文中，我们就记录下「最近的位置」命名了给定的寄存器 ID。这里的 `static_cast` 是为了消除编译器的警告。


#### 逐个处理操作码

我们接着来看需要逐个处理的操作码。先从 `DW_OP_addr` 开始，它把单个 64 位文件地址操作数压入栈；以及 `DW_OP_const<限定符>` 操作码，它们把单个整数操作数压入栈。限定符是一个可选的字节大小（1、2、4 或 8），后面跟着一个 `u`（表示无符号整数）或一个 `s`（表示有符号整数）。如果操作码不包含字节大小，那么这个整数就是一个 LEB128：

```cpp
        --snip--
        switch (opcode) {
        case DW_OP_addr: {
            auto addr = file_addr{
                *parent_->elf_file(), cur.u64()
            };
            stack.push_back(addr.to_virt_addr().addr());
            break;
        }
        case DW_OP_const1u:
            stack.push_back(cur.u8());
            break;
        case DW_OP_const1s:
            stack.push_back(cur.s8());
            break;
        case DW_OP_const2u:
            stack.push_back(cur.u16());
            break;
        case DW_OP_const2s:
            stack.push_back(cur.s16());
            break;
        case DW_OP_const4u:
            stack.push_back(cur.u32());
            break;
        case DW_OP_const4s:
            stack.push_back(cur.s32());
            break;
        case DW_OP_const8u:
            stack.push_back(cur.u64());
            break;
        case DW_OP_const8s:
            stack.push_back(cur.s64());
            break;
        case DW_OP_constu:
            stack.push_back(cur.uleb128());
            break;
        case DW_OP_consts:
            stack.push_back(cur.sleb128());
            break;
```

对于 `DW_OP_addr` 操作码，我们解析地址，先把它转换成一个真正的虚拟地址，然后再压入栈。对于其他操作码，我们只需解析由限定符所指定的类型并将其压入栈。

接下来是 `DW_OP_bregx` 和 `DW_OP_fbreg` 操作码。前者本质上和我们前面已经添加支持的 `DW_OP_breg_<数字>` 操作码相同，只是它用一个 ULEB128 操作数来指定寄存器，而不是把寄存器编码进操作码里。`DW_OP_fbreg` 操作码把「对当前函数的 `DW_AT_frame_base` 属性所保存的 DWARF 表达式求值」的结果，加上单个 SLEB128 操作数后的偏移，压入栈。`DW_AT_frame_base` 通常指向函数的 CFA：

```cpp
        --snip--
        case DW_OP_bregx: {
            auto reg_val = regs.read(
                sdb::register_info_by_dwarf(cur.uleb128()));
            stack.push_back(
                std::get<std::uint64_t>(reg_val) + cur.sleb128());
            break;
        }
        case DW_OP_fbreg: {
            auto offset = cur.sleb128();
            auto fb_loc = func.value()[DW_AT_frame_base]
                .as_evaluated_location(proc, regs, /*in_frame_info=*/true);
            auto fb_addr = read_frame_base_result(fb_loc, regs);
            stack.push_back(fb_addr.addr() + offset);
            break;
        }
```

对于 `DW_OP_bregx`，我们读取由 ULEB128 操作数给出的寄存器，用下一个 SLEB128 操作数对它的值做偏移，然后把结果压入栈。

`DW_OP_fbreg` 操作码要稍微复杂一些，因为我们需要求值时嵌套的 DWARF 表达式。我们解析 SLEB128 偏移并保存它。然后，我们通过取出当前函数的 `DW_AT_frame_base` 属性并在其上调用一个 `as_evaluated_location` 函数，来对帧基址 DWARF 表达式求值，这个函数我们稍后会写。这将对该属性中的 DWARF 表达式求值，并把结果作为 `sdb::dwarf_expression::result` 对象返回。回想一下，`DW_AT_frame_base` 中的表达式必须被略微不同地解释，所以我们把 `in_frame_info` 的实参传为 `true`。

接下来，我们需要从这个 DWARF 表达式结果中取出帧基址。我们会写一个名为 `read_frame_base_result` 的函数来做这件事，这样代码能保持整洁。目前，我们用计算出的位置和当前寄存器集合来调用这个函数。最后，我们用一开始解析出的整数对该地址做偏移，并把结果压入栈。

我们在 `sdb/src/dwarf.cpp` 中实现 `read_frame_base_result`：

```cpp
namespace {
    sdb::virt_addr read_frame_base_result(
          const sdb::dwarf_expression::result& loc,

          const sdb::registers& regs) {
        auto simple_loc = std::get_if<sdb::dwarf_expression::simple_location>(&loc);
        if (!simple_loc) sdb::error::send("Unsupported frame base location");
        if (auto addr_res = std::get_if<sdb::dwarf_expression::address_result>(simple_loc)) {
            return addr_res->address;
        }
        sdb::error::send("Unsupported frame base location");
    }
}
```

结果应当永远只是一个简单位置地址；让地址分散在多个寄存器中确实说不通，而且寄存器位置也不应当出现，因为相关的 DWARF 表达式指令在调用帧信息上下文中是当作地址来处理的。我们取出简单位置地址结果，如果有问题就抛出异常。


#### 执行栈操作

接下来这几个操作码实现了几个经典的栈操作，包括复制栈顶的值、向栈中压入或弹出值，等等：

```cpp
        --snip--
        case DW_OP_dup:
            stack.push_back(stack.back());
            break;
        case DW_OP_drop:
            stack.pop_back();
            break;
        case DW_OP_pick:
            stack.push_back(stack.rbegin()[cur.u8()]);
            break;
        case DW_OP_over:
            stack.push_back(stack.rbegin()[1]);
            break;
        case DW_OP_swap:
            std::swap(stack.rbegin()[0], stack.rbegin()[1]);
            break;
        case DW_OP_rot:
            std::rotate(
                stack.rbegin(), stack.rbegin() + 1, stack.rbegin() + 3);
            break;
```

`DW_OP_dup` 操作码复制栈顶的值，而 `DW_OP_drop` 弹出并丢弃栈顶的值。

`DW_OP_pick` 操作码把位于 `stack.rbegin()[N]` 处的值压入栈，其中 N 是该指令的一个无符号 8 位操作数。`std::vector::rbegin` 函数取出一个反向迭代器，所以 `stack.rbegin()[N]` 取出向量从尾部数第 N 个元素，即栈顶往下第 N 个位置的值。

`DW_OP_over` 操作码复制栈顶值下面那个值，`DW_OP_swap` 交换栈顶的两个值，而 `DW_OP_rot` 旋转栈顶的三个值，使得 `stack[0]` 变成 `stack[2]`，`stack[1]` 变成 `stack[0]`，`stack[2]` 变成 `stack[1]`。我们通过调用带反向迭代器的 `std::rotate` 来完成这件事。


#### 执行解引用指令

接着，我们处理解引用指令。按如下方式继续实现：

```cpp
        --snip--
        case DW_OP_deref: {
            auto addr = virt_addr{ stack.back() };
            stack.back() = proc.read_memory_as<std::uint64_t>(addr);
            break;
        }
        case DW_OP_deref_size: {
            auto addr = virt_addr{ stack.back() };
            auto size_to_read = cur.u8();
            auto mem = proc.read_memory(addr, size_to_read);
            std::uint64_t res = 0;
            std::copy(mem.data(), mem.data() + mem.size(),
                reinterpret_cast<std::byte*>(&res));
            stack.back() = res;
            break;
        }
        case DW_OP_xderef:
            sdb::error::send("DW_OP_xderef not supported");
        case DW_OP_xderef_size:
            sdb::error::send("DW_OP_xderef_size not supported");
```

`DW_OP_deref` 操作码把栈顶地址处所存的值压入栈。`DW_OP_deref_size` 取出栈顶地址处所存的值，读取由单个无符号 8 位操作数指定数量的字节，然后把该值零扩展（zero-extend）到 64 位并压入栈。

`DW_OP_xderef` 操作码是一种扩展解引用，它还要额外接受一个要操作的地址空间（address space）。这是给那些拥有多个地址空间的机器（比如 GPU）用的，在 x64 上用不到，所以我们不实现它。`DW_OP_xderef_size` 是一种同样带地址空间的扩展定长解引用。类似地，我们也不实现它。

栈上的地址都是虚拟地址。对于 `DW_OP_deref`，我们从栈中弹出顶部地址，并从该地址读取 64 位。对于 `DW_OP_deref_size`，我们读取由参数指定数量的字节，然后把它们拷贝进一个填满 0 位的 64 位整数中。我们对那两个不支持的操作码抛出异常。


#### 把特定实体压入栈

某些指令会把特定实体的地址压入栈：

```cpp
        --snip--
        case DW_OP_push_object_address:
            sdb::error::send("Unsupported opcode DW_OP_push_object_address");
        case DW_OP_form_tls_address:
            sdb::error::send("Unsupported opcode DW_OP_form_tls_address");
        case DW_OP_call_frame_cfa:
            stack.push_back(regs.cfa().addr());
            break;
```

这些「压入实体」的操作码里面有两条我们不会实现。`DW_OP_push_object_address` 操作码支持某些 Fortran 动态类型，我们不关心它。`DW_OP_form_tls_address` 操作码把栈顶的地址翻译成该地址所属目标文件的线程局部存储（TLS）块内的一个地址，实现它需要大量额外的代码。我们对这两条操作码抛出异常。

我们确实实现了 `DW_OP_call_frame_cfa`，它把当前栈帧的 CFA 压入 DWARF 表达式栈的栈顶。对于这条操作码，我们取出 CFA 地址并把它压入栈。


#### 执行算术、位与关系运算

大多数算术和位运算都遵循同一种模式：它们从栈中弹出顶部两个值，并把对它们执行位运算符所得的结果压回栈。栈顶的值成为右侧操作数，栈顶下面那个值成为左侧操作数。

我不会逐一描述这些操作码，因为它们相当直白。唯一稍微打破这种模式的是除法运算符 `DW_OP_div`，它把操作数解释成有符号整数：

```cpp
        --snip--
        case DW_OP_minus:
            binop(std::minus{});
            break;
        case DW_OP_mod:
            binop(std::modulus{});
            break;
        case DW_OP_mul:
            binop(std::multiplies{});
            break;
        case DW_OP_and:
            binop(std::bit_and{});
            break;
        case DW_OP_or:
            binop(std::bit_or{});
            break;
        case DW_OP_plus:
            binop(std::plus{});
            break;
        case DW_OP_shl:
            binop([](auto lhs, auto rhs) { return lhs << rhs; });
            break;
   ❶ case DW_OP_shr:
            binop([](auto lhs, auto rhs) { return lhs >> rhs; });
            break;
   ❷ case DW_OP_shra:
            binop([](auto lhs, auto rhs) {
                return static_cast<std::int64_t>(lhs) >> rhs; });
            break;
        case DW_OP_xor:
            binop(std::bit_xor{});
            break;
        case DW_OP_div: {
            auto rhs = static_cast<std::int64_t>(stack.back());
            stack.pop_back();
            auto lhs = static_cast<std::int64_t>(stack.back());
            stack.pop_back();
            stack.push_back(static_cast<std::uint64_t>(lhs / rhs));
            break;
        }
```

我们通过把 `<functional>` 头文件里的函数对象之一传给前面定义的 `binop` lambda，来实现这些操作码中的绝大多数。标准库里没有用于移位运算的函数对象，所以那几个我们用闭包来传。

`DW_OP_shr`（逻辑移位）❶ 和 `DW_OP_shra`（算术移位）❷ 的区别在于：逻辑移位用 0 来填补移出的位，而算术移位在移出的整数是负数时用 1 填补、是正数时用 0 填补。我们对前者用移位栈顶的无符号整数来实现，对后者则先把它解释成有符号整数。在 C++ 里对带符号整数做右移是实现定义（implementation-defined）的行为，而 x64 上的 GCC 把它定义为执行算术移位（大多数实现也都如此）。最后，我们实现除法的方式是：先把两个整数解释成有符号的，再相除，然后把结果压回。

有几个算术和位运算并不遵循我们刚才描述的模式。其中包括 `DW_OP_abs`，它把栈顶的值解释为有符号整数，并把它替换成其绝对值（如果有符号就去掉符号）；`DW_OP_neg`，它把栈顶的值解释为有符号整数，并把它替换成其相反数；`DW_OP_plus_uconst`，它接受一个 ULEB128 参数，并把它加到栈顶的值上；以及 `DW_OP_not`，它对栈顶的值执行按位取反。

继续实现，处理这些操作码：

```cpp
        --snip--
        case DW_OP_abs: {
            auto sval = static_cast<std::int64_t>(stack.back());
            sval = std::abs(sval);
            stack.back() = static_cast<std::uint64_t>(sval);
            break;
        }
        case DW_OP_neg: {
            auto neg = -static_cast<std::int64_t>(stack.back());
            stack.back() = static_cast<std::uint64_t>(neg);
            break;
        }
        case DW_OP_plus_uconst:
            stack.back() += cur.uleb128();
            break;
        case DW_OP_not:
            stack.back() = ~stack.back();
            break;
```

接下来是六个关系运算符，分别对应 `<`、`<=`、`>`、`>=`、`==` 和 `!=`：

```cpp
        --snip--
        case DW_OP_le:
            relop(std::less_equal{});
            break;
        case DW_OP_ge:
            relop(std::greater_equal{});
            break;
        case DW_OP_eq:
            relop(std::equal_to{});
            break;
        case DW_OP_lt:
            relop(std::less{});
            break;
        case DW_OP_gt:
            relop(std::greater{});
            break;
        case DW_OP_ne:
            relop(std::not_equal_to{});
            break;
```

我们用前面定义的 `relop` lambda 来实现这些操作码。


#### 执行控制流指令

接下来我们执行几个控制流指令。`DW_OP_skip` 表示一条无条件分支；它让游标向前或向后移动由有符号 2 字节操作数给定的量。另一方面，`DW_OP_bra` 表示一条条件分支；如果栈顶的值不为 0，它就让游标向前或向后移动由有符号 2 字节操作数给定的量。按如下方式实现这两条分支指令：

```cpp
        --snip--
        case DW_OP_skip:
            cur += cur.s16();
            break;
        case DW_OP_bra:
            if (stack.back() != 0) {
                cur += cur.s16();
            }
            stack.pop_back();
            break;
        case DW_OP_call2:
            sdb::error::send("Unsupported opcode DW_OP_call2");
        case DW_OP_call4:
            sdb::error::send("Unsupported opcode DW_OP_call4");
        case DW_OP_call_ref:
            sdb::error::send("Unsupported opcode DW_OP_call_ref");
```

注意，我们并不实现 `DW_OP_call[2/4/_ref]` 这几个表示函数调用的操作码。这些指令把执行权移交给由操作数所标识的 DIE 之 `DW_AT_location` 属性中的 DWARF 表达式，该操作数可以是 2 字节、4 字节，或者一个标识应当执行其位置的 DIE 的偏移量。

`DW_OP_call_ref` 的规范实际上按字面是无法实现的；连 GDB 都没有实现它，所以我们可以忽略它。另外两个版本极少被使用，而且会显著增加实现的负担，所以我们也忽略它们。LLDB 同样没有实现这些操作中的任何一个，因此我们这样做并不孤单。


#### 执行非地址型位置类型

某些指令可以指示出「地址之外」的变量位置类型。`DW_OP_regx` 指令带一个 ULEB128 操作数，编码一个 DWARF 寄存器编号。和你已经实现过的 `DW_OP_regN` 指令一样，它的功能取决于是否用在调用帧信息上下文中。如果是，这条指令就把指定寄存器的值压入栈（在这种情况下，变量位置是一个地址位置）。如果这个 DWARF 表达式不在调用帧信息上下文中，那么 `DW_OP_regx` 指令就表示变量存放在指定的寄存器里。

还有另外两种非地址型位置类型要处理：`DW_OP_implicit_value` 表示变量没有位置，但有一个已知的值，该值由一个 ULEB128 操作数给出数据长度、后面跟着数据本身来编码；而 `DW_OP_stack_value` 表示变量没有位置，但有一个已知的值存放在栈顶。

继续实现，处理这些操作码：

```cpp
        --snip--
        case DW_OP_regx:
            if (in_frame_info_) {
                auto reg_val = regs.read(
                    sdb::register_info_by_dwarf(cur.uleb128()));
                stack.push_back(
                    std::get<std::uint64_t>(reg_val));
            }
            else {
                most_recent_location = register_result{
                    cur.uleb128() };
            }
            break;

        case DW_OP_implicit_value: {
            auto length = cur.uleb128();
            most_recent_location = data_result{
                span<const std::byte>{cur.position(), length} };
            break;
        }
        case DW_OP_stack_value:
            result_is_address = false;
            break;
```

对于 `DW_OP_regx`，我们把一个带已解析寄存器编号的 `register_result` 保存为最近的位置。对于 `DW_OP_implicit_value`，我们则保存一个带已解析数据块的 `data_result`。对于 `DW_OP_stack_value`，我们只需记录「结果不是一个地址」；我们前面写过的 `get_current_location` 函数会处理余下的事情。

还要处理 `DW_OP_nop` 指令，它什么都不做：

```cpp
        --snip--
        case DW_OP_nop:
            break;
```

这条操作码的作用是：在那些需要把地址对齐到特定边界的平台上，用来做地址对齐。


#### 处理复合位置

最后，我们执行那两条用于定义复合位置的指令。`DW_OP_piece` 表示最近的位置存储了这个变量的一块数据，其操作数给出该分片的字节大小。`DW_OP_bit_piece` 表示最近的位置存储了这个变量的一块数据，但它的位置或大小并没有对齐到字节边界。一个 ULEB128 操作数给出该分片的 bit 大小，第二个 ULEB128 操作数给出数据实际存储处相对于该分片位置起始处的 bit 偏移。

我们按如下方式执行这些指令：

```cpp
        --snip--
        case DW_OP_piece: {
            auto byte_size = cur.uleb128();
            simple_location loc = get_current_location();
            pieces.push_back(pieces_result::piece{ loc, byte_size*8 });
            break;
        }
        case DW_OP_bit_piece: {
            auto bit_size = cur.uleb128();
            auto offset = cur.uleb128();
            simple_location loc = get_current_location();
            pieces.push_back(pieces_result::piece{ loc, bit_size, offset });
            break;
        }
        }
    }
```

对于 `DW_OP_piece`，我们解析字节大小，取得当前位置，并记录这个分片。分片类型用 bit 而不是字节来存储分片的大小，所以我们在保存之前把字节大小乘以 8。对于 `DW_OP_bit_piece`，我们解析 bit 大小与偏移，取得当前位置，并记录这个新分片。

处理完所有可能的操作码之后，我们需要返回结果。如果收集到任何分片描述，我们就应当返回一个保存了这些描述的 `pieces_result`。否则，我们只需返回由 `get_current_location` 计算出的单个结果：

```cpp
    --snip--
    if (!pieces.empty()) {
        return pieces_result{ pieces };
    }

    return get_current_location();
```

我们已经完成了简单位置描述的实现。接下来转到位置列表。


### 执行位置列表

DWARF 编码位置列表的方式，与你在第 12 章实现过的范围列表（range list）非常相似。它们都由一串条目（entry）组成。

每个条目要么是一个位置条目（location entry），要么是一个列表结束条目（end-of-list entry），要么是一个基址选择条目（base address selection entry）。

位置条目由两个 64 位无符号整数组成，它们编码该条目的起止范围，后面跟着一个 16 位无符号整数，给出紧随其后的表达式的长度，以及一份简单位置描述的数据。这些条目把起止范围值表达成相对当前基址的偏移量，并表示它们所适用的程序计数器值的非包含（noninclusive）范围。

和范围列表里一样，列表结束条目编码列表的结束，由两个值都是 0 的 64 位整数组成。每个基址选择条目由一个所有位都置为 1 的 64 位整数，以及一个表示后续位置条目之基址的 64 位整数组成。此位置列表所属 DIE 的 `DW_AT_low_pc` 属性给出了初始基址。

我们在 `sdb/include/libsdb/dwarf.hpp` 中，在 `sdb::dwarf_expression` 的定义之下，定义一个表示位置列表的类型：

```cpp
namespace sdb {
    class location_list {
    public:
        location_list(
            const dwarf& parent, const compile_unit& cu,
            span<const std::byte> expr_data, bool in_frame_info)
            : parent_(&parent)
            , cu_(&cu)
            , expr_data_(expr_data)
            , in_frame_info_(in_frame_info) {}

        dwarf_expression::result eval(
            const sdb::process& proc, const registers& regs) const;
    private:
        const dwarf* parent_;
        const compile_unit* cu_;
        span<const std::byte> expr_data_;
        bool in_frame_info_;
    };
}
```

这个接口和 `sdb::dwarf_expression` 的非常相似。区别是 `sdb::location_list` 还需要一个指向该列表所属编译单元的引用，这样我们才能读取它的 `DW_AT_low_pc` 属性来计算初始基址。

在 `sdb/src/dwarf.cpp` 中实现 `eval` 函数。它应当找出与给定寄存器集合中的程序计数器值相对应的那一份简单位置描述，并对该表达式求值：

```cpp
sdb::dwarf_expression::result
sdb::location_list::eval(
      const sdb::process& proc, const registers& regs) const {
    auto virt_pc = virt_addr{
        regs.read_by_id_as<std::uint64_t>(register_id::rip)
    };
    auto pc = virt_pc.to_file_addr(*parent_->elf_file());
    auto func = parent_->function_containing_address(pc);

    cursor cur({ expr_data_.begin(), expr_data_.end() }); ❶
    constexpr auto base_address_flag = ~static_cast<std::uint64_t>(0);
    auto base_address = cu_->root()[DW_AT_low_pc].as_address().addr();

    auto first = cur.u64();
    auto second = cur.u64();
    while (!(first == 0 and second == 0)) { ❷
        if (first == base_address_flag) { ❸
            base_address = second;
        }

        else { ❹
            auto length = cur.u16();
            if (pc.addr() >= base_address + first and ❺
                pc.addr() < base_address + second) {
                dwarf_expression expr(
                    *parent_, { cur.position(), cur.position() + length }, in_frame_info_);
                return expr.eval(proc, regs);
            }
            else { ❻
                cur += length;
            }
        }
        first = cur.u64();
        second = cur.u64();
    }

    return dwarf_expression::empty_result{};
}
```

首先，我们把程序计数器值计算成文件地址，并取出与当前正在执行的函数相对应的 DIE。我们为位置列表的数据初始化一个游标 ❶，创建一个保存基址标志（一个所有位都置为 1 的 64 位整数）的变量，并从根编译单元 DIE 中取出初始基址。接着，我们读取列表的第一个条目，并循环直到读到一个列表结束条目（两个元素都是 0 的那一个）❷。

如果条目的第一个元素是基址标志 ❸，那么该条目就是一个基址选择器，于是我们把基址更新为第二个元素中保存的值。否则，这个条目就是一个位置条目 ❹。这样一个条目以一个 2 字节无符号整数开头，它编码该条目的数据长度，所以我们解析它。

如果条目的范围包含当前的程序计数器值 ❺，我们就找到了要找的条目，于是我们用该条目的数据构造一个 `sdb::dwarf_expression`，对它求值并返回结果。我们传入 `in_frame_info_`，好让 DWARF 表达式对寄存器指令实现正确的行为。如果这个条目的范围不包含当前的程序计数器值 ❻，我们就跳过这段数据，读取下一个条目。最后，如果我们走到了列表末尾却没有找到与当前程序计数器匹配的条目，我们就返回一个空结果。

我们现在已经同时支持了简单位置描述和位置列表。接下来我们给 `sdb::attr` 添加一些辅助函数，通过 DIE 属性把这些暴露出去。


### 把属性暴露给用户

libsdb 的用户应当能够在某个 DIE 属性上调用 `as_expression`，把它内容取回为一个 `sdb::dwarf_expression`；以及调用 `as_location_list`，把它内容取回为一个位置列表。为了方便，他们还应当能够调用 `as_evaluated_location`，它应当判断给定属性代表的是简单位置描述还是位置列表，然后对内容求值。在 `sdb/include/libsdb/dwarf.hpp` 中，把这些函数的声明添加到 `sdb::attr`：

```cpp
namespace sdb {
    class attr {
    public:
        --snip--
        dwarf_expression as_expression(bool in_frame_info) const;
        location_list as_location_list(bool in_frame_info) const;
        dwarf_expression::result as_evaluated_location(
            const sdb::process& proc,
            const registers& regs,
            bool in_frame_info) const;

        --snip--
    };
}
```

前两个函数只需要一个参数来说明表达式是否处于调用帧信息上下文，因为 `sdb::attr` 已经跟踪了所有其他必要的数据。最后一个函数还需要一个进程和寄存器集合，以便传给表达式求值器。

在 `sdb/dwarf.cpp` 中实现这些函数，先从前面两个开始：

```cpp
sdb::dwarf_expression sdb::attr::as_expression(bool in_frame_info) const {
    cursor cur({ location_, cu_->data().end() });

    auto length = cur.uleb128();
    span<const std::byte> data{ cur.position(), length };
    return dwarf_expression{ *cu_->dwarf_info(), data, in_frame_info };
}

sdb::location_list sdb::attr::as_location_list(bool in_frame_info) const {
    auto section = cu_->dwarf_info()->elf_file()->get_section_contents(
        ".debug_loc");

    cursor cur({ location_, cu_->data().end() });
    auto offset = cur.u32();

    span<const std::byte> data(section.begin() + offset, section.end());
    return location_list{ *cu_->dwarf_info(), *cu_, data, in_frame_info };
}
```

`as_expression` 函数创建一个游标，解析单一位置表达式的长度，创建一个覆盖该表达式数据的 `span`，并返回一个代表该简单位置描述的 `sdb::dwarf_expression`。

DWARF 把位置列表编码为指向 `.debug_loc` 节的一个偏移量，所以 `as_location_list` 先定位那个节，解析属性中保存的 4 字节偏移，为数据计算一个 `span`，并返回一个代表该位置列表的 `sdb::location_list`。注意，在求值之前我们并不知道位置列表的长度，所以就直接用 `.debug_loc` 节的末尾作为数据结束的标记。这没关系，因为位置列表的列表结束条目会告诉我们何时停止解析条目。

现在我们已经定义了这两个函数，可以实现 `as_evaluated_location` 函数了：

```cpp
sdb::dwarf_expression::result
sdb::attr::as_evaluated_location(
      const sdb::process& proc,
      const registers& regs,
      bool in_frame_info) const {
    if (form_ == DW_FORM_exprloc) {
        auto expr = as_expression(in_frame_info);
        return expr.eval(proc, regs);
    }
    else if (form_ == DW_FORM_sec_offset) {
        auto loc_list = as_location_list(in_frame_info);
        return loc_list.eval(proc, regs);
    }
    else {
        error::send("Invalid location type");
    }
}
```

DWARF 用 `DW_FORM_exprloc` 这种形式编码简单位置描述，所以如果属性是这种形式，我们就调用 `as_expression` 并对其结果求值。位置列表则用的是 `DW_FORM_sec_offset` 形式；如果我们遇到它，就调用 `as_location_list`，然后对结果求值。如果属性的形式是别的什么，那就说明出错了，于是我们抛出异常。

在把我们新添的 DWARF 表达式支持用于读取一些变量之前，我们给栈回溯器添加对 DWARF 表达式的支持。


### 增强栈回溯器

我们在第 16 章第一次实现栈回溯时，跳过了 DWARF 表达式。回想一下，有两个寄存器恢复规则涉及 DWARF 表达式：`val_expression(E)` 和 `expression(E)`。在第一种情况 `val_expression(E)` 中，执行 DWARF 表达式 E 得到的是该寄存器的前一个值。在第二种情况 `expression(E)` 中，执行 DWARF 表达式 E 得到的是那个前一个值的地址。

还有一个 CFA 规则，同样命名为 `expression(E)`，也涉及 DWARF 表达式。该规则通过计算 DWARF 表达式 E 来算出 CFA。最后，DWARF 表达式可能出现在这三条 DWARF 调用帧信息指令中：

- `DW_CFA_expression` 带一个 ULEB128 操作数，表示正在定义规则的 DWARF 寄存器编号，以及一个额外的 `DW_FORM_block` 操作数，表示一个 DWARF 表达式 E，并把该寄存器的规则设为 `expression(E)`。在执行 E 之前，这条表达式会把 CFA 压入 DWARF 表达式栈。
- `DW_CFA_val_expression` 与 `DW_CFA_expression` 相同，但把寄存器的规则定义为 `val_expression(E)` 而不是 `expression(E)`。
- `DW_CFA_def_cfa_expression` 带一个 `DW_FORM_exprloc` 操作数，编码一个 DWARF 表达式 E，并把 CFA 规则设为 `expression(E)`。

我们给这些规则类型和指令添加支持。在 `sdb/src/dwarf.cpp` 中，为 `expression(E)` 和 `val_expression(E)` 添加新寄存器规则类型，并为 `expression(E)` 添加一个新的 CFA 规则类型：

```cpp
namespace {
    struct register_rule {
        --snip--
    };
    struct expr_rule {
        sdb::dwarf_expression expr;
    };
    struct val_expr_rule {
        sdb::dwarf_expression expr;
    };
    struct cfa_register_rule {
        --snip--
    };
    struct cfa_expr_rule {
        sdb::dwarf_expression expr;
    };
}
```

把 `unwind_context` 类型中当前的 `cfa_rule` 成员替换成一个覆盖两种可能规则类型的 `std::variant`，把那两个新的寄存器恢复规则类型加进规则（rule）类型别名，并修改 `rule_stack` 以对新类型使用 CFA 规则：

```cpp
namespace {
    struct unwind_context {
        --snip--
        using cfa_rule_type = std::variant<cfa_register_rule, cfa_expr_rule>;
        cfa_rule_type cfa_rule;
        using rule = std::variant<
            undefined_rule, same_rule, offset_rule,
            val_offset_rule, register_rule,
            expr_rule, val_expr_rule>;
        --snip--
        std::vector<std::pair<ruleset, cfa_rule_type>> rule_stack;
    };
}
```

我们还需要更新在 `execute_cfi_instruction` 中对 CFA 寄存器规则指令的现有处理，因为规则现在是一个 `std::variant` 而不是一个 `cfa_register_rule` 了：

```cpp
--snip--
case DW_CFA_def_cfa:
    ctx.cfa_rule = cfa_register_rule{
     ❶ static_cast<std::uint32_t>(cur.uleb128()),
        static_cast<std::uint32_t>(cur.uleb128())
    };
    break;
case DW_CFA_def_cfa_sf:
    ctx.cfa_rule = cfa_register_rule{
     ❷ static_cast<std::uint32_t>(cur.uleb128()),
        cur.sleb128() * cie.data_alignment_factor
    };
    break;
case DW_CFA_def_cfa_register:
    std::get<cfa_register_rule>(ctx.cfa_rule).reg = cur.uleb128();
    break;
case DW_CFA_def_cfa_offset:
    std::get<cfa_register_rule>(ctx.cfa_rule).offset = cur.uleb128();
    break;
case DW_CFA_def_cfa_offset_sf:
    std::get<cfa_register_rule>(ctx.cfa_rule).offset =
        cur.sleb128() * cie.data_alignment_factor;
    break;
--snip--
```

对于前两条指令，我们用一个内容和以前相同的新 `cfa_register_rule` 替换掉现有的 `cfa_rule` 成员。对于另外三条指令，我们假设当前的 CFA 规则是一个寄存器规则，于是用 `std::get` 取出 `cfa_register_rule` 对象，并把相关成员更新成和以前相同的值。这段代码片段里所有的 `static_cast` 都是用来消除编译器警告的。

对于那些担心 C++ 求值顺序的人（我们在单个表达式里从游标解析两个值 ❶ ❷），不必担心，因为在使用列表初始化（也就是这里用花括号的初始化形式）时，求值顺序是明确定义为从左到右的。

现在我们可以添加对 `DW_CFA_def_cfa_expression` 的支持了。把现有的代码（它只是抛出一个异常）替换成这样：

```cpp
--snip--
case DW_CFA_def_cfa_expression: {
    auto length = cur.uleb128();
    auto expr = sdb::dwarf_expression{
        elf, { cur.position(), cur.position() + length }, true };
    ctx.cfa_rule = cfa_expr_rule{ expr };
    break;
}
--snip--
```

我们读取 ULEB128 数据长度，用表达式的数据创建一个 `sdb::dwarf_expression`，并把一个以该表达式为内容的 `cfa_expr_rule` 存为当前的 CFA 规则。我们把最后一个实参传为 `true`，因为这个表达式处于调用帧信息上下文中。

同样替换对 `DW_CFA_expression` 和 `DW_CFA_val_expression` 指令的现有处理，如下：

```cpp
--snip--
case DW_CFA_expression: {
    auto reg = cur.uleb128();
    auto length = cur.uleb128();
    auto expr = sdb::dwarf_expression{
        elf, { cur.position(), cur.position() + length }, true };
    ctx.register_rules.emplace(reg, expr_rule{ expr });
    break;
}
case DW_CFA_val_expression: {
    auto reg = cur.uleb128();
    auto length = cur.uleb128();
    auto expr = sdb::dwarf_expression{
        elf, { cur.position(), cur.position() + length }, true };
    ctx.register_rules.emplace(reg, val_expr_rule{ expr });
    break;
}
--snip--
```

这些实现和我们用于 `DW_CFA_def_cfa_expression` 指令的非常相似。不过，我们还解析了 DWARF 寄存器编号操作数，并把它保存在所创建的寄存器规则里。

我们需要在 `execute_unwind_rules` 中处理两种可能的 CFA 规则。这应当解析出 CFA 的真实地址，更新旧寄存器集合的 CFA，然后像之前一样继续：

```cpp
namespace {
    sdb::registers execute_unwind_rules(
          unwind_context& ctx, sdb::registers& old_regs,
          const sdb::process& proc) {
        auto unwound_regs = old_regs;

        auto dwexp_addr_result = [&](const auto& res) {
            auto& loc = std::get<sdb::dwarf_expression::simple_location>(res);
            auto& addr_res = std::get<sdb::dwarf_expression::address_result>(loc);
            return sdb::virt_addr{ addr_res.address.addr() };
        };

        std::uint64_t cfa;
        if (auto reg_rule = std::get_if<cfa_register_rule>(&ctx.cfa_rule)) {
            auto reg_info = sdb::register_info_by_dwarf(reg_rule->reg);
            cfa = std::get<std::uint64_t>(old_regs.read(reg_info)) +
                 reg_rule->offset;
        }
        else if (auto expr = std::get_if<cfa_expr_rule>(&ctx.cfa_rule)) {
            auto res = expr->expr.eval(proc, old_regs);
            cfa = dwexp_addr_result(res).addr();
        }
        old_regs.set_cfa(sdb::virt_addr{ cfa });
        --snip--
    }
}
```

调用帧信息指令中的所有 DWARF 表达式结果都是单一地址结果，所以我们引入了一个 lambda 函数，用来方便地取出表达式计算出的地址。如果 CFA 规则是一个寄存器规则，我们就遵循和以前相同的步骤：我们读取规则的寄存器，把规则的偏移加到结果上，并把它存为 CFA。如果 CFA 规则是一个 DWARF 表达式规则，我们就对它求值，从结果中取出地址，并把它存为 CFA。在计算出 CFA 之后，我们像以前那样把它存进旧的寄存器集合。

在同一个函数里，我们还需要处理那两个新的寄存器恢复规则。添加代码来处理它们，放在处理 `val_offset` 规则的现有分支下面新开的分支里：

```cpp
    else if (auto val_offset = std::get_if<val_offset_rule>(&rule)) {
        --snip--
    }
    else if (auto expr = std::get_if<expr_rule>(&rule)) {
        auto res = expr->expr.eval(proc, old_regs, true);
        auto addr = dwexp_addr_result(res);
        auto value = proc.read_memory_as<std::uint64_t>(addr);
        unwound_regs.write(reg_info, { value }, false);
    }
    else if (auto val_expr = std::get_if<val_expr_rule>(&rule)) {
        auto res = val_expr->expr.eval(proc, old_regs, true);
        auto addr = dwexp_addr_result(res);
        unwound_regs.write(reg_info, { addr.addr() }, false);
    }
```

在每一种情况里，我们都对 DWARF 表达式求值，并取出计算出的地址。我们把最后一个实参传为 `true`，以便在求值之前把 CFA 压入栈。对于 `expression` 规则，我们读取该地址处的内存，并把它存为回溯得到的寄存器值。对于 `val_expression` 规则，我们把计算出的地址存为回溯得到的寄存器值。

至此，DWARF 表达式的实现就完成了！如果你以前从未实现过一门图灵完备语言的解释器，那么现在你终于可以说你实现过了。


### 读取全局变量

把带有正确类型信息的变量内容显示给用户，是一个更复杂的话题，我们大部分留到下一章再讲。不过在本节里，我们会添加一些非常基础的支持，用来读取全局整型变量，这样我们就能测试刚刚添加的功能了。


#### 读取 DWARF 表达式结果

我们先给 `sdb::target` 添加一个函数，它接受一个 DWARF 表达式结果，并返回组成存储在那里的变量的那些字节。在 `sdb/include/libsdb/target.hpp` 中声明这个函数：

```cpp
namespace sdb {
    class target {
    public:
        --snip--
        std::vector<std::byte> read_location_data(
            const dwarf_expression::result& loc, std::size_t size,
            std::optional<pid_t> otid = std::nullopt) const;
        --snip--
    };
}
```

这个函数接受定位数据的 DWARF 表达式结果、要读取的字节数，以及要在哪个线程上操作（因为我们可能得从某个特定线程的寄存器里读取）。

在 `sdb/src/target.cpp` 中实现它。这个实现相当复杂，尤其是复合位置的情况，所以我们一点一点来看。我们先按常规流程，通过检查 `otid` 参数来计算应当在哪个线程上操作，它可能有默认值 `std::nullopt`：

```cpp
std::vector<std::byte> sdb::target::read_location_data(
      const dwarf_expression::result& loc, std::size_t size,
      std::optional<pid_t> otid) const {
    auto tid = otid.value_or(process_->current_thread());
```

接下来，我们开始处理简单位置，先从寄存器位置开始。我们想把寄存器的内容拷贝进一个字节向量，但 `std::register::read` 返回的是一个 `std::variant`，它的大小和类型取决于正在读取的是哪个寄存器。我们可以用 `std::visit` 从这个 variant 中取出字节：

```cpp
--snip--
if (auto simple_loc = std::get_if<sdb::dwarf_expression::simple_location>(&loc)) {
    if (auto reg_loc = std::get_if<sdb::dwarf_expression::register_result>(simple_loc)) {
        auto reg_info = register_info_by_dwarf(reg_loc->reg_num);
        auto reg_value = threads_.at(tid).frames.current_frame().regs.read(reg_info);
        auto get_bytes = [](auto value) {
            std::vector<std::byte> bytes(sizeof(value));
            auto begin = reinterpret_cast<const std::byte*>(&value);
            std::copy(begin, begin + sizeof(value), bytes.data());
            return bytes;
        };
        return std::visit(get_bytes, reg_value);
    }
```

我们尝试从给定结果中取出一个简单位置。如果操作成功，我们再尝试取出一个寄存器结果，如果也成功，就执行拷贝。我们为结果对象中保存的 DWARF 寄存器编号取出寄存器信息，然后读取所请求线程中相关寄存器的值。接下来我们定义一个通用的 `get_bytes` lambda 函数，它把它参数里的内容作为字节向量返回。我们把它和寄存器值一起传给 `std::visit`。因为我们会用 variant 的内容来调用 `get_bytes` lambda，所以 `value` 参数在 variant 存的是 `std::uint64_t` 时就是 `std::uint64_t` 类型，存的是 `sdb::byte64` 时就是 `sdb::byte64` 类型，依此类推。

接下来，我们处理地址结果，它应当从结果所存地址处的内存中读取请求数量的字节：

```cpp
    --snip--
    else if (
        auto addr_res = std::get_if<sdb::dwarf_expression::address_result>(simple_loc)) {
        return process_->read_memory(addr_res->address, size);
    }
```

数据结果也同样相当直白。我们用数据 span 的起止迭代器构造返回值（一个 `std::vector<std::byte>`），这就把数据从 span 拷进了向量：

```cpp
    --snip--
    else if (auto data_res = std::get_if<sdb::dwarf_expression::data_result>(simple_loc)) {
        return { data_res->data.begin(), data_res->data.end() };
    }
```

字面量结果也类似。我们把指向所存值的指针重新解释成指向字节的指针，并把该值传给 `std::vector` 构造函数，以便把字节拷进返回值：

```cpp
    --snip--
    else if (auto literal_res =
          std::get_if<sdb::dwarf_expression::literal_result>(simple_loc)) {
        auto begin = reinterpret_cast<const std::byte*>(&literal_res->value);
        return { begin, begin + size };
    }
}
```

最后，我们需要处理复合结果。这比前面几种情况要棘手得多，因为分片不一定对齐到字节边界。我们先实现简单的情况，也就是数据对齐在字节边界上的情况：

```cpp
    --snip--
    else if (auto pieces_res = std::get_if<sdb::dwarf_expression::pieces_result>(&loc)) {
        std::vector<std::byte> data(size);
        std::size_t offset = 0;
        for (auto& piece : pieces_res->pieces) {
            auto byte_size = (piece.bit_size + 7) / 8;
            auto piece_data = read_location_data(piece.location, byte_size, otid);
            if (offset % 8 == 0 and piece.offset == 0 and piece.bit_size % 8 == 0) {
                std::copy(piece_data.begin(), piece_data.end(), data.begin() + offset / 8);
                offset += piece.bit_size;
            }
```

我们尝试取出 `pieces_result` 对象。如果成功，我们就初始化返回向量，并创建一个变量来保存应当把新数据写入这个向量的当前 bit 偏移。我们遍历结果中的所有分片，通过递归调用 `read_location_data` 来读取当前分片所在位置的数据。

我们传入这个函数应当读取的字节数，这个数量我们通过把分片的 bit 大小加上 7 再除以 8 来计算。我们之所以必须这样做，是因为如果 bit 大小不能被 8 整除，整数除法会截掉余数，但我们想要的是向上取整到最近的字节。

如果当前的 bit 偏移和分片的 bit 大小都对齐到字节，并且分片的 bit 偏移为 0，那么我们就处于简单情况，可以把这些字节拷进数据向量。

现在我们要处理更复杂的情况，也就是我们需要处理拷贝没有对齐到字节边界的数据。这个算法需要能处理任意大小的数据，从可能未对齐到字节的源位置，拷贝到另一个可能也未对齐到字节的目标位置。我们假装有一个名为 `memcpy_bits` 的函数来完成这项工作，它的签名如下：

```cpp
void memcpy_bits(std::uint8_t* dest, std::uint32_t dest_bit,
    const std::uint8_t* src, std::uint32_t src_bit,
    std::uint32_t n_bits);
```

我们就用这个函数来执行数据拷贝：

```cpp
    --snip--
            else {
                auto dest = reinterpret_cast<std::uint8_t*>(data.data());
                auto src = reinterpret_cast<const std::uint8_t*>(piece_data.data());
                memcpy_bits(dest, 0, src, piece.offset, piece.bit_size);
            }
        }

        return data;
    }
    sdb::error::send("Invalid location type");
}
```

我们把目标指针和源指针转换成正确的类型。我们用这些指针调用 `memcpy_bits`，传入 0 作为应当把数据拷贝进去的目标数据的 bit 偏移，`piece.offset` 作为我们应当开始拷贝的源数据的 bit 偏移，以及 `piece.bit_size` 作为要拷贝的 bit 数量。结尾的 `error::send` 主要是为了消除编译器警告，但如果将来某个 DWARF 版本中添加了别的位置类型，它也许能派上用场。

我们在 `sdb/include/bit.hpp` 中实现 `memcpy_bits`：

```cpp
namespace sdb {
    inline void memcpy_bits(std::uint8_t* dest, std::uint32_t dest_bit,
          const std::uint8_t* src, std::uint32_t src_bit,
          std::uint32_t n_bits) {
        for (; n_bits; --n_bits, ++src_bit, ++dest_bit) {
            std::uint8_t dest_mask = 1 << (dest_bit % 8);
            dest[dest_bit / 8] &= ~dest_mask;
            auto src_mask = 1 << (src_bit % 8);
            auto corresponding_src_bit_set = src[src_bit / 8] & src_mask;
            if (corresponding_src_bit_set) {
                dest[dest_bit / 8] |= dest_mask;
            }
        }
    }
}
```

我们一次拷贝一个 bit 的数据。对于每个 bit，我们先清除目标数据中的那个 bit。然后我们检查源数据中对应的那个 bit 是否被置位，如果是，就把目标数据中相关的那个 bit 置位。我们本可以用更高效的方式来实现这个函数，但这种方式要简单得多，而且我们不认为拷贝 DWARF 表达式分片结果会是一个很常见的操作。


#### 索引全局变量

目前，`sdb::dwarf` 让我们能够查找在该 DWARF 文件中以 DIE 定义的函数。我们对这些函数做了索引，这样就不必每次查找函数时都遍历整个 DIE 树。我们把这个索引扩展一下，让它也包含全局变量。

给 `sdb::dwarf` 添加一个全局变量索引，放在 `sdb/include/libsdb/dwarf.hpp`。同时给 `index_die` 添加一个 `in_function` 参数，用来跟踪当前正在被索引的 DIE 是否嵌套在某个函数内部，从而不是全局变量：

```cpp
namespace sdb {
    class dwarf {
        --snip--
    private:
        --snip--
        void index_die(const die& current, bool in_function = false) const;
        --snip--
        mutable std::unordered_multimap<std::string, index_entry>
        global_variable_index_;
    };
}
```

我们给 `in_function` 参数一个默认实参 `false`，以尽量减小对现有调用所需做的改动。在 `sdb/src/dwarf.cpp` 中更新 `index_die` 的实现，让它也把条目添加进全局变量索引：

```cpp
void sdb::dwarf::index_die(const die& current, bool in_function) const {
    --snip--
    if (has_range and is_function) {
        --snip--
    }

    auto has_location = current.contains(DW_AT_location);
    auto is_variable = current.abbrev_entry()->tag == DW_TAG_variable;
    if (has_location and is_variable and !in_function) {
        if (auto name = current.name()) {
            index_entry entry{ current.cu(), current.position() };
            global_variable_index_.emplace(*name, entry);
        }
    }

    if (is_function) in_function = true;
    for (auto child : current.children()) {
        index_die(child, in_function);
    }
}
```

如果某个 DIE 同时拥有 `DW_AT_location` 属性和 `DW_TAG_variable` 标签，并且没有嵌套在某个函数 DIE 内部，那么这个 DIE 就属于一个我们能定位的全局变量。这种情况下，我们尝试取出它的名字。如果成功，我们就为那个全局变量创建一个新的索引条目并加进索引。处理完变量之后，如果当前 DIE 属于一个函数，我们就更新 `in_function`。然后我们对所有子 DIE 做索引，传入新的 `in_function` 值，这样任何嵌套在函数 DIE 内部的变量 DIE 都不会被加进索引。

我们给 `sdb::dwarf` 添加一个 `find_global_variable` 函数，用于查询这个索引。在 `sdb/include/libsdb/dwarf.hpp` 中声明这个函数：

```cpp
namespace sdb {
    class dwarf {
    public:
        --snip--
        std::optional<die> find_global_variable(std::string name) const;
        --snip--
    };
}
```

在 `sdb/src/dwarf.cpp` 中实现它。目前它只会去查看全局变量索引：

```cpp
std::optional<sdb::die> sdb::dwarf::find_global_variable(std::string name) const {
    index();
    auto it = global_variable_index_.find(name);
    if (it != global_variable_index_.end()) {
        cursor cur({ it->second.pos, it->second.cu->data().end() });
        return parse_die(*it->second.cu, cur);
    }
    return std::nullopt;
}
```

首先，我们调用 `index` 以确保索引已就绪（回想一下，`index` 函数保证这个检查只发生一次）。然后我们在全局变量索引中搜索具有该名字的变量。如果没找到，我们就返回 `std::nullopt`。如果找到了，我们就解析从索引中保存的位置开始的 DIE 并返回它。注意，为了简单起见，我们并不处理命名空间，那主要就是字符串处理，并不十分有趣。不过，欢迎你自己去实现这个功能。


#### 加入变量查找接口

我们给命令行驱动程序添加一个非常简单的变量读取接口。在 `sdb/tools/sdb.cpp` 的 `handle_command` 中，添加一个新的 `variable` 命令：

```cpp
namespace {
    void handle_command(
          std::unique_ptr<sdb::target>& target,
          std::string_view line) {
        --snip--
        else if (is_prefix(command, "variable")) {
            handle_variable_command(*target, args);
        }
        --snip--
    }
}
```

目前，我们实现一个基础的 `handle_variable_command` 版本，你会在下一章扩展它。我们将支持单个子命令 `read <变量名>`，它把具有给定名字的变量作为一个 64 位整数读取并打印出来：

```cpp
namespace {
    void handle_variable_command(
          sdb::target& target, const std::vector<std::string>& args) {
        if (args.size() < 3) {
            print_help({ "help", "variable" });
            return;
        }

        if (is_prefix(args[1], "read")) {
            auto die = target.get_main_elf().get_dwarf().find_global_variable(args[2]);
            auto loc = die.value()[DW_AT_location].as_evaluated_location(
                target.get_process(), target.get_stack().current_frame().regs, false);
            auto value = target.read_location_data(loc, 8);
            std::uint64_t res = 0;
            std::copy(value.begin(), value.end(), reinterpret_cast<std::byte*>(&res));
            std::cout << "Value: " << res << '\n';
        }
    }
}
```

如果用户没有提供足够的参数，我们就打印一条帮助信息。否则，我们尝试读取具有给定名字的变量。我们定位它的 DIE，对它的位置求值，读取值，把结果拷贝进一个 64 位整数，然后打印这个值。这段代码相当脆弱，因为我们假设变量是一个 64 位整数，但它用于一些初步测试应该够了。

把这条新命令补充进帮助信息：

```cpp
namespace {
    void print_help(const std::vector<std::string>& args) {
        if (args.size() == 1) {
            std::cerr << R"(Available commands:
            --snip--
            variable     - Commands for operating on variables
            --snip--
        )";
        }
        else if (is_prefix(args[1], "variable")) {
            std::cerr << R"(Available commands:
            read <variable>
        )";
        }
        --snip--
    }
}
```

现在我们可以转到测试了。


### 测试

为了测试这个新加的变量读取功能，我们在 `sdb/test/targets/global_variable.cpp` 创建一个新测试目标，内容如下：

```cpp
#include <cstdint>

std::uint64_t g_int = 0;

int main() {
    g_int = 1;
    g_int = 42;
}
```

我们创建了一个名为 `g_int` 的全局变量，我们把它初始化为 0，并在 `main` 函数体内赋值两次。在 `sdb/test/targets/CMakeLists.txt` 中把这个目标加进去：

```cmake
--snip--
add_test_cpp_target(global_variable)
--snip--
```

构建测试，并手动确保读取变量能够工作。在 `main` 上设置一个断点，让程序继续运行，然后单步执行，在每一步打印 `g_int` 的值。它应当依次打印 0、1，然后是 42：

```text
$ tools/sdb test/targets/global_variable
Launched process with PID 1280
sdb> break set main
sdb> c
Thread 1280 stopped with signal TRAP at 0x555555555131,
global_variable.cpp:5 (global_variable`main) (breakpoint 1)
  2 std::uint64_t g_int = 0;
  4 int main() {
> 5      g_int = 1;
  6      g_int = 42;
  7 }
sdb> var read g_int
Value: 0
sdb> next
Thread 1280 stopped with signal TRAP at 0x55555555513b,
global_variable.cpp:6 (global_variable`main) (single step)
  4 int main() {
  5     g_int = 1;
> 6       g_int = 42;
  7 }
sdb> var read g_int
Value: 1
sdb> next
Thread 1280 stopped with signal TRAP at 0x555555555145,
global_variable.cpp:7 (global_variable`main) (single step)
  4 int main() {
  5     g_int = 1;
  6     g_int = 42;
> 7 }
sdb> var read g_int
Value: 42
```

我们把这套流程翻译成一个自动化测试：

```cpp
TEST_CASE("Can read global integer variable", "[variable]") {
    auto target = target::launch("targets/global_variable");
    auto& proc = target->get_process();

    target->create_function_breakpoint("main").enable();
    proc.resume();
    proc.wait_on_signal();

    auto var_die = target->get_main_elf().get_dwarf().find_global_variable("g_int");
    auto var_loc = var_die.value()[DW_AT_location]
        .as_evaluated_location(proc, proc.get_registers(), false);
    auto res = target->read_location_data(var_loc, 8);
    auto val = from_bytes<std::uint64_t>(res.data());

    REQUIRE(val == 0);

    target->step_over();
    res = target->read_location_data(var_loc, 8);
    val = from_bytes<std::uint64_t>(res.data());

    REQUIRE(val == 1);

    target->step_over();
    res = target->read_location_data(var_loc, 8);
    val = from_bytes<std::uint64_t>(res.data());

    REQUIRE(val == 42);
}
```

我们启动 `global_variable`，在 `main` 上设置一个断点，然后让进程继续运行。当进程命中断点时，我们查找 `g_int` 变量的 DIE，读取它的位置属性，取出其中的数据，并把它转换成一个 `std::uint64_t`。我们要求它的值为 0，然后我们单步，重新读取变量，要求它为 1，再单步，重新读取，并要求它为 42。我们不需要重新对位置 DWARF 表达式求值，因为它是一个全局变量，所以它的位置不会依赖于程序计数器或寄存器。

最后，我们再添加一个针对更复杂 DWARF 表达式的测试：

```cpp
TEST_CASE("DWARF expressions work", "[dwarf]") {
    std::vector<std::uint8_t> piece_data = {
        DW_OP_reg16, DW_OP_piece, 4, DW_OP_piece, 8, DW_OP_const4u,
        0xff, 0xff, 0xff, 0xff, DW_OP_bit_piece, 5, 12
    };

    auto target = target::launch("targets/step");
    auto& proc = target->get_process();

    sdb::span<const std::byte> data {
        reinterpret_cast<std::byte*>(piece_data.data()), piece_data.size() };
    auto expr = sdb::dwarf_expression(target->get_main_elf().get_dwarf(), data, false);
    auto res = expr.eval(proc, proc.get_registers());

    auto& pieces = std::get<sdb::dwarf_expression::pieces_result>(res).pieces;
    REQUIRE(pieces.size() == 3);
    REQUIRE(pieces[0].bit_size == 4 * 8);
    REQUIRE(pieces[1].bit_size == 8 * 8);
    REQUIRE(pieces[2].bit_size == 5);
    REQUIRE(std::get<dwarf_expression::register_result>(pieces[0].location).reg_num == 16);
    REQUIRE(std::get_if<dwarf_expression::empty_result>(&pieces[1].location) != nullptr);
    REQUIRE(std::get<dwarf_expression::address_result>(pieces[2].location)
        .address.addr() == 0xffffffff);
    REQUIRE(pieces[0].offset == 0);
    REQUIRE(pieces[1].offset == 0);
    REQUIRE(pieces[2].offset == 12);
}
```

我们手动创建了一个由三个分片组成的 DWARF 表达式。第一个分片长 4 字节，位于寄存器 16 中。第二个分片长 8 字节，没有位置。第三个分片长 12 bit，起始于地址 `0xffffffff` 处内存内部一个 5 bit 的偏移。我们创建了一个哑目标（dummy target），因为我们的解析器需要一个；然后用我们创建的数据构造一个 `sdb::dwarf_expression` 并对它求值。我们对结果发出一系列要求：应当有三个分片，且大小、内容和偏移与我们指定的相符。这些测试应当都能通过。


### 小结

在本章里，你实现了一个 DWARF 表达式的解释器，并为你的调试器添加了对读取全局变量的基础支持。你学习了 DWARF 表达式的分类、栈式虚拟机（stack machine）是如何编码的，以及调用帧信息是如何使用 DWARF 表达式的。你还在现有的栈回溯器中添加了对 DWARF 表达式的支持。

在下一章里，你将给你的 DWARF 解析器添加类型信息解析，并用这个解析器去读取、写入和可视化更复杂的变量。


### 自测题

1. DWARF 表达式可以编码哪些不同类型的位置描述？
2. 位置列表与哪一种其他 DWARF 实体拥有几乎完全相同的编码？
3. 哪一条 DWARF 表达式指令允许从栈的任意位置复制数据？
4. 哪一条 DWARF 表达式指令按规范是无法实现的？

（答案见附录）


### 附表：DWARF 表达式操作码语义一览

下表汇总了本章实现（或显式跳过）的 DWARF 表达式操作码及其语义。操作码名一律保留原文。

| 操作码 | 语义说明 |
|---|---|
| `DW_OP_reg0` … `DW_OP_reg31` | 指定变量所在的寄存器（DWARF ID 0–31）；在调用帧信息上下文中改为把该寄存器的值压栈。 |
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
| `DW_OP_piece` | 结束一个分片，操作数为该分片的字节大小。 |
| `DW_OP_bit_piece` | 结束一个分片，操作数为该分片的 bit 大小与 bit 偏移。 |
