## 第 4 章　管道、procfs 与自动化测试

> 本章对应原书第 51–66 页。

> 我把震颤送过海面，只为听见你的微笑。

在上一章里，你实现了一个 `sdb::process` 类型，它能够在你的计算机上启动或附加到一个进程。在本章中，你将为此类型编写自动化测试，并实现调试器与被调试进程（inferior）之间的错误通信。你还会学到如何使用 Linux 的 proc 文件系统（procfs）来获取既有进程的信息。

### 测试用例

到目前为止，我们的测试一直是临时、手工进行的。只要调试器只包含两三个简单函数，这样做尚可接受；但随着代码规模变大，手工测试很快就会变得不可行。我们应当创建一个自动化测试套件，以保证在修改代码时不会让任何已有功能发生回退。

目前，`sdb::process` 具备四项功能：启动一个进程、附加（attach）到既有进程、让进程继续（continue），以及等待进程收到信号。这些功能各有若干错误情形，我们可以列举如下：

**启动一个进程**

- `PTRACE_TRACEME` 权限不足
- 无法执行该程序

**附加（attach）到既有进程**

- 无效 PID
- `PTRACE_ATTACH` 权限不足

**让进程继续（continue）**

- 进程已经终止

**等待进程收到信号**

- 进程已经终止

其中一些错误情形比其他更难以测试（例如，`PTRACE_TRACEME` 只有在系统配置有误时才会真正失败），但我们应该尽可能多地测试它们，同时也要测试一切顺利的情形。我们将从测试 `sdb::process::launch` 开始。

### 测试进程启动

我们来写一个测试，确认如果用 `sdb::process` 启动一个程序，系统上就会创建一个进程。我们将使用你在第 1 章配置好的 Catch2。把 `sdb/test/tests.cpp` 的现有内容替换为如下代码：

```cpp
#include <catch2/catch_test_macros.hpp>
#include <libsdb/process.hpp>

using namespace sdb;

namespace {
  ❶ bool process_exists(pid_t pid);
}

❷ TEST_CASE("process::launch success", "[process]") {
    auto proc = process::launch("yes");
  ❸ REQUIRE(process_exists(proc->pid()));
}
```

稍后我们会写一个函数来检查进程是否存在，因此先在这里声明它 ❶。我们定义了这个测试用例子以确认 `process::launch` 能正常工作 ❷。我们用 `[process]` 给测试用例打上标签，这样在写出更多测试之后，就可以用 `./tests [process]` 只运行与 `sdb::process` 相关的测试用例。我们启动进程，并要求系统中存在一个具有所记录 PID 的进程 ❸。

现在我们需要实现 `process_exists`。在 Linux 上，一种实现方式是借助 `kill` 系统调用（syscall）。如果你以信号 0 调用 `kill`，它并不会向进程发送信号，但仍会执行实际发送信号时会做的存在性与权限检查：

```cpp
#include <sys/types.h>
#include <signal.h>

namespace {
    bool process_exists(pid_t pid) {
        auto ret = kill(pid, 0);
      ❶ return ret != -1 and errno != ESRCH;
    }
}
```

当 `kill` 因为进程不存在而失败时，它会返回 -1 并把 `errno` 设为 `ESRCH`。为了检查进程是否存在，我们在 ❶ 处返回一个指示，表明这两个条件是否都为假。当你构建并运行测试时，应当能看到它通过。

我们再写一个测试，确认当要求启动一个不存在的程序时，`sdb::process` 会抛出 `sdb::error` 异常。Catch2 正好提供了一个方便的宏来做这件事：

```cpp
#include <libsdb/error.hpp>

TEST_CASE("process::launch no such program", "[process]") {
    REQUIRE_THROWS_AS(process::launch("you_do_not_have_to_be_good"), error);
}
```

`REQUIRE_THROWS_AS` 宏会确保给定表达式抛出指定类型的异常。除非你是狂热的 Mary Oliver 粉丝，否则你的 `PATH` 环境变量里大概不会有一个叫作 `you_do_not_have_to_be_good` 的程序。（如果你确实有，就把程序名改成别的什么。）

当你构建并运行这个测试时，你会注意到，与我们期望的相反，测试失败了，因为我们没有遇到任何异常：

