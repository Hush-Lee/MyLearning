#pragma once
#include "Classes.hpp"
#include "Thread.hpp"
#include <condition_variable>
#include <functional>
#include <mutex>
#include <string>
class EventLoop;

class EventLoopThread:noncopyable{
	public:
		using ThreadInitCallback=std::function<void(EventLoop*)>;
		EventLoopThread(const ThreadInitCallback& cb=ThreadInitCallback(),const std::string& name=std::string());
		~EventLoopThread();
		EventLoop* startLoop();
	private:
		void threadFunc();

		// [读码思考] loop_ 标注 GUARDED_BY(mutex_)，在“子线程赋值”与“主线程读取”间交接；换成原子指针能否去掉这把锁？
		EventLoop* loop_ ;//GUARDED_BY(mutex_);
		std::mutex mutex_;
		Thread thread_;
		// [读码思考] cond_ 只服务 startLoop 等 loop 就绪的一次性握手；为何不用 CountDownLatch 或 std::future？
		std::condition_variable cond_;// GUARDED_BY(mutex_);
		// [读码思考] callback_ 在子线程建完 EventLoop 后、loop() 前调用，对象却由主线程持有；这份状态跨线程可见，谁保证它不再被改？
		ThreadInitCallback callback_;
		bool exiting_;

};
