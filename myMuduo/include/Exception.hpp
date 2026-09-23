#pragma once 
#include <exception>
#include <string>
class Exception:public std::exception{
public:
	Exception(std::string what);
	~Exception()noexcept override = default;
	const char* what()const noexcept override{
		// [读码思考] what() 返回 message_.c_str()，依赖本对象的生命周期。若 Exception 已析构而调用方仍保存这个 const char*，会怎样？std::exception 的约定如何规避（或无法规避）这一点？
		return message_.c_str();
	}
	const char* stackTrace()const noexcept{
		return stack_.c_str();
	}
private:
	std::string message_;
	// [读码思考] 可诊断信息拆成 message_ 与 stack_ 两段，且都不做成 std::string_view/裸指针。异常对象拷贝、跨线程 rethrow 时，这种拥有型字符串相对静态字符串缓冲有何利弊？
	std::string stack_;
};