```text
tests is a Catch2 host application.
Run with -? for options

-------------------------------------------------------------------------------
process::launch no such program
-------------------------------------------------------------------------------


                 ../../../test/tests.cpp:20
                 ...............................................................................

                 ../../../test/tests.cpp:21: FAILED:
                   REQUIRE_THROWS_AS( process::launch("you_do_not_have_to_be_good"), error )
                 because no exception was thrown where one was expected:

                 ===============================================================================
                 test cases: 2 | 1 passed | 1 failed
                 assertions: 2 | 1 passed | 1 failed
```

这是怎么回事？嗯，我们在 `process::launch` 内部是这样检查 `execlp` 失败情形的：

```cpp
if (pid == 0) {
    if (ptrace(PTRACE_TRACEME, 0, nullptr, nullptr) < 0) {
        error::send_errno("Tracing failed");
    }
    if (execlp(path.c_str(), path.c_str(), nullptr) < 0) {
        error::send_errno("Exec failed");
    }
}
```

正如你可能已经想明白的，问题在于：子进程抛出了异常，却没有把这个异常发送给父进程。为了纠正这个问题，我们来讨论一下父进程与子进程之间的通信。

### 用于进程间通信的管道

C++ 异常不会跨进程流动。为了在调试器进程与被调试进程（inferior）之间传递错误，我们需要使用其他某种机制，比如管道（pipe）。在 Unix 中，管道是进程间的单向通信通道：从管道一端写入的数据，可以从另一端读出。管道是一种带缓冲的通信形式，在被读取之前，默认最多可保留 64KiB 的数据。

你可以用 `pipe` 系统调用（syscall）以编程方式创建管道：

```cpp
#include <unistd.h>

int fds[2];
pipe(fds);
```

`pipe` 函数会创建一条管道，把管道读取端的文件描述符放入 `fds[0]`，把写入端的文件描述符放入 `fds[1]`。另一个函数 `pipe2` 允许你在创建管道时为其设置标志，例如让进程调用某个 `exec*` 函数时强制关闭该管道。我们将把它用于进程间通信（IPC）。

与管道交互有点笨拙，而且要求我们调用较老的 C API。由于本书后续还会多次用到管道，我们来写一个小封装把代码理顺。在 `sdb/include/libsdb/pipe.hpp` 中创建 `sdb::pipe` 类型：

```cpp
#ifndef SDB_PIPE_HPP
#define SDB_PIPE_HPP

#include <vector>
#include <cstddef>

namespace sdb {
    class pipe {
    public:
     ❶ explicit pipe(bool close_on_exec);
        ~pipe();

         int get_read() const { return fds_[read_fd]; }
         int get_write() const { return fds_[write_fd]; }
         int release_read();
         int release_write();
         void close_read();
         void close_write();

     ❷ std::vector<std::byte> read();
         void write(std::byte* from, std::size_t bytes);

    private:
     ❸ static constexpr unsigned read_fd = 0;
        static constexpr unsigned write_fd = 1;
        int fds_[2];
    };
}

#endif
```

我们在这里做了一堆操作，但没有哪件特别复杂。构造函数 ❶ 的 `close_on_exec` 参数告诉管道：如果进程调用了 `exec`，是否应当自动关闭文件描述符。在我们要用另一个进程替换当前进程、又不希望残留重复的文件句柄时，这正是我们想要的行为。我们声明了一个析构函数来做必要的清理，接着又声明了一些操作，用于获取、释放和关闭管道的两端。

我们还需要在原始字节上操作的读、写函数 ❷。C++17 新增的 `std::byte` 类型表示单个字节。它比 `char` 更契合我们的需求，因为 `char` 在 C++ 中还有别的用途，并且允许像整数算术这样的操作——而在与原始内存打交道时，我们应当避免这类操作。

最后，几个私有成员 `read_fd` 和 `write_fd` 让错误索引 `fds_`（它保存着实际的文件描述符）变得更困难 ❸。注意，这个封装遵循了资源获取即初始化（RAII）的思路，如下面的专栏所述。

