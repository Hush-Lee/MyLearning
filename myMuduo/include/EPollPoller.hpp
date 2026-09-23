#pragma once
#include <Poller.hpp>
#include <vector>

struct epoll_event;
class EPollPoller:public Poller{
public:
	EPollPoller(EventLoop* loop);
	~EPollPoller()override;
	Timestamp poll(int timeoutMs,ChannelList*activeChannels)override;
	void updateChannel(Channel* channel)override;
	void removeChannel(Channel* channel)override;
private:
	// [读码思考] 事件数组初值 16 且只增不减；为何用倍增扩容而不是固定大小或每次按需分配？
	static const int kInitEventListSize=16;
	static const char* operationToString(int op);
	void fillActiveChannels(int numEvents,ChannelList*activeChannels)const;
	// [读码思考] update(operation, channel) 收拢三种 EPOLL_CTL_*，调用方自行保证与 index_ 三态一致；这种契约式设计换成运行时检查会多什么开销？
	void update(int operation,Channel*channel);
	// [读码思考] events_ 是 epoll_wait 的输出缓冲，为何复用同一 vector 而非每次局部分配？对缓存与扩容策略有何影响？
	using EventList = std::vector<struct epoll_event>;
	int epollfd_;
	EventList events_;
};
