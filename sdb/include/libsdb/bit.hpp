#ifndef SDB_BIT_HPP
#define SDB_BIT_HPP

#include <cstring>
#include <vector>
#include <string_view>
#include <libsdb/types.hpp>

namespace sdb {
	// from_bytes: 用 memcpy 把原始字节重构为类型 T 的对象。
	// 原理: 避免 reinterpret_cast 严格别名（strict aliasing）违规；按 sizeof(To) 拷贝。
	template <class To>
	To from_bytes(const std::byte* bytes) {
		To ret;
		std::memcpy(&ret, bytes, sizeof(To));
		return ret;
	}

	// as_bytes: 把对象的起始地址转成 std::byte*，供按字节读写。
	// 提供 const/非 const 两个重载，保持调用处的常量正确性。
	template <class From>
	std::byte* as_bytes(From& from) {
		return reinterpret_cast<std::byte*>(&from);
	}

	template <class From>
	const std::byte* as_bytes(const From& from) {
		return reinterpret_cast<const std::byte*>(&from);
	}

	// to_byte128: 把标量装进 16 字节位模式；ret{} 零初始化是关键。
	// 只拷 sizeof(From) 字节，高位补 0 —— 小类型写大寄存器时依赖这一行为。
	template <class From>
	byte128 to_byte128(From src) {
		byte128 ret{};
		std::memcpy(&ret, &src, sizeof(From));
		return ret;
	}

	// to_byte64: 同 to_byte128，用于 8 字节位模式（如 mm 寄存器）。
	template <class From>
	byte64 to_byte64(From src) {
		byte64 ret{};
		std::memcpy(&ret, &src, sizeof(From));
		return ret;
	}

	// to_string_view: 把管道读回的字节序列当文本看，便于测试断言。
	// 仅重新解释为字符视图，不拷贝数据。
	inline std::string_view to_string_view(
		const std::byte* data, std::size_t size) {
		return { reinterpret_cast<const char*>(data), size };
	}

	inline std::string_view to_string_view(
		const std::vector<std::byte>& data) {
		return to_string_view(data.data(), data.size());
	}
}

#endif
