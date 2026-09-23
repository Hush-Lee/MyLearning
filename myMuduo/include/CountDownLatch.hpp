#pragma once
#include "Classes.hpp"
#include <condition_variable>
#include <mutex>
class CountDownLatch:noncopyable{
public:
	explicit CountDownLatch(int count);
	// [读码思考] 接口刻意只有 wait/countDown/getCount，没有 reset。若允许重置计数，与 Thread::start 这类“一次性握手”并发使用时会出现哪类竞态？禁止拷贝又是防什么？
	void wait();
	void countDown();
	int getCount();
private:
	// [读码思考] mutex_ 标了 mutable，但 getCount() 并非 const 成员。若把 getCount 做成 const，mutable 是否才真正必要？条件变量挂在非 const 接口上，对“只读观测”语义有何影响？
	mutable std::mutex mutex_;
	std::condition_variable condition_ ;
	int count_ ;
};
