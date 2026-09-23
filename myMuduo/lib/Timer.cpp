#include "Timer.hpp"
#include "Timestamp.hpp"
#include <atomic>

std::atomic_int64_t Timer::s_numCreated_;
// [读码思考] s_numCreated_ 用 atomic 而不是普通 int64_t，是因为 Timer 可能在任意线程构造吗？若在多 loop 环境下用普通静态变量会怎样？

// [读码思考] restart 只改 expiration_，不碰 callback_/interval_/sequence_——重复定时器的「身份」是靠 sequence_ 延续的，这对 TimerQueue 的 cancel 语义有何影响？
void Timer::restart(Timestamp now){
	if(repeat_){
		expiration_=addTime(now,interval_);
	}else{
		// [读码思考] 非重复定时器为何把 expiration_ 置为 invalid 而不是直接不管？invalid 状态在 TimerQueue::reset 里是如何被消费的？
		expiration_=Timestamp::invalid();
	}
}
