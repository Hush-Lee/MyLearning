#include "Exception.hpp"
#include "CurrentThread.hpp"
#include <string>
Exception::Exception(std::string message):
	message_(std::move(message)),
	// [读码思考] 为什么在构造异常对象时就抓栈，而不是等 stackTrace() 被调用时再抓？这里又把 demangle 关掉（false），对事后排障的可读性有何代价？
	stack_(CurrentThread::stackTrace(/*demangle*/false)){
	
}
