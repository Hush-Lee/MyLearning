#ifndef SDB_REGISTERS_HPP
#define SDB_REGISTERS_HPP

#include <sys/user.h>
#include <variant>
#include <cstdint>
#include <libsdb/register_info.hpp>
#include <libsdb/types.hpp>

namespace sdb {
	class process;

	// registers: 某个进程全部寄存器的本地缓存（struct user 布局）。
	// 实例唯一、不可拷贝：只允许宿主 process 创建持有。
	// 读写先改 data_，再经 ptrace 同步回目标进程。
	class registers {
	public:
		// 禁默认构造/拷贝：寄存器状态与具体进程绑定，不能复制出第二份。
		registers() = delete;
		registers(const registers&) = delete;
		registers& operator=(const registers&) = delete;

		// value: 寄存器内容的类型标签联合体（std::variant）。
		// 寄存器宽度/解释各异（8/16/32/64 位整数、浮点、80 位 x87、128 位向量），
		// 类型只能在运行时由 size+format 决定，variant 自带标签可安全取出。
		using value = std::variant<
			std::uint8_t, std::uint16_t, std::uint32_t, std::uint64_t,
			std::int8_t, std::int16_t, std::int32_t, std::int64_t,
			float, double, long double,
			byte64, byte128>;

		// read: 按 info.offset/size/format 从 data_ 取出对应寄存器值。
		value read(const register_info& info) const;
		// write: 把 val 写回 data_ 并同步到目标进程（含宽度加宽与对齐处理）。
		void write(const register_info& info, value val);

		// read_by_id_as: 查条目 + read + std::get<T> 一步到位。
		// 模板参数 T 是编译期锁定的取出类型（variant 不能隐式转标量）。
		template <class T>
		T read_by_id_as(register_id id) const {
			return std::get<T>(read(register_info_by_id(id)));
		}

		// write_by_id: 按枚举 ID 写入，内部委托 write。
		void write_by_id(register_id id, value val) {
			write(register_info_by_id(id), val);
		}

	private:
		// friend process + 私有构造 = 双锁：只有 process 能构造本对象。
		// friend 只授予访问权，所有权仍归 process（成员持有，析构随宿主）。
		friend process;
		registers(process& proc) : proc_(&proc) {}

		user data_;        // struct user 本地缓存，布局与内核 user area 一致
		process* proc_;    // 回指宿主（观察指针，不拥有），用于 ptrace 写回
	};
}

#endif
