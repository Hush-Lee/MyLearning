#pragma once
#include "Callback.hpp"
#include "Classes.hpp"
#include <Timestamp.hpp>
#include <atomic>
#include <cstdint>

class Timer{
public:
	// [读码思考] sequence_ 由全局 atomic 计数器分配，为何不直接用 Timer* 身份？TimerId 只靠指针取消定时器会误删谁？
	Timer(TimerCallback cb,Timestamp when,double interval):
		callback_(std::move(cb)),expiration_(when),interval_(interval),repeat_(interval>0.0),sequence_(s_numCreated_.fetch_add(1))
	{}

	// [读码思考] restart 为何用 now+interval 而不是原 expiration+interval？定时器事件被延迟处理时，两种基准会对重复定时的节奏产生什么差异？
	void restart(Timestamp now);

	// [读码思考] run() 为何是 const 且不捕获 Timestamp/Timer 自身？定时器回调若需要知道「本次到期时间」，当前接口够用吗？
	void run()const{
		callback_();
	}
	double interval()const{return interval_;}
	bool repeat()const{return repeat_;}
	Timestamp expiration()const{return expiration_;}
	int64_t sequence()const{return sequence_;}
	static int64_t numCreate(){return s_numCreated_;}
private:
	const TimerCallback callback_;
	Timestamp expiration_;
	const double interval_;
	const bool repeat_;
	const int64_t sequence_;
	static std::atomic_int64_t s_numCreated_;
};
