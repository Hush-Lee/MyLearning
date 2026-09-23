#include "TimerQueue.hpp"
#include "Callback.hpp"
#include "Classes.hpp"
#include "Logging.hpp"
#include "TimerId.hpp"
#include "Timer.hpp"
#include "Timestamp.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <functional>
#include <iterator>
#include <sys/time.h>
#include <sys/timerfd.h>
#include <unistd.h>
#include <utility>
#include <vector>
// [读码思考] 为什么用 timerfd 把「最早到期时间」注册进 epoll，而不是像 EventLoop::wakeup 那样用 eventfd 纯做通知？两者在定时器场景下的职责有何本质差别？
int creatTiemrFd(){
	int timerfd=::timerfd_create(CLOCK_MONOTONIC,TFD_NONBLOCK|TFD_CLOEXEC);
	if(timerfd<0){
		LOG_SYSFATAL<<"Failed in timerfd_create";
	}
	return timerfd;
}

struct timespec howMuchTimeFromNow(Timestamp when){
	int64_t microseconds=when.microSecondsSinceEpoch()-Timestamp::now().microSecondsSinceEpoch();
	if(microseconds<100){
		microseconds=100;
	}
	struct timespec ts;
	ts.tv_sec=static_cast<time_t>(microseconds/Timestamp::kMicroSecondsPerSecond);
	ts.tv_nsec=static_cast<long>((microseconds%Timestamp::kMicroSecondsPerSecond)*1000);
	return ts;
}

void readTimerfd(int timerfd,Timestamp now){
	uint64_t howmany;
	ssize_t n=::read(timerfd,&howmany,sizeof(howmany));
	LOG_TRACE<<"TimerQueue::handleRead()"<<howmany<<" at "<<now.toString();
	if(n!=sizeof(howmany)){
		LOG_ERROR<<"TimerQueue::handleRead() reads"<<n<<" bytes instead of 8";
	}
}

void resetTimerfd(int timerfd,Timestamp expired){
	struct itimerspec newValue;
	struct itimerspec oldValue;
	memZero(&newValue,sizeof(newValue));
	memZero(&oldValue,sizeof(oldValue));
	newValue.it_value=howMuchTimeFromNow(expired);
	int ret=::timerfd_settime(timerfd, 0,&newValue,&oldValue);
	if(ret){
		LOG_SYSERR<<"timerfd_settime";
	}
}



TimerQueue::TimerQueue(EventLoop* loop):loop_(loop),
	timerfd_(creatTiemrFd()),
	timerfdChannel_(loop,timerfd_),
	timers_(),
	callingExpiredTimer_(false){
		timerfdChannel_.setReadCallback(std::bind(&TimerQueue::handleRead,this));
		timerfdChannel_.enableReading();
	}
TimerQueue::~TimerQueue(){
	timerfdChannel_.disableAll();
	timerfdChannel_.remove();
	::close(timerfd_);
	for(const Entry& timer:timers_){
		delete timer.second;
	}
}


// [读码思考] addTimer 为何先 new Timer 再 runInLoop 插入，而不是整个流程都丢进 loop？跨线程调用时，TimerId 里的裸指针在插入完成前是否已经暴露给调用方？
TimerId TimerQueue::addTimer(TimerCallback cb,Timestamp when,double interval){
	Timer* timer=new Timer(std::move(cb),when,interval);
	loop_->runInLoop(std::bind(&TimerQueue::addTimerInLoop,this,timer));
	return TimerId(timer,timer->sequence());
}

void TimerQueue::cancel(TimerId timerid){
	loop_->runInLoop(std::bind(&TimerQueue::cancelInLoop,this,timerid));
}

void TimerQueue::addTimerInLoop(Timer* timer){
	loop_->assertInLoopThread();
	bool earliestChanged = insert(timer);
	if(earliestChanged){
		resetTimerfd(timerfd_, timer->expiration());
	}
}

