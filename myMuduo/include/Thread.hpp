#pragma once
#include "Classes.hpp"
#include <string>

#include <atomic>
#include <cstdint>
#include <functional>
#include <pthread.h>
#include <latch>
class Thread:noncopyable{
public:
	using ThreadFunc=std::function<void()>;
	// [读码思考] 封装的是 pthread 而不是 std::thread：为了拿内核 tid、pthread_detach/atfork/prctl 这些 POSIX 能力。std::thread 还缺什么会导致本库不便？两者在线程入口异常传播上有何差别？
	explicit Thread(ThreadFunc,const std::string& name=std::string());
	~Thread();
	void start();
	int join();
	bool started()const;
	pid_t tid()const;
	const std::string& name()const{return name_;}
	static int numCreated(){return numCreated_.load();}
private:
	void setDefaultName();
	bool started_;
	bool joined_;
	pthread_t pthreadId_;
	pid_t tid_;
	ThreadFunc func_;
	std::string name_;
	// [读码思考] 成员是 std::latch（C++20），工程另有 CountDownLatch 类。start() 为何需要一次“子线程准备好”的握手？握手失败或用错原语（事件、自旋、sleep）分别会引入什么竞态/虚假开销？
	std::latch  latch_;
	static std::atomic<int32_t> numCreated_;
};
