#include "Timestamp.hpp"
#include <bits/types/struct_timeval.h>
#include <sys/time.h>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <inttypes.h>
#include <sys/select.h>
#include <string>
static_assert(sizeof(Timestamp)==sizeof(int64_t),"Timestamp should be same size as int64_t");
// [读码思考] 为何要静态断言 Timestamp 与 int64_t 同大？这和“按值传递可进寄存器、可 trivially copy”的假设有什么关系？若以后加虚函数/时区字段，这个断言会拦住什么？

std::string Timestamp::toString()const{
	char buf[32]={0};
	auto seconds=microSecondSinceEpoch_/kMicroSecondsPerSecond;
	auto microseconds=microSecondSinceEpoch_%kMicroSecondsPerSecond;
	snprintf(buf,sizeof(buf), "%" PRId64 ".%06" PRId64,seconds,microseconds);
	return std::string(buf);
}

std::string Timestamp::toFormattedString(bool showMicroseconds)const{
	char buf[64]={0};
	auto seconds=static_cast<time_t>(microSecondSinceEpoch_/kMicroSecondsPerSecond);
	struct tm tm_time;
	gmtime_r(&seconds,&tm_time);
	if(showMicroseconds){
		// [读码思考] 这里取“微秒部分”用的是 / 还是 %？格式里 %04d 对应的变量实际是什么量纲？与 toString() 的 .%06d 相比，输出还能当微秒解析吗？
		auto microseconds=static_cast<int>(microSecondSinceEpoch_/kMicroSecondsPerSecond);
		snprintf(buf, sizeof(buf), "%4d%02d%02d %02d:%02d:%02d%04d",
				tm_time.tm_year+1900,tm_time.tm_mon+1,tm_time.tm_mday,
				tm_time.tm_hour,tm_time.tm_min,tm_time.tm_sec,microseconds);
	}else{
		snprintf(buf, sizeof(buf), "%4d%02d%02d %02d:%02d:%02d",
				tm_time.tm_year+1900,tm_time.tm_mon+1,tm_time.tm_mday,
				tm_time.tm_hour,tm_time.tm_min,tm_time.tm_sec);
	}
	return buf;

}

Timestamp Timestamp::now(){
	struct timeval tv;
	gettimeofday(&tv,nullptr);
	auto secons=tv.tv_sec;
	return Timestamp(secons*Timestamp::kMicroSecondsPerSecond+tv.tv_usec);
}
