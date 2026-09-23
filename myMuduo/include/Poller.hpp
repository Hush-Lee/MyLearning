#pragma once

#include "Classes.hpp"
#include <vector>
#include <map>
#include <EventLoop.hpp>
class Timestamp;
class Channel;
class Poller:noncopyable{
public:
	using ChannelList=std::vector<Channel*>;
	Poller(EventLoop*loop);
	virtual ~Poller();
	// [读码思考] poll/update/remove 抽成纯虚接口、epoll 细节放子类，带来了什么扩展性？直接写死 EPollPoller 会怎样？
	virtual Timestamp poll(int timeoutMs,ChannelList*activeChannel)=0;
	virtual void updateChannel(Channel* channel)=0;
	virtual void removeChannel(Channel* channel)=0;
	virtual bool hasChannel(Channel* channel)const;
	// [读码思考] newDefaultPoller 是静态工厂而非虚构造；为何不让 EventLoop 直接 new EPollPoller？工厂单独放 DefaultPoller.cpp 图什么？
	static Poller* newDefaultPoller(EventLoop*loop);
	// [读码思考] Poller 不存自己的线程 id，而是转发 ownerLoop_ 断言；这反映了与 EventLoop 之间怎样的线程归属约定？
	void assertInLoopThread()const{
		ownerLoop_->assertInLoopThread();
	}
	// [读码思考] channels_ 为何放 protected 给子类共用？key=fd、value=裸 Channel*，条目生命周期靠谁保证？
protected:
	using ChannelMap=std::map<int,Channel*>;
	ChannelMap channels_;
private:
	EventLoop* ownerLoop_;
};
