#include "EventLoopThreadPool.hpp"
#include "Classes.hpp"
#include "EventLoopThread.hpp"
#include <EventLoop.hpp>
#include <cassert>
#include <cstddef>
#include <cstdio>
#include <memory>
#include <vector>

EventLoopThreadPool::EventLoopThreadPool(EventLoop*baseLoop,const std::string &nameArg):
	baseLoop_(baseLoop),
	name_(nameArg),
	started_(false),
	numThreads_(0),
	next_(0){

	}
EventLoopThreadPool::~EventLoopThreadPool(){}

void EventLoopThreadPool::start(const ThreadInitCallback& cb){
	assert(!started_);
	baseLoop_->assertInLoopThread();
	
	started_=true;
	for(int i=0;i<numThreads_;++i){
		char buf[name_.size()+32];
		snprintf(buf,sizeof(buf), "%s%d",name_.c_str(),i);
		// [读码思考] 每次 startLoop() 都阻塞到该线程 loop 就绪，线程是一个接一个起来的；能否并行启动？串行启动在依赖上有无好处？
		EventLoopThread *t=new EventLoopThread(cb,buf);
		threads_.push_back(std::unique_ptr<EventLoopThread>(t));
		loops_.push_back(t->startLoop());
	}
	// [读码思考] numThreads_==0 时 init 回调打在 baseLoop_ 上且 getNextLoop 永远返回它；单线程模式还有必要走“线程池”这层抽象吗？
	if(numThreads_==0&&cb){//when threadPool was set to 0,it means don't need to use multithread,all callback will be committed to main loop
		cb(baseLoop_);
	}
}


EventLoop* EventLoopThreadPool::getNextLoop(){
	baseLoop_->assertInLoopThread();
	assert(started_);
	// [读码思考] loops_ 为空时兜底返回 baseLoop_，有值时严格轮转；为何不把 baseLoop_ 也放进 loops_ 一起轮转？
	EventLoop * loop =baseLoop_;
	if(!loops_.empty()){
		loop=loops_[next_];
		++next_;
		if(implicit_cast<size_t>(next_)>=loops_.size()){
			next_=0;
		}
	}
	return loop;
}

EventLoop* EventLoopThreadPool::getLoopForHash(size_t hashCode){
	baseLoop_->assertInLoopThread();
	EventLoop* loop=baseLoop_;
	if(!loops_.empty()){
		// [读码思考] 按 hashCode 取模绑定 loop，同一哈希稳定落同一线程；相比 getNextLoop，它牺牲了什么又换来了什么？
		loop=loops_[hashCode%loops_.size()];
	}
	return loop;
}

std::vector<EventLoop*> EventLoopThreadPool::getAllLoops(){
	baseLoop_->assertInLoopThread();
	assert(started_);
	if(loops_.empty()){
		return std::vector<EventLoop*>(1,baseLoop_);
	}else{
		return loops_;
	}
}

