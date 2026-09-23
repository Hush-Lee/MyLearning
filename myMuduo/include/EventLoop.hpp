#pragma once
#include <Classes.hpp>
#include <CurrentThread.hpp>
#include <any>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <Callback.hpp>
#include <mutex>
#include <vector>
#include <pthread.h>
#include <Timestamp.hpp>
class Poller;
class Channel;
class TimerId;
class TimerQueue;
class EventLoop:noncopyable{
public:
	using Functor=std::function<void()>;
	EventLoop();
	~EventLoop();
	void loop();
	void quit();

	Timestamp pollReturnTime()const{return pollReturnTime_;};
	int64_t iteration()const{return iteration_;}
	void runInLoop(Functor cb);
	void queueInLoop(Functor cb);

	size_t queueSize()const;
	TimerId runAt(Timestamp time,TimerCallback cb);
	TimerId runAfter(double delay,TimerCallback cb);
	TimerId runEvery(double interval,TimerCallback cb);

	void cancel(TimerId timerid);
	void wakeup();
	void updateChannel(Channel* channel);
	void removeChannel(Channel*channel);
	bool hasChannel(Channel*channel);
	// [读码思考] 线程归属用构造时捕获的 threadId_ 判定，而非“当前谁占用 loop”；one loop per thread 下违规应 fail-fast 还是静默加锁？
	void assertInLoopThread(){
		if(!isInLoopThread()){
			abortNotInLoopThread();
		}
	}
	bool isInLoopThread(){return threadId_==CurrentThread::tid();}
	bool eventHandling(){return eventHandling_;}
	void setContext(const std::any&context){
		context_=context;
	}
	const std::any&getContext(){return context_;}

	std::any&getMutableContext(){
		return context_;
	}
	static EventLoop* getEventLoopOfCurrentThread();
private:

	void abortNotInLoopThread();
	void handleRead();//wake up
	void doPendingFunctors();

	void printActiveChannels()const;
	using ChannelList = std::vector<Channel*> ;
	bool looping_;

	std::atomic_bool quit_;
	bool eventHandling_;
	// [读码思考] callingPendingFunctors_ 只在 loop 线程读写，却决定 queueInLoop 是否 wakeup；它在防哪一类“丢失唤醒”？
	bool callingPendingFunctors_;
	int64_t iteration_;
	// [读码思考] threadId_ 为 const 且构造时固定，EventLoop 不能“换线程复活”；这与 EventLoopThread 在栈上创建 loop 如何呼应？
	const pid_t threadId_;
	Timestamp pollReturnTime_;
	std::unique_ptr<Poller>poller_;
	std::unique_ptr<TimerQueue>timerQueue_;

	// [读码思考] eventfd + 专有 Channel 塞进同一个 Poller；跨线程唤醒为何需要一个“假 fd”，而不用条件变量？
	int wakeupFd_;
	std::unique_ptr<Channel>wakeupChannel_;
	std::any context_;
	ChannelList activeChannel_;
	Channel * currentActivceChannel_;

	// [读码思考] pendingFunctors_ 用 mutex 保护而 activeChannel_ 不用；同属 EventLoop 状态，为何锁的边界不同？
	mutable std::mutex mutex_;
	std::vector<Functor>pendingFunctors_;// GUARDED_BY(mutex_);
};
