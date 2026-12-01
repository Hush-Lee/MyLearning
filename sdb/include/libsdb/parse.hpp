#ifndef SDB_PARSE_HPP
#define SDB_PARSE_HPP

#include <array>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

#include <libsdb/error.hpp>

namespace sdb {
// TODO(ch06): to_integral —— 把 sv 按 base 进制解析成整数 I。
// 要求：
//   - base == 16 时允许 "0x" 前缀（注意空串/单字符时别越界）；
//   - 必须恰好消费完整个字符串，多一个字符也算失败；
//   - 空串、非法字符、数值溢出都返回 std::nullopt；
//   - 失败时不能返回未初始化的值。
// 对应原书 ch06「to_integral」。
template <class I> std::optional<I> to_integral(std::string_view sv, int base = 10)
{
	return std::nullopt;
}

// TODO(ch06): to_float —— 把 sv 解析成浮点数 F。
// 要求与 to_integral 相同：必须吃完整个字符串，失败/溢出返回 std::nullopt。
// 提示：std::from_chars 有浮点重载，不需要 base 参数。
// 对应原书 ch06「to_float」。
template <class F> std::optional<F> to_float(std::string_view sv)
{
	return std::nullopt;
}

// TODO(ch06): to_integral<std::byte> 全特化 —— 先按 std::uint8_t 解析，
// 成功后再 static_cast<std::byte> 返回，失败返回 std::nullopt。
// 位置很关键：必须写在 to_integral 主模板之后、parse_vector 之前，
// 否则 parse_vector 会去实例化主模板，而 std::from_chars 没有 std::byte 重载。
// 注意：全特化不能重复写默认实参，所以这里的 base 没有 = 10。
template <> inline std::optional<std::byte> to_integral(std::string_view sv, int base)
{
	return std::nullopt;
}

// TODO(ch06): parse_vector —— 解析 "[0x00,0x01,...]" 形式的定长字节数组。
// 格式约定（与 tools/sdb.cpp 的 format lambda 输出一致）：
//   - 共 N 个元素，每个元素固定 4 个字符（0x + 两位十六进制）；
//   - 元素之间用 ',' 分隔，最后一个元素后面没有逗号；
//   - 整体以 '[' 开头、']' 结尾，不允许空格或多余字符；
//   - 任何格式错误都调用 sdb::error::send("Invalid format")。
// 注意边界：短输入不能让指针越过 text.end()（原书写法没有检查，会越界读）。
// 对应原书 ch06「parse_vector」。
template <std::size_t N> auto parse_vector(std::string_view text)
{
	return std::array<std::byte, N>{};
}
} // namespace sdb

#endif
