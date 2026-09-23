#pragma once
#include <cstring>

inline void memZero(void * p,size_t n){
	memset(p, 0, n);
}

template <typename To,typename From>
inline To implicit_cast(From const &f){
	// [读码思考] implicit_cast 与 static_cast、dynamic_cast 的适用边界分别是什么？为什么这里要包一层模板函数“转一下”，而不是在调用点直接 static_cast？
	return f;
}

class noncopyable{
protected:
	noncopyable()=default;
	// [读码思考] 析构函数为何是 protected 而不是 public？若允许通过 noncopyable* 析构派生对象，会发生什么？这和“禁止拷贝”的目标是同一件事吗？
	~noncopyable()=default;
public:
	noncopyable(const noncopyable&)=delete;
	void  operator=(const noncopyable&)=delete;
	noncopyable(noncopyable &)=delete;
};
