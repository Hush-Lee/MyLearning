#include "Thread.hpp"
#include "CurrentThread.hpp"
#include "Exception.hpp"
#include "Timestamp.hpp"
#include <Logging.hpp>
#include <atomic>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <exception>
#include <functional>
#include <iterator>
#include <linux/prctl.h>
#include <string>
#include <pthread.h>
#include <sched.h>
#include <sys/syscall.h>
#include <sys/prctl.h>
#include <sys/unistd.h>
#include <sys/types.h>
#include <utility>
pid_t gettid(){
	return static_cast<pid_t>(::syscall(SYS_gettid));
}
void after_fork(){
	// [读码思考] fork 后子进程只有调用线程，为何必须把 t_cachedTid 清零并重设线程名？若父进程刚缓存过 tid，子进程继续用旧值会误标哪些日志/绑定？
	CurrentThread::t_cachedTid=0;
	CurrentThread::t_threadName="main";
	CurrentThread::tid();
}
class ThreadNameInitializet{
public:
	ThreadNameInitializet(){
		CurrentThread::t_threadName="main";
		CurrentThread::tid();
		pthread_atfork(nullptr,nullptr,&after_fork );
	}
};

struct ThreadData{
	using ThreadFunc = Thread::ThreadFunc;
	ThreadFunc func_;
	std::string name_;
	pid_t* tid_;
	std::latch* latch_;
	ThreadData(ThreadFunc func,const std::string& name,pid_t* tid ,std::latch* latch):
		func_(std::move(func)),
		// [读码思考] 初始化列表写了 func_/tid_/latch_，却没有用参数 name 初始化 name_。runInThread 里设置的线程名会是什么？这个漏初始化对 prctl(PR_SET_NAME) 与日志前缀有何连锁影响？
		tid_(tid),
		latch_(latch){
		
		}
	void runInThread(){
		*tid_ = CurrentThread::tid();
		tid_=nullptr;
		latch_->count_down();	
		latch_=nullptr;
		// [读码思考] 先写 tid 再 count_down，随后才设置线程名。为何 tid 握手必须发生在用户 func_ 之前？若反过来（先跑 func_ 再同步 tid），start() 返回后读 tid() 会怎样？指针置 nullptr 是在防哪类悬空访问？
		CurrentThread::t_threadName=name_.empty()?"muduo Thread":name_.c_str();
		::prctl(PR_SET_NAME,CurrentThread::t_threadName);
		try{
			func_();
			CurrentThread::t_threadName="finished";
		}catch(const Exception&ex){
			CurrentThread::t_threadName="crashed";
       
		 fprintf(stderr, "exception caught in Thread %s\n", name_.c_str());
		 fprintf( stderr, "reason: %s\n", ex.what());
		 fprintf( stderr, "stack trace: %s\n", ex.stackTrace());
		 abort();
	       }catch (const std::exception& ex) {
		 CurrentThread::t_threadName = "crashed";
		 fprintf(stderr, "exception caught in Thread %s\n", name_.c_str());
		 fprintf( stderr, "reason: %s\n", ex.what());
		 abort();
	       }catch (...){
		 CurrentThread::t_threadName = "crashed";
		 fprintf(stderr, "unknown exception caught in Thread %s\n", name_.c_str());
		 throw; // rethrow
	       }
	}
	
};
void* startThread(void *obj){
	ThreadData* data=static_cast<ThreadData*>(obj);
	data->runInThread();
	delete data;
	return nullptr;
}


void CurrentThread::cacheTid(){
	if(t_cachedTid==0){
		t_cachedTid=gettid();
		t_tidStringLength=snprintf(t_tidString,sizeof(t_tidString),"%5d ",t_cachedTid);
	}
}

bool CurrentThread::isMainThread(){
	return tid()==::getpid();
}

void  CurrentThread::sleepUsec(int64_t usec){
	struct timespec ts={0,0};
	ts.tv_sec=static_cast<time_t>(usec/Timestamp::kMicroSecondsPerSecond);
	ts.tv_nsec=static_cast<long>(usec%Timestamp::kMicroSecondsPerSecond*1000);
	::nanosleep(&ts,nullptr);
}

std::atomic<int32_t> Thread::numCreated_;

Thread::Thread(ThreadFunc func,const std::string&n):started_(false),
	joined_(false),
	pthreadId_(0),
	tid_(0),
	func_(std::move(func)),
	name_(n),
	latch_(1){
		setDefaultName();
	}

Thread::~Thread(){
	if(started_&&!joined_){
		pthread_detach(pthreadId_);
	}
}

void Thread::setDefaultName(){
	int num = numCreated_.fetch_add(1);
	if(name_.empty()){
		char buf[32];
		snprintf(buf,sizeof(buf),"Thread%d",num);
		name_=buf;
	}
}

void Thread::start(){
	assert(!started_);
	ThreadData*data =new ThreadData(func_,name_,&tid_,&latch_);
	if(pthread_create(&pthreadId_,nullptr,&startThread,data)){
		started_=false;
		delete data;
		LOG_SYSFATAL<<"Failed in pthread_create";
	}else{
		latch_.wait();
		assert(tid_>0);
		// [读码思考] pthread_create 成功路径里没有任何 started_=true。随后 started()/~Thread() 的 detach 判断、重复 start 的 assert 各会变成什么行为？状态机应如何收敛到“已启动且 tid 就绪”？
	}
}

int Thread::join(){
	assert(started_);
	assert(!joined_);
	joined_=true;
	return pthread_join(pthreadId_,nullptr);
}

bool Thread::started()const{
	return started_;
}
