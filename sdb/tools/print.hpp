#ifndef SDB_PRINT_HPP
#define SDB_PRINT_HPP

#include <cstdio>
#include <format>
#include <string>
#include <utility>

// 本项目按 C++20 编译，而 std::print/std::println 是 C++23 才进标准库的。
// 这里用 C++20 已有的 <format>（std::format）实现同名的 print/println，
// 让工具层在 C++20 下就能用上 23 风格的输出。
// 格式串参数用 std::format_string：它是非推导语境（内部包了 type_identity_t），
// 编译期就能校验格式串与实参是否匹配，写错当场报错而不是运行期炸。
namespace sdb::cli {
	// print: 按 fmt 格式化 args 并写到 stdout，不换行。
	// 分工：std::format 只负责编译期校验 + 拼串，真正落到 stdout 的是 printf。
	// 这样输出与 libedit 的 readline（同为 C stdio）共用 stdout 缓冲区，
	// 提示符 sdb> 和命令回显天然同流、顺序不会错乱。
	template <class... Args>
	void print(std::format_string<Args...> fmt, Args&&... args) {
		auto text = std::format(fmt, std::forward<Args>(args)...);
		std::printf("%s", text.c_str());
	}

	// println: 同 print，末尾补 '\n'（对应 std::println 的语义）。
	// 不再手动刷新：stdout 挂在终端上是行缓冲，'\n' 自然把这一行冲出去；
	// 重定向到文件/管道时是全缓冲，攒着批量写反而更省 syscall。
	template <class... Args>
	void println(std::format_string<Args...> fmt, Args&&... args) {
		print(fmt, std::forward<Args>(args)...);
		std::printf("\n");
	}
}

#endif
