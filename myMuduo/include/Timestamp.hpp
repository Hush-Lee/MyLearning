#pragma once
#include <cstdint>
#include <utility>
#include <string>
#include <ctime>

class Timestamp{
public:
	// [读码思考] 构造函数为何标 explicit？若允许 int64_t 隐式转成 Timestamp，和运算符/容器混用时会出现哪些难查的错误？
	explicit Timestamp(int64_t microSecondSinceEpoch):microSecondSinceEpoch_(microSecondSinceEpoch){}
	Timestamp():microSecondSinceEpoch_(0){}
	static Timestamp now();
	// [读码思考] 用“微秒数==0”作 invalid 哨兵，而不是 optional 或单独标志。当业务上真想表达 Unix epoch（1970-01-01 00:00:00）时，这套约定会怎样失真？
	static Timestamp invalid(){return Timestamp();}
	bool valid(){return microSecondSinceEpoch_>0;}
	
	void swap(Timestamp& target){
		std::swap(this->microSecondSinceEpoch_,target.microSecondSinceEpoch_);
	}

	std::string toString()const;

	std::string toFormattedString(bool showMicroseconds=true)const;

	time_t secondsSinceEpoch(){
		return static_cast<time_t>(microSecondSinceEpoch_/kMicroSecondsPerSecond);
	}

	static Timestamp fromUnixTime(time_t t,int microseconds){
		// [读码思考] 这里是 t + microseconds，而 now() 是 sec*kMicroSecondsPerSecond + usec。两处合成规则不一致时，fromUnixTime 得到的到底是什么时刻？调用方该如何验证？
		return Timestamp(static_cast<int64_t>(t)+microseconds);
	}
	static Timestamp fromUnixTime(time_t t){
		return fromUnixTime(t,0);
	}
	static const int kMicroSecondsPerSecond=1000*1000;
	// [读码思考] 整个类只包一个 int64_t 却提供 swap/比较/多个工厂函数，是典型值语义。相比可变时刻对象，对定时器排序和跨线程传递有何好处？valid() 与 microSecondsSinceEpoch() 为何不标 const？
	int64_t microSecondsSinceEpoch(){
		return microSecondSinceEpoch_;
	}
private:
	int64_t microSecondSinceEpoch_;
};

inline bool operator <(Timestamp lhs,Timestamp rhs){
	return lhs.microSecondsSinceEpoch()<rhs.microSecondsSinceEpoch();
}

inline bool operator ==(Timestamp lhs,Timestamp rhs){
	return lhs.microSecondsSinceEpoch()==rhs.microSecondsSinceEpoch();
}

inline double timeDifference(Timestamp high,Timestamp low){
	auto delta=high.microSecondsSinceEpoch()-low.microSecondsSinceEpoch();
	return static_cast<double>(delta)/Timestamp::kMicroSecondsPerSecond;
}

inline Timestamp addTime(Timestamp t,int seconds){
	auto delta=static_cast<int64_t>(seconds)*Timestamp::kMicroSecondsPerSecond;
	return Timestamp(delta+t.microSecondsSinceEpoch());
}
