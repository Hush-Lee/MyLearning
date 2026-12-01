// =============================================================================
// file: src/net/timer.cpp
// module implementation: muduo.net.timer
//
// 作用:
//   实现 Timer 的构造、回调执行、到期时间查询和周期重排。
// =============================================================================

module muduo.net.timer;

import std;

namespace muduo::net {

std::atomic<std::int64_t> Timer::s_numCreated_{0};

Timer::Timer(TimerCallback cb, TimePoint when, Duration interval)
    : callback_(std::move(cb)),
      expiration_(when),
      interval_(interval),
      repeat_(interval > Duration::zero()),
      sequence_(s_numCreated_.fetch_add(1, std::memory_order_relaxed) + 1) {}

void Timer::run() const {
    callback_();
}

Timer::TimePoint Timer::expiration() const noexcept {
    return expiration_;
}

bool Timer::repeat() const noexcept {
    return repeat_;
}

std::int64_t Timer::sequence() const noexcept {
    return sequence_;
}

void Timer::restart(TimePoint now) {
    if (repeat_) {
        expiration_ = now + interval_;
    }
}

std::int64_t Timer::numCreated() noexcept {
    return s_numCreated_.load(std::memory_order_relaxed);
}

}  // namespace muduo::net
