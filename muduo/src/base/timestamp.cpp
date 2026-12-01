// =============================================================================
// file: src/base/timestamp.cpp
// module implementation: muduo.base.timestamp
//
// 作用:
//   实现 Timestamp 的当前时间获取、格式化输出和 Unix 时间转换。
// =============================================================================

module muduo.base.timestamp;

import std;

namespace muduo {

Timestamp Timestamp::now() {
    return Timestamp(
        std::chrono::floor<std::chrono::microseconds>(Clock::now()));
}

Timestamp::Timestamp(TimePoint tp) noexcept : tp_(tp) {}

Timestamp::TimePoint Timestamp::timePoint() const noexcept {
    return tp_;
}

std::string Timestamp::toFormattedString(bool showMicroseconds) const {
    if (showMicroseconds) {
        return std::format("{:%Y%m%d %H:%M:%S}", tp_);
    }
    return std::format(
        "{:%Y%m%d %H:%M:%S}",
        std::chrono::floor<std::chrono::seconds>(tp_));
}

Timestamp Timestamp::fromUnixTime(std::time_t seconds, int microseconds) {
    return Timestamp(TimePoint{std::chrono::seconds{seconds}} +
                     std::chrono::microseconds{microseconds});
}

}  // namespace muduo
