// =============================================================================
// module: muduo.net.timer
// file:   modules/net/timer.cppm
//
// 作用:
//   定时器内部类型，描述到期时间、回调、周期和唯一编号。
//
// 设计说明:
//   - 使用 std::chrono::steady_clock，避免系统墙上时间调整影响定时器。
//   - 与 muduo.base.timestamp 完全解耦；Timestamp 只用于日志和事件时间。
//   - Timer 是 TimerQueue 的内部实现类型，不通过 muduo 总入口导出。
//   - 拷贝和移动均删除，生命周期由 TimerQueue 通过 unique_ptr 管理。
// =============================================================================

export module muduo.net.timer;

import std;

export namespace muduo::net {

using TimerCallback = std::function<void()>;

class Timer {
public:
    using Clock = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;
    using Duration = std::chrono::microseconds;

    Timer(TimerCallback cb, TimePoint when, Duration interval);

    Timer(const Timer &) = delete;
    Timer &operator=(const Timer &) = delete;
    Timer(Timer &&) = delete;
    Timer &operator=(Timer &&) = delete;

    void run() const;

    TimePoint expiration() const noexcept;
    bool repeat() const noexcept;
    std::int64_t sequence() const noexcept;

    // 周期定时器重新计算下一次到期时间；一次性定时器不改变状态。
    void restart(TimePoint now);

    static std::int64_t numCreated() noexcept;

private:
    TimerCallback callback_;
    TimePoint expiration_;
    Duration interval_;
    bool repeat_;
    std::int64_t sequence_;

    static std::atomic<std::int64_t> s_numCreated_;
};

}  // namespace muduo::net
