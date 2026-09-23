#include "CountDownLatch.hpp"
#include <condition_variable>
#include <mutex>
CountDownLatch::CountDownLatch(int count):
	mutex_(),
	condition_(),
	count_(count){

}
void CountDownLatch::wait(){
	std::unique_lock<std::mutex>lk(mutex_);
	// [读码思考] condition_.wait 为何必须带 count_<=0 谓词？若只写 wait(lk) 且在 countDown 里 notify_all，虚假唤醒或错过 notify 时会发生什么？
	condition_.wait(lk,[this](){return this->count_<=0;});
}
void CountDownLatch::countDown(){
	std::lock_guard<std::mutex>lg(mutex_);
	--count_;
	if(count_==0){
		// [读码思考] 只在归零时 notify_all，中途 --count_ 不唤醒。对比计数信号量，这套“一次开门、永久放行”模型分别适合 Thread::start 握手还是限流？Thread 内部实际用的是本类还是 std::latch，为何并存？
		condition_.notify_all();
	}
}

int CountDownLatch::getCount(){
	std::lock_guard<std::mutex>lg(mutex_);
	return count_;
}