> **资源获取即初始化（RAII）**
>
> C++ 程序员真爱用缩写，是吧？抛开这个怪名字不谈，RAII 的意思是：对象在构造时获取它运作所需的全部资源和不变式，并在析构时释放所有已获取的资源。`std::vector` 类型就是 RAII 的经典例子，它在内部管理动态内存，当向量被销毁时这些内存会自动释放：
>
> ```cpp
> {
>     std::vector<int> is {0,1,2,3};
> }
> ```
>
> 在这个例子中，对象在构造时获取了足以存储四个 int 值的动态分配内存。当它在作用域末尾被销毁时，内存会自动释放；我们无需记得调用某个函数去做清理。

把 `pipe.cpp` 加入 `sdb/src/CMakeLists.txt`：

```cmake
add_library(libsdb process.cpp pipe.cpp)
```

现在在 `sdb/src/pipe.cpp` 中实现各成员函数，先从构造函数开始：

```cpp
#include <unistd.h>
#include <fcntl.h>
#include <libsdb/pipe.hpp>
#include <libsdb/error.hpp>

sdb::pipe::pipe(bool close_on_exec) {
  ❶ if (pipe2(fds_, close_on_exec ? O_CLOEXEC : 0) < 0) {
        error::send_errno("Pipe creation failed");
    }
}
```

当 `close_on_exec` 为 true 时，我们会向 `pipe2` 传入 `O_CLOEXEC` ❶，以保证管道在我们调用 `execlp` 时被关闭。否则，由于重复的文件描述符，进程在尝试从管道读取时会挂起。当然，我们也记得做错误检查。

接下来实现析构函数以及 `release_*` 和 `close_*` 函数：

```cpp
#include <utility>

sdb::pipe::~pipe() {
    close_read();
    close_write();
}

int sdb::pipe::release_read() {
 ❶ return std::exchange(fds_[read_fd], -1);
}

int sdb::pipe::release_write() {
    return std::exchange(fds_[write_fd], -1);
}

void sdb::pipe::close_read() {
    if (fds_[read_fd] != -1) {
        close(fds_[read_fd]);
        fds_[read_fd] = -1;
    }
}

void sdb::pipe::close_write() {
    if (fds_[write_fd] != -1) {
        close(fds_[write_fd]);
        fds_[write_fd] = -1;
    }
}
```

析构函数会关闭管道的读取端和写入端。`release_*` 这两个函数会返回管道对应那一端的当前文件描述符，并将其设为一个「空」文件描述符（这里我们用 -1）。`std::exchange(a, b)` ❶ 这个方便的小助手等价于 `auto tmp = a; a = b; return tmp;`，它位于 `<utility>` 头文件中。`close_*` 这两个函数会在对应文件描述符有效时对其调用 `close`，并将其设为 -1。

最后，加上 `read` 和 `write` 函数，用于从管道读取和向管道写入。当调用者请求读取时，我们只读取一批最多 1,024 字节的数据，这对我们的需求已经足够：

```cpp
std::vector<std::byte> sdb::pipe::read() {
 ❶ char buf[1024];
    int chars_read;
 ❷ if ((chars_read = ::read(fds_[read_fd], buf, sizeof(buf))) < 0) {
        error::send_errno("Could not read from pipe");
    }

    auto bytes = reinterpret_cast<std::byte*>(buf);
    return std::vector<std::byte>(bytes, bytes + chars_read);
}

 ❸ void sdb::pipe::write(std::byte* from, std::size_t bytes) {
    if (::write(fds_[write_fd], from, bytes) < 0) {
        error::send_errno("Could not write to pipe");
    }
}
```

在 `sdb::pipe::read` 内部，我们先声明一个包含 1,024 个字符的数组 ❶ 作为缓冲区。这里用 `char` 而不是 `std::byte`，是因为 `read` 期望这种类型。我们调用 `::read` 从管道的读取端把数据填入缓冲区 ❷，并记下实际读到的字符数，因为管道里的字符数多半少于 1,024。我们在 `read` 前面加两个冒号，以确保调用的一定是全局命名空间里的 `read` 函数，而不是别的什么 `read`。最后，我们用得到的数据填充一个 `std::vector<std::byte>` 并返回。

实现 `sdb::pipe::write` 要简单得多；我们拿给定的数据调用 `::write` 并做错误检查 ❸。

现在我们来给 `sdb::process` 加一条管道，用于在生成新进程时传递错误。在 `launch` 的开头，我们先创建管道，再调用 `fork`。按如下方式修改 `sdb/src/process.cpp`：

