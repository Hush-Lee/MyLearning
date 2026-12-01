#include <libsdb/registers.hpp>
#include <libsdb/bit.hpp>
#include <libsdb/error.hpp>
#include <libsdb/process.hpp>
#include <type_traits>
#include <algorithm>

namespace {
	// widen: 把标量加宽到寄存器宽度（byte128 位模式）。
	// 原理: 小类型写大寄存器不能只拷低字节 —— 有符号数要符号扩展，浮点要按 IEEE 754 转换。
	// 用 if constexpr 在编译期分支，避免无效 static_cast 进入编译。
	template <class T>
	sdb::byte128 widen(const sdb::register_info& info, T t) {
		using namespace sdb;
		if constexpr (std::is_floating_point_v<T>) {
			if (info.format == register_format::double_float)
				return to_byte128(static_cast<double>(t));
			if (info.format == register_format::long_double)
				return to_byte128(static_cast<long double>(t));
		}
		else if constexpr (std::is_signed_v<T>) {
			if (info.format == register_format::uint) {
				switch (info.size) {
				case 2: return to_byte128(static_cast<std::int16_t>(t));
				case 4: return to_byte128(static_cast<std::int32_t>(t));
				case 8: return to_byte128(static_cast<std::int64_t>(t));
				}
			}
		}
		// 无符号/位模式：直接装入，to_byte128 高位补 0（零扩展）
		return to_byte128(t);
	}
}

// read: 从 data_ 的 info.offset 处按 format/size 解释出值，装进 variant。
// 用 as_bytes + from_bytes：字节级访问，memcpy 重建对象，规避别名问题。
sdb::registers::value sdb::registers::read(const register_info& info) const {
	auto bytes = as_bytes(data_);

	if (info.format == register_format::uint) {
		switch (info.size) {
		case 1: return from_bytes<std::uint8_t>(bytes + info.offset);
		case 2: return from_bytes<std::uint16_t>(bytes + info.offset);
		case 4: return from_bytes<std::uint32_t>(bytes + info.offset);
		case 8: return from_bytes<std::uint64_t>(bytes + info.offset);
		default: sdb::error::send("Unexpected register size");
		}
	}
	else if (info.format == register_format::double_float) {
		return from_bytes<double>(bytes + info.offset);
	}
	else if (info.format == register_format::long_double) {
		return from_bytes<long double>(bytes + info.offset);
	}
	else if (info.format == register_format::vector && info.size == 8) {
		return from_bytes<byte64>(bytes + info.offset);
	}
	else {
		return from_bytes<byte128>(bytes + info.offset);
	}
}

// write: 校验宽度 → widen 加宽 → 拷进 data_ → 经 ptrace 同步回目标进程。
// 用 std::visit 泛型 lambda 处理 variant 的全部 13 种备选类型，无需手写 13 个分支。
void sdb::registers::write(const register_info& info, value val) {
	auto bytes = as_bytes(data_);

	std::visit([&](auto& v) {
		// 允许小类型写大寄存器（widen 会补位），但不允许大类型写小寄存器
		if (sizeof(v) <= info.size) {
			auto wide = widen(info, v);
			auto val_bytes = as_bytes(wide);
			std::copy(val_bytes, val_bytes + info.size, bytes + info.offset);
		}
		else {
			error::send("mismatched register and value sizes");
		}
	}, val);

	// FPR: PTRACE_POKEUSER 在 x64 上不支持 x87 区，必须整批 SETFPREGS
	if (info.type == register_type::fpr) {
		proc_->write_fprs(data_.i387);
	}
	else {
		// PTRACE_POKEUSER 要求偏移 8 字节对齐；ah/bh/ch/dh 偏移 +1，需对齐回 super 起点
		auto aligned_offset = info.offset & ~0b111;
		proc_->write_user_area(aligned_offset,
			from_bytes<std::uint64_t>(bytes + aligned_offset));
	}
}
