#include "EventLoopThread.hpp"
#include <EventLoop.hpp>
#include <cassert>
#include <condition_variable>
#include <functional>
#include <mutex>

EventLoopThread::EventLoopThread(const ThreadInitCallback& cb,const std::string& name)
	:loop_(nullptr),
	exiting_(false),
	thread_(std::bind(&EventLoopThread::threadFunc,this),name),
	mutex_(),
	cond_(),
	callback_(cb){
	}

EventLoopThread::~EventLoopThread(){
	exiting_=true;
	if(loop_!=nullptr){
		loop_->quit();
		thread_.join();
	}
}
EventLoop* EventLoopThread::startLoop(){
	assert(!thread_.started());
	thread_.start();
	// [读码思考] 主线程 wait 直到 loop_ 非空；若去掉这次等待，直接返回 threadFunc 里栈上对象的地址，会踩到什么竞态？
	EventLoop*loop=nullptr;
	std::unique_lock<std::mutex>ul(mutex_);
	cond_.wait(ul,[this](){return this->loop_!=nullptr;});
	loop=loop_;
	return loop;
}


// [读码思考] EventLoop 建在子线程栈上、地址却交给外部长期使用；loop 结束后栈帧销毁，谁保证使用者已放手？~EventLoopThread 的 join 在防什么？
void EventLoopThread::threadFunc(){
	EventLoop loop;
	if(callback_){
		callback_(&loop);
	}
	// [读码思考] 先赋值 loop_ 再 notify_all，且二者都在锁内；notify 放锁内/锁外各有何利弊？这里选锁内是为了什么？
	{
		std::lock_guard<std::mutex>lg(mutex_);
		loop_=&loop;
		cond_.notify_all();
	}
	loop.loop();
	// [读码思考] loop() 返回后立刻把 loop_ 置空；若外部还握着先前返回的 EventLoop* 并调 runInLoop，会发生什么？
	std::lock_guard<std::mutex>lg(mutex_);
	loop_=nullptr;
}