```cpp
#include <libsdb/pipe.hpp>

std::unique_ptr<process> process::launch(std::filesystem::path path) {
  ❶ pipe channel(/*close_on_exec=*/true);
    --snip--
}
```

注意，必须在 `fork` 之前调用 `pipe`，否则你的管道将无法工作；两个进程中的管道会是完全不同的两套。此外，我们会调用 `execlp`，并且希望此时管道已经关闭，以免留下过期的文件描述符。因此，我们向 `sdb::pipe` 构造函数传入 `true` ❶。

如果我们处于子进程，就调用 `ptrace` 和 `execlp`；一旦遇到任何错误，就用管道把错误信息写回父进程：

```cpp
namespace {
  ❶ void exit_with_perror(
        sdb::pipe& channel, std::string const& prefix) {
      ❷ auto message = prefix + ": " + std::strerror(errno);
        channel.write(
            reinterpret_cast<std::byte*>(message.data()), message.size());
        exit(-1);
    }
}

std::unique_ptr<process> process::launch(std::filesystem::path path) {
    --snip--
    if (pid == 0) {
      ❸ channel.close_read();
        if (ptrace(PTRACE_TRACEME, 0, nullptr, nullptr) < 0) {
            exit_with_perror(channel, "Tracing failed");
        }
        if (execlp(path.c_str(), path.c_str(), nullptr) < 0) {
            exit_with_perror(channel, "exec failed");
        }
    }
    --snip--
}
```

这里引入了一个新函数 `exit_with_perror`，它会把 `errno` 的某种表示连同给定的消息前缀一起写入管道 ❶。就像当初写 `sdb::error` 时那样，我们用 `std::strerror` 根据 `errno` 得到一条消息，并把它追加到给定前缀之后 ❷。我们把这条消息通过管道发送出去，然后以一个错误码退出。在 Linux 上，错误码 -1 是表达「总之就是出了点问题」这类错误的惯用值。

确认自己处于子进程之后，我们关闭它的管道读取端 ❸，因为我们不会用到它。父进程则会关闭它的写入端。在父进程一侧，我们读取管道的另一端，如果子进程往里写了任何内容，就抛出一个异常：

```cpp
std::unique_ptr<process> process::launch(std::filesystem::path path) {
    --snip--
    channel.close_write();
    auto data = channel.read();
  ❶ channel.close_read();

  ❷ if (data.size() > 0) {
        waitpid(pid, nullptr, 0);
        auto chars = reinterpret_cast<char*>(data.data());
        error::send(std::string(chars, chars + data.size()));
    }

    std::unique_ptr<process> proc (
        new process(pid, /*terminate_on_end=*/true));
    proc->wait_on_signal();

    return proc;
}
```

我们关闭管道的写入端，读取可能经读取端发送过来的任何消息，然后关闭读取端 ❶。一定要做到：一旦不再需要文件描述符，就立刻关闭它。子进程中的那份文件描述符会自动关闭，因为我们在创建 `channel` 时把 `close_on_exec` 参数设成了 `true`。如果我们从读取端读到了东西 ❷，就等待子进程终止，并以给定的消息发出一个错误。现在，只要启动子进程时出了任何错误，父进程都会抛出一个异常。我们用 `std::string` 那个接受起始指针和结束指针的构造函数来拷贝字符串数据，从而构造出传给 `error::send` 的参数。

既然我们已经把管道加入了代码，当前测试套件里的所有测试都应该能通过，因为 `sdb::process` 在启动失败时会正确地抛出异常。接下来，我们将测试附加（attach）和恢复（resume）函数。为此，我们需要一种向操作系统查询既有进程信息的方法。

### Linux 的 procfs

当我们测试 `sdb::process::launch` 时，我们想要确认：为我们尝试启动的程序，系统上确实创建了一个真实的进程。然而在测试附加（attach）时，进程已经存在；我们转而想确认自己确实已经附加到该程并且中止了它的执行。幸运的是，Linux 把做到这一点的方法作为 proc 文件系统（procfs）的一部分提供给了我们——它让我们通过文件来检视系统上正在运行的进程。

