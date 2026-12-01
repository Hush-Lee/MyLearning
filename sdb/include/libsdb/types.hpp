#ifndef SDB_TYPES_HPP
#define SDB_TYPES_HPP

#include <array>
#include <cstdint>
#include <cstddef>

namespace sdb {
// byte64/byte128: 寄存器原始位模式的定宽容器（mm=8 字节，xmm/st=16 字节）。
// 用 std::array 而非 C 数组：C 数组会退化为指针、丢失长度，且无法作为 variant 备选类型。
// 适用于没有单一标量对应的寄存器内容（SIMD/x87 位模式）。
using byte64 = std::array<std::byte, 8>;
using byte128 = std::array<std::byte, 16>;
class virt_addr {
      public:
	virt_addr() = default;
	explicit virt_addr(std::uint64_t addr) : addr_(addr) {}
	std::uint64_t get() const { return addr_; }

	// TODO(ch06): 补全 virt_addr 的地址运算与比较。
	// 原书把方法名写作 addr()，此处保留你已有的 get()，实现时二选一即可。
	// 下面只给声明，函数体留给你读完参考源码后写（原书都是类内 inline）。
	operator std::uint64_t() const;          // 隐式取出裸地址
	virt_addr operator+(std::int64_t offset) const;
	virt_addr operator-(std::int64_t offset) const;
	virt_addr& operator+=(std::int64_t offset);
	virt_addr& operator-=(std::int64_t offset);
	bool operator==(const virt_addr& other) const;
	bool operator!=(const virt_addr& other) const;
	bool operator<(const virt_addr& other) const;
	bool operator<=(const virt_addr& other) const;
	bool operator>(const virt_addr& other) const;
	bool operator>=(const virt_addr& other) const;

      private:
	std::uint64_t addr_ = 0;
};
} // namespace sdb

#endif
