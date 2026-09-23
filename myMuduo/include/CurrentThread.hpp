#pragma once

#include <cstdint>
#include <string>

#ifndef __builtin_expect
#define __builtin_expect(exp, c) (exp)
#endif

#ifdef _WIN32
using pid_t = int;
#endif

namespace CurrentThread{
	// [读码思考] 这里用 C++11 thread_local（源码别处又有 __thread）。两者在初始化时机、可移植性、与动态库/析构顺序配合上有何差别？缓存的 tid 若不随 fork 失效，谁来负责修正？
	extern thread_local int t_cachedTid;
	extern thread_local char t_tidString[32];
	extern thread_local int t_tidStringLength;
	extern thread_local const char* t_threadName;
	void cacheTid();
	inline int tid(){
		// [读码思考] 为什么要把 tid 缓存进 thread_local，而不是每次都 syscall(SYS_gettid)？这主要优化哪条热路径（日志？绑定 CPU？）？
		// [读码思考] __builtin_expect(t_cachedTid==0, 0) 提示“几乎从不为 0”。在现代 CPU 分支预测下，这种提示对日志库级别的热路径还有多大收益？去掉会怎样？
		if(__builtin_expect(t_cachedTid==0,0)){
			cacheTid();
		}
		return t_cachedTid;
	}
	inline const char* tidString(){
		return t_tidString;
	}
	inline int tidStringLength(){
		return t_tidStringLength;
	}
	inline const char* threadName(){
		return t_threadName;
	}

	bool isMainThread();
	void sleepUsec(int64_t usec);
	std::string stackTrace(bool demangle);
}
