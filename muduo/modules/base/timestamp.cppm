// =============================================================================
// module: muduo.base.timestamp
// file:   modules/base/timestamp.cppm
//
// 作用:
//   提供日志/HTTP 等场景使用的墙上时间类型和格式化函数。
//
// 设计说明:
//   - 保留 Timestamp 类，内部只保存 Unix 纪元的微秒时间点。
//   - 不提供 invalid/valid：Timestamp 始终表示一个真实时间点。
//   - 不提供默认构造，避免默认构造出 1970 年这种容易误用的值。
//   - 不提供比较、addTime、timeDifference：定时器使用 steady_clock，
//     Timestamp 只负责日志和事件时间。
//   - 格式化为 "YYYYMMDD HH:MM:SS[.uuuuuu]"，不使用 '-' 分隔日期，
//     避免日志格式与正则表达式字符冲突。
// =============================================================================

export module muduo.base.timestamp;

import std;

export namespace muduo {

class Timestamp {
public:
    using Clock = std::chrono::system_clock;
    using TimePoint = std::chrono::sys_time<std::chrono::microseconds>;

    static Timestamp now();

    explicit Timestamp(TimePoint tp) noexcept;

    TimePoint timePoint() const noexcept;

    // 格式化为 "YYYYMMDD HH:MM:SS[.uuuuuu]"（UTC）。
    std::string toFormattedString(bool showMicroseconds = true) const;

    static Timestamp fromUnixTime(std::time_t seconds,
                                  int microseconds = 0);

private:
    TimePoint tp_;
};

}  // namespace muduo
