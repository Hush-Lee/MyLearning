#include "Poller.hpp"
#include "Channel.hpp"
#include "EventLoop.hpp"
// [读码思考] 构造只保存 ownerLoop_ 裸指针、channels_ 留空；为何不在基类统一初始化注册表？
Poller::Poller(EventLoop* loop):ownerLoop_(loop){

}

// [读码思考] 析构声明为 virtual 且 =default；若漏掉 virtual，通过 Poller* 删除 EPollPoller 会发生什么？
Poller::~Poller()=default;
// [读码思考] 查到 fd 后为何还要比较指针相等？只判断 it!=end() 会在什么情况下误判？
bool Poller::hasChannel(Channel*channel)const{
	assertInLoopThread();
	ChannelMap::const_iterator it=channels_.find(channel->fd());
	return it!=channels_.end()&&it->second == channel;
}
