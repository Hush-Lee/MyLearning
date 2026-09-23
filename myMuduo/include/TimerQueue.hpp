#pragma once
#include <Classes.hpp>
#include <Callback.hpp>
#include <EventLoop.hpp>
#include <TimerId.hpp>
#include <Channel.hpp>
#include <set>
#include <utility>

class TimerQueue:noncopyable{
public:
	explicit TimerQueue(EventLoop* loop);
	~TimerQueue();
	TimerId addTimer(TimerCallback cb,Timestamp when,double interval);
	void cancel(TimerId timerid);
private:
	// [读码思考] TimerList 用 set<pair<Timestamp,Timer*>> 按到期时间排序，为何还要并行维护 ActiveTimerSet？只留一个容器做 cancel 会遇到什么困难？
	using Entry=std::pair<Timestamp,Timer*>;
	using TimerList=std::set<Entry>;
	using ActiveTimer=std::pair<Timer*,int64_t>;
	using ActiveTimerSet=std::set<ActiveTimer>;

	void addTimerInLoop(Timer* timer);
	void cancelInLoop(TimerId timerId);
	void handleRead();
	std::vector<Entry> getExpired(Timestamp now);
	void reset(const std::vector<Entry>& expired,Timestamp now);

	bool insert(Timer* timer);

	EventLoop* loop_;

	const int timerfd_;
	Channel timerfdChannel_;
	TimerList timers_;

	ActiveTimerSet activeTimers_;
	// [读码思考] callingExpiredTimer_ 与 cancelingTimers_ 联合起来解决什么特殊场景？若回调内部 cancel 自己（或另一个正在回调的定时器），没有这两个字段会踩什么坑？
	bool callingExpiredTimer_;
	ActiveTimerSet cancelingTimers_;
};