在编写一款能用的调试器的征途上，我们会多次遇到 procfs。最基础地讲，它是一个位于 `/proc` 的虚拟文件系统，呈现了关于系统上各种活动的海量信息宝藏，并以看起来像硬盘上普通文件的形式组织起来。就当前目标而言，我们感兴趣的是进程 stat 文件，它们位于 `/proc/<pid>/stat`，提供关于某个给定进程状态的高层信息，例如该进程正在运行的可执行文件名、其父进程的 PID、它已经运行的时间，以及——对我们最为重要的——当前进程的执行状态。

举个例子，下面是我写书时本机上的 init 进程的状态，可通过 `/proc/1/stat` 访问：

```text
1 (init) S 0 0 0 0 -1 4194560 3081 315 3 66 10 39 1 0 20 0 2 0 71 1224704
201 18446744073709551615 1 1 0 0 0 0 65536 2147090174 0 0 0 0 17 0 0 0 4
0 0 0 0 0 0 0 0 0 0
```

第一个值 `1` 是进程的 PID；第二个值 `(init)` 是可执行文件的名称，括在括号里；第三个值 `S` 是执行状态。我们关心的正是这第三项。在进程 stat 文件中，它可以取以下选项之一：

| 状态 | 含义 |
|---|---|
| `R` | 运行中（Running） |
| `S` | 在可中断等待中睡眠（Sleeping in an interruptible wait） |
| `D` | 在不可中断磁盘睡眠中等待（Waiting in uninterruptible disk sleep） |
| `Z` | 僵尸进程（Zombie） |
| `T` | 被信号停止；或在 Linux 2.6.33 之前为被追踪停止（trace stopped） |
| `t` | 追踪停止（tracing stop，从 Linux 2.6.33 起） |
| `W` | 分页（Paging，仅 Linux 2.6.0 之前） |
| `X` | 已死亡（Dead，从 Linux 2.6.0 起） |
| `x` | 已死亡（Dead，仅 Linux 2.6.33 至 3.13） |
| `K` | 唤醒杀死（Wakekill，仅 Linux 2.6.33 至 3.13） |
| `W` | 唤醒中（Waking，仅 Linux 2.6.33 至 3.13） |
| `P` | 已停放（Parked，仅 Linux 3.9 至 3.13） |

这份列表会随你使用的内核版本而有所不同。即便如此，可能的状态还是相当多（而且有些比喻混在一起——一个进程可以死亡、变成僵尸，或是正在唤醒，但也可能被「停放」）。我们关心的是 `t`，即追踪停止（tracing stop）。我们来写一个函数，在 `sdb/test/tests.cpp` 中取回这个状态：

```cpp
#include <fstream>

namespace {
    char get_process_status(pid_t pid) {
      ❶ std::ifstream stat("/proc/" + std::to_string(pid) + "/stat");
        std::string data;
      ❷ std::getline(stat, data);
      ❸ auto index_of_last_parenthesis = data.rfind(')');
      ❹ auto index_of_status_indicator = index_of_last_parenthesis + 2;
        return data[index_of_status_indicator];
    }
}
```

我们打开给定 PID 的 stat 文件 ❶，并读取它所包含的那一行数据 ❷。我们假设该文件一定存在，因为我们只会在「已知存在一个具有该 PID 的运行中进程」的情境下使用这个函数。要安全地拿到我们想要的状态指示符，一个简单的办法是：找到该行中最后一个右括号的索引 ❸，然后向右移动两个字符 ❹。

你或许会想，我们可以按空格切分这个文件，然后取第三项。然而，文件名里可能包含空格，所以这种做法会失败。你也不能去做括号配对，因为文件名里可能含有未匹配的括号。举个例子，如果用户把文件命名为 `pathological)`，那么 `/proc/<pid>/stat` 文件看起来就会像这样：

```text
11259 (pathological )) R 10381 11259 10381 34816 11260 4194304 191 0 0 0
241 404 0 0 20 0 1 0 9608606 3276800 250 18446744073709551615 93841231659008
93841231670534 140730348743840 0 0 0 0 0 0 0 0 0 17 6 0 0 0 0 0 93841231682592
93841231683604 93841253511168 140730348745569 140730348745586 140730348748775 0
```

注意那个空格和未匹配的括号。在编写系统工具时，我们必须操心这类事情；用户可是会乱来的。有了这个支撑函数，我们就可以测试附加（attach）函数了。

### 测试进程附加

像往常一样，我们在 `sdb/test/tests.cpp` 中实现附加（attach）函数的测试：

