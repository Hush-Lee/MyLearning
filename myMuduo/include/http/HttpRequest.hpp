#pragma once

#include <Timestamp.hpp>
#include <Classes.hpp>
#include <cassert>
#include <map>
#include <string>

class HttpRequest{
public:
	enum Method{
		KInvalid,
		kGet,
		kPost,
		kHead,
		kPut,
		kDelete
	};
	enum Version{
		kUnknown,
		kHttp10,
		kHttp11
	};
	HttpRequest():method_(KInvalid),version_(kUnknown){}
	void setVersion(Version v){
		version_=v;
	}
	Version getVersion()const{
		return version_;
	}
	bool setMethod(const char* start,const char* end){
		assert(method_==KInvalid);
		std::string m(start,end);
		if(m == "GET"){
			method_=kGet;
		}else if(m == "POST"){
			method_=kPost;
		}else 
	}

private:
	Method method_;
	Version version_;
	std::string path_;
	std::string query_;
	Timestamp revceiveTime_;
	std::map<std::string,std::string> headers_;
};
