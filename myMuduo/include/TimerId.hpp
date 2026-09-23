#pragma once
#include "Classes.hpp"
class Timer;
// [读码思考] TimerId 同时持有 Timer* 和 sequence_ 两个字段，取消时为何要二者一起匹配？旧 Timer 已被 delete、堆地址被新 Timer 复用时，只比指针会发生什么？
class TimerId{
public:
	TimerId():timer_(nullptr),sequence_(0){}
	TimerId(Timer *timer,int64_t seq):timer_(timer),sequence_(seq){}
	// [读码思考] 为何只有 TimerQueue 是 friend？若开放公有访问 timer_/sequence_，对封装有什么破坏？
	friend class TimerQueue;
private:
	int64_t sequence_;
	Timer* timer_;
};