```cpp
TEST_CASE("process::attach success", "[process]") {
    auto pid = /* launch program without attaching */;
    auto proc = process::attach(pid);
    REQUIRE(get_process_status(pid) == 't');
}
```

我们可以写一个函数来启动某个测试程序而不附加到它。但是 `process::launch` 里已经有负责启动的代码了。更好的做法是让附加（attach）在 `process::launch` 中变成可选的，这样就能复用它。我们将给 `launch` 增加一个选项，用来决定要不要调试所启动的进程，并用对象里的一个新成员来记录这一点。在 `sdb/include/libsdb/process.hpp` 中做如下修改：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        static std::unique_ptr<process> launch(
            std::filesystem::path path, ❶ bool debug = true);
        --snip--

    private:
        process(pid_t pid, bool terminate_on_end, ❷ bool is_attached)
             : pid_(pid),
               terminate_on_end_(terminate_on_end),
               is_attached_(is_attached)
        {}

         --snip--
      ❸ bool is_attached_ = true;
    };
}
```

我们给 `sdb::process::launch` 增加了一个 `debug` 参数 ❶，调用者可以用它来指定是否附加到所启动的进程。我们还给私有构造函数增加了一个 `is_attached` 参数 ❷，以及一个 `is_attached_` 成员 ❸。现在 `sdb/src/process.cpp` 需要一些配套改动：

```cpp
std::unique_ptr<process> process::launch(
      std::filesystem::path path, ❶ bool debug) {
    --snip--

  ❷ if (debug and ptrace(PTRACE_TRACEME, 0, nullptr, nullptr) < 0) {
        exit_with_perror(channel, "Tracing failed");
    }
    --snip--

    std::unique_ptr<process> proc (
        new process(pid, /*terminate_on_end=*/true, ❸ debug));

  ❹ if (debug) {
        proc->wait_on_signal();
    }

    return proc;
}
```

我们更新了 `launch` 的签名 ❶，并为 `PTRACE_TRACEME` 调用加了保护，使其仅在调用者请求了调试时才运行 ❷。我们把新参数传给 `process` 的私有构造函数 ❸。最后，如果我们不启动追踪，就不应该在 `fork` 之后等待信号 ❹，因为进程在 `exec` 调用之后不会自动停止。我们也更新了 `process::attach` 中对私有构造函数的调用：

```cpp
std::unique_ptr<process> process::attach(pid_t pid) {
    --snip--
    std::unique_ptr<process> proc (
        new process(pid, /*terminate_on_end=*/false, ❶ /*attached=*/true));

    proc->wait_on_signal();

    return proc;
}
```

因为我们正在附加到一个进程，所以把 `process` 构造函数的 `is_attached` 参数设为 `true` ❶。

我们应当先检查一下，在 `~process` 里是否需要调用 `PTRACE_DETACH`，然后再执行：

```cpp
process::~process() {
    if (pid_ != 0) {
        int status;
     ❶ if (is_attached_) {
            if (state_ == process_state::running) {
                kill(pid_, SIGSTOP);
                waitpid(pid_, &status, 0);
            }
            ptrace(PTRACE_DETACH, pid_, nullptr, nullptr);
            kill(pid_, SIGCONT);
        }
        --snip--
    }
}
```

如果我们尚未附加，就不想执行脱离（detach）；因此我们先检查 `is_attached_` ❶。现在我们可以更新测试了：

```cpp
TEST_CASE("process::attach success", "[process]") {
    auto target = ❶ process::launch("targets/run_endlessly", false);
    auto proc = process::attach(target->pid());
    REQUIRE(get_process_status(target->pid()) == 't');
}
```

我们用对 `process::launch` 的调用替换掉原来的注释 ❶，并确保把 `false` 作为第二个参数传入，这样我们就不会附加到新进程上。

我们将写一个小程序，让它在不向控制台输出任何内容的前提下无限循环，并将其整合进测试构建里。你可以把它看作手工打造的 `yes`。新建一个名为 `sdb/test/targets` 的目录，并在其中创建一个名为 `run_endlessly.cpp` 的文件，内容如下：

```cpp
int main() {
    volatile int i;
    while (true) i = 42;
}
```

为什么不直接写 `while (true) {}`？空无限循环在技术上属于 C++17 中的未定义行为，而我们想避免遇到任何奇怪的问题，所以就向一个 `volatile` 变量写入，从而把自己留在已定义行为的安全范围内。

在 `sdb/test/targets` 内新建一个 `CMakeLists.txt`，用来创建一个测试可执行文件：

```cmake
add_executable(run_endlessly run_endlessly.cpp)
```

然后，在 `sdb/test/CMakeLists.txt` 中包含这个子目录：

```cmake
--snip--
add_subdirectory("targets")
```

这个测试应该能通过，让我们可以继续测试传入无效 PID 的情形：

```cpp
TEST_CASE("process::attach invalid PID", "[process]") {
    REQUIRE_THROWS_AS(process::attach(0), error);
}
```

附加到 PID 0 应当失败，从而让我们拿到一个异常，测试因此通过。

我们已经完成了 `process::attach` 的测试。接下来进入本章我们要测试的最后一个函数：`sdb::process::resume`。可以认为 `wait_on_signal` 已经测试过了，因为我们在大多数其他测试里都依赖了它。

### 测试进程恢复

为了评估进程恢复的代码，我们将测试「让有效进程和无效进程都继续（continue）」这两类情形。在每一类中，我们既测试由 sdb 启动的进程，也测试既有的进程。让我们从成功情形开始，代码写在 `sdb/test/tests.cpp` 中：

```cpp
TEST_CASE("process::resume success", "[process]") {
  ❶ {
        auto proc = process::launch("targets/run_endlessly");
        proc->resume();
        auto status = get_process_status(proc->pid());
      ❷ auto success = status == 'R' or status == 'S';
        REQUIRE(success);
    }

    {
      ❸ auto target = process::launch("targets/run_endlessly", false);
        auto proc = process::attach(target->pid());
        proc->resume();
        auto status = get_process_status(proc->pid());
        auto success = status == 'R' or status == 'S';
        REQUIRE(success);
    }
}
```

为了在同一个测试用例中复用变量名又避免冲突，我们创建代码块来限定它们的使用范围。先开启一个新代码块 ❶，启动 `run_endlessly` 程序，然后让它恢复（resume）。这个进程的状态应该是 `R`（运行中）或 `S`（睡眠中），前提是它正在等待操作系统调度 ❷。

我们还测试了这种情形：先启动进程，直到它已经在运行时才附加（attach）到它。唯一的区别在于，我们把 `false` 作为第二个参数传给 `process::launch` ❸，然后再用它的 PID 调用 `process::attach`。

为了测试「尝试继续（continue）一个已经终止的程序时会报错」，我们来写一个小程序，让它在 `sdb/test/targets/end_immediately.cpp` 中立即退出：

```cpp
int main() {}
```

连一句「Hello, world!」都没有。我们把这个程序加入 `sdb/test/target/CMakeLists.txt`：

```cmake
--snip--
add_executable(end_immediately end_immediately.cpp)
```

然后，我们就可以写出这些测试了：

```cpp
TEST_CASE("process::resume already terminated", "[process]") {
    auto proc = process::launch("targets/end_immediately");
    proc->resume();
    proc->wait_on_signal();
    REQUIRE_THROWS_AS(proc->resume(), error);
}
```

这个测试先启动进程，让它恢复（resume），然后用 `wait_on_signal` 等待它终止。在终止之后，我们确认调用 `resume` 会抛出一个异常。我们在这里没有测试附加（attach），因为等到我们调用 `process::attach` 时，进程可能已经执行完了。写完所有测试，本章也就到此结束。

### 小结

在本章中，你学到了如何使用管道在进程之间通信。你写了一个类型来管理管道的写入端和读取端，并用它为上章的进程启动代码实现了自动化测试。你还学到了如何从 Linux 的 procfs 中获取既有进程的信息。

在下一章中，你将在此基础上扩展你的调试器，使其具备读写 CPU 寄存器的能力。

### 自测题

1. 管道促成的是何种通信？
2. 管道的数据缓冲区默认大小是多少？
3. `pipe2` 函数提供了而 `pipe` 函数没有的什么功能？
4. Linux 文件系统的哪一部分可供读取，以获取系统上进程的信息？
5. 可以读取哪个具体文件来获取进程的高层信息，例如其执行状态和 PID？

（答案见附录）
