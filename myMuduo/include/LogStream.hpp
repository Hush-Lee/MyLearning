#pragma once

#include "Classes.hpp"
#include <cstdint>
#include <cstring>
#include <string>

const int kSmallBuffer=4000;
const int kLargeBuffer=4000*1000;

template<int SIZE>
class FixedBuffer:noncopyable{
public:
	FixedBuffer():cur_(data_){
		setCookie(cookieStart);
	}
	// [读码思考] 构造/析构各挂一个空函数 cookieStart/cookieEnd，业务上毫无动作。这对“函数指针 cookie”在调试器或 ASan 类工具里可能起什么作用？指向空函数与 nullptr 有何区别？
	~FixedBuffer(){
		setCookie(cookieEnd);
	}

	void append(const char* buf,size_t len){
		// [读码思考] 条件是 avail()>len 而不是 >=：最后一个字节永远写不满，是为 \\0 预留还是 off-by-one？写不下时静默丢弃整段——日志场景里“悄悄少打”与“截断后打”哪种更危险？
		if(static_cast<size_t>(avail())>len){
			memcpy(cur_, buf, len);
			cur_+=len;
		}
	}
	const char* current(){return cur_;}
	int avail()const{return static_cast<int>(end()-cur_);}


	const char* debugString();
	const char* data()const{return data_;}
	void reset(){cur_=data_;}
	void bzero(){memZero(data_,sizeof(data_));}
	void add(size_t len){
		cur_+=len;
	}
	int length()const{return static_cast<int>(cur_-data_);}
	void setCookie(void (*cookie)()){
		cookie_=cookie;
	}
	std::string toString()const{return std::string(data_,length());}
	std::string_view toString_view()const{return std::string_view(data_,length());}
private:
	const char* end()const{return data_+sizeof(data_);}
	
	static void cookieStart();
	static void cookieEnd();

	void(*cookie_)();
	char data_[SIZE];
	char*cur_;
};





class LogStream:noncopyable{
	using self=LogStream;
public:
	// [读码思考] 为 bool/各宽度整数/浮点/字符串逐一重载 operator<<，而不是 snprintf 一把梭或单个模板。重载集合要覆盖到什么程度才够用？若用户 << 一个自定义类型而无重载，编译器会给出什么诊断？
	using Buffer=FixedBuffer<kSmallBuffer>;
	self& operator<<(bool v){
	    buffer_.append(v ? "1" : "0", 1);
	    return *this;
	  }

	  self& operator<<(short);
	  self& operator<<(unsigned short);
	  self& operator<<(int);
	  self& operator<<(unsigned int);
	  self& operator<<(long);
	  self& operator<<(unsigned long);
	  self& operator<<(long long);
	  self& operator<<(unsigned long long);

	  self& operator<<(const void*);

	  self& operator<<(float v)
	  {
	    *this << static_cast<double>(v);
	    return *this;
	  }
	  self& operator<<(double);
	  // self& operator<<(long double);

	  self& operator<<(char v)
	  {
	    buffer_.append(&v, 1);
	    return *this;
	  }

	  // self& operator<<(signed char);
	  // self& operator<<(unsigned char);

	  self& operator<<(const char* str)
	  {
	    if (str)
	    {
	      buffer_.append(str, strlen(str));
	    }
	    else
	    {
	      buffer_.append("(null)", 6);
	    }
	    return *this;
	  }

	  self& operator<<(const unsigned char* str)
	  {
	    return operator<<(reinterpret_cast<const char*>(str));
	  }

	  self& operator<<(const std::string& v)
	  {
	    buffer_.append(v.c_str(), v.size());
	    return *this;
	  }

	  self& operator<<(const std::string_view& v)
	  {
	    buffer_.append(v.data(), v.size());
	    return *this;
	  }

	  self& operator<<(const Buffer& v)
	  {
	    *this << v.toString_view();
	    return *this;
	  }

	  void append(const char* data, int len) { buffer_.append(data, len); }
	  const Buffer& buffer() const { return buffer_; }
	  void resetBuffer() { buffer_.reset(); }


private:
	void staticCheck();
	template<typename T>
	void formatInteger(T);
	Buffer buffer_;
	static const  int kMaxNumberSize{48};
};

class Fmt:noncopyable{
public:
	// [读码思考] Fmt 用 snprintf 支持“自定义格式串”，整数却走自研 itoa——为何不统一到一条格式化路径？fmt 与 T 类型不匹配时，static_assert(is_arithmetic) 能挡住多少危险？
	template<typename T>
	Fmt(const char* fmt,T val);
	const char* data()const{return buf_;}
	int length()const{return length_;}
private:
	char buf_[32];
	int length_;
};



inline LogStream& operator<<(LogStream&s,const Fmt& fmt){
	s.append(fmt.data(),fmt.length());
	return s;
}

std::string formatSI(int64_t n);
std::string formatIEC(int64_t n);