void TimerQueue::cancelInLoop(TimerId timerid){
	loop_->assertInLoopThread();
	assert(timers_.size() == activeTimers_.size());
	ActiveTimer timer(timerid.timer_,timerid.sequence_);
	auto it=activeTimers_.find(timer);
	if(it!=activeTimers_.end()){
		size_t n=timers_.erase(Entry(it->first->expiration(),it->first));
		assert(n==1);
		(void)n;
		delete it->first;
		activeTimers_.erase(it);
	}else if(callingExpiredTimer_){
		// [读码思考] 为何找不到 activeTimers_ 且正在回调时，要把 cancel 记入 cancelingTimers_ 而不是直接忽略？这是在处理「回调里 cancel 自己/邻居」的哪种竞态？
		cancelingTimers_.insert(timer);
	}
	assert(timers_.size()==activeTimers_.size());
}

void TimerQueue::handleRead(){
	loop_->assertInLoopThread();
	Timestamp now(Timestamp::now());
	readTimerfd(timerfd_,now);
	std::vector<Entry> expired=getExpired(now);
	// [读码思考] handleRead 为何先 getExpired 批量取出再统一 run，而不是边遍历边处理？若回调里又 addTimer/cancel 了别的定时器，这个两阶段结构如何隔离干扰？
	callingExpiredTimer_=true;
	cancelingTimers_.clear();
	for(const auto & it :  expired){
		it.second->run();
	}
	callingExpiredTimer_=false;
	reset(expired,now);
}


std::vector<TimerQueue::Entry> TimerQueue::getExpired(Timestamp now){
	assert(timers_.size()==activeTimers_.size());
	std::vector<Entry> expired;
	// [读码思考] 用 lower_bound(哨兵) 切出所有已到期项：哨兵为何取 (now, UINTPTR_MAX)？若同刻有多个相同 expiration 的 Timer，这个比较规则如何保证它们全部被划入 expired？
	Entry sentry(now,reinterpret_cast<Timer*>(UINTPTR_MAX));
	auto end = timers_.lower_bound(sentry);
	assert(end==timers_.end()||now<end->first);
	std::copy(timers_.begin(),end,std::back_inserter(expired));
	timers_.erase(timers_.begin(),end);
	for(const auto &it :expired){
		ActiveTimer timer(it.second,it.second->sequence());
		size_t n=activeTimers_.erase(timer);
		assert(n==1);
		(void)n;
	}
	assert(timers_.size()==activeTimers_.size());
	return expired;
}

void TimerQueue::reset(const std::vector<TimerQueue::Entry>&expired,Timestamp now){
	Timestamp nextExpire;
	for(const auto & it: expired){
		ActiveTimer timer(it.second,it.second->sequence());
		// [读码思考] reset 对 repeat 定时器 restart 后重新 insert，对一次性或已在 cancelingTimers_ 里的则 delete——为何不把 restart 逻辑放在 handleRead 的 run() 之后单独做？统一收在 reset 有什么好处？
		if(it.second->repeat()&&cancelingTimers_.find(timer)==cancelingTimers_.end()){
			it.second->restart(now);
			insert(it.second);
		}else{
			delete it.second;
		}
		
	}
	if(!timers_.empty()){
		nextExpire = timers_.begin()->second->expiration();
	}

	if(nextExpire.valid()){
		resetTimerfd(timerfd_,nextExpire);
	}
}


bool TimerQueue::insert(Timer* timer){
	loop_->assertInLoopThread();
	assert(timers_.size()==activeTimers_.size());
	bool earliestChanged=false;
	auto it=timers_.begin();
	Timestamp when=timer->expiration();
	// [读码思考] insert 返回 earliestChanged 的意义是什么？只有新定时器比「当前队首」更早时才 resetTimerfd，若每次都重设 timerfd 会浪费什么？
	if(it==timers_.end()||when<it->first){
		earliestChanged=true;
	}
	{
		std::pair<TimerList::iterator,bool >result=timers_.insert(Entry(when,timer));
		assert(result.second);
		(void)result;
	}
	{
		std::pair<ActiveTimerSet::iterator, bool>result=activeTimers_.insert(ActiveTimer(timer,timer->sequence()));
		assert(result.second);
		(void)result;
	}
	assert(timers_.size()==activeTimers_.size());
	return earliestChanged;
}




