#pragma once
#include"Classes.hpp"
#include <functional>
#include <memory>
#include <vector>
class EventLoop;
class EventLoopThread;

class EventLoopThreadPool:noncopyable{
public:
	using ThreadInitCallback=std::function<void(EventLoop*)>;
	EventLoopThreadPool(EventLoop* baseLoop,const std::string & nameArg);
	~EventLoopThreadPool();
	void setThreadNum(int numThreads){
		numThreads_=numThreads;
	}
	void start(const ThreadInitCallback&cb=ThreadInitCallback());
	EventLoop* getNextLoop();
	EventLoop* getLoopForHash(size_t hashCode);

	std::vector<EventLoop*> getAllLoops();
	bool started()const{
		return started_;
	}
	const std::string&name()const{
		return name_;
	}

	

private:
	// [读码思考] baseLoop_ 是池所属主 loop（通常只跑 accept），不参与轮转；numThreads_=0 时全部连接都落它身上，对简单场景意味着什么？
	EventLoop* baseLoop_;
	std::string name_;
	// [读码思考] started_ 置位后禁止再次 start；若允许动态扩容子线程，loops_ 的并发读写要付出什么代价？
	bool started_;
	int numThreads_;
	// [读码思考] next_ 做简单取模轮转，不看各 loop 负载；连接时长差异大时，相对 least-connections / 哈希绑定会有什么问题？
	int next_;
	// [读码思考] threads_ 用 unique_ptr 管生命周期，loops_ 只存裸指针做路由表；两份容器分离而非合一，所有权图景是怎样的？
	std::vector<std::unique_ptr<EventLoopThread>>threads_;
	std::vector<EventLoop*>loops_;
};
