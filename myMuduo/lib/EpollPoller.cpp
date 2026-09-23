#include "EPollPoller.hpp"
#include "Classes.hpp"
#include "Poller.hpp"
#include "Logging.hpp"
#include "Timestamp.hpp"
#include "Channel.hpp"
#include <cassert>
#include <cerrno>
#include <cstddef>
#include <poll.h>
#include <random>
#include <sys/epoll.h>
#include <sys/poll.h>
#include <unistd.h>

static_assert(EPOLLIN == POLLIN, "epoll use same flag value as poll");
static_assert(EPOLLPRI == POLLPRI, "epoll use same flag value as poll");
static_assert(EPOLLOUT == POLLOUT, "epoll use same flag value as poll");
static_assert(EPOLLRDHUP == POLLRDHUP, "epoll use same flag value as poll");
static_assert(EPOLLERR == POLLERR, "epoll use same flag value as poll");
static_assert(EPOLLHUP == POLLHUP, "epoll use same flag value as poll");


// [读码思考] kNew/kAdded/kDeleted 三态分别对应与内核 epoll 红黑树的什么关系？kDeleted 为何不等于“彻底移除”？
namespace {
const int kNew=-1;
const int kAdded=1;
const int kDeleted=2;
}
//类似static变量,编译器自动添加using语句

EPollPoller::EPollPoller(EventLoop*loop):
	Poller(loop),
	epollfd_(::epoll_create(EPOLL_CLOEXEC)),
	events_(kInitEventListSize){
	
		if(epollfd_<0){
			LOG_SYSFATAL<<"EPollPoller::EPollPoller";
		}

}

EPollPoller::~EPollPoller(){
	::close(epollfd_);
}


Timestamp EPollPoller::poll(int timeoutMs,ChannelList*activeChannels){
	LOG_TRACE<<"fd total count "<<channels_.size();
	int numEvents =::epoll_wait(epollfd_, &*events_.begin(),static_cast<int>(events_.size()),timeoutMs);
	int savedErrno=errno;
	Timestamp now(Timestamp::now());
	if(numEvents>0){
		LOG_TRACE<<numEvents<<" events happened";
		fillActiveChannels(numEvents, activeChannels);
		// [读码思考] 只在“返回数 == 缓冲容量”时倍增，漏掉了什么情况？会不会一直扩容停不下来？
		if(implicit_cast<size_t>(numEvents)==events_.size()){
			events_.resize(events_.size()*2);
		}
	}else if(numEvents==0){
		LOG_TRACE<<"nothing happend";
	}else{
		if(errno!=EINTR){
			errno=savedErrno;
			LOG_SYSERR<<"EPollPoller::poll()";
		}
	}
	return now;

}

void EPollPoller::fillActiveChannels(int numEvents,ChannelList*activeChannels)const{
	assert(implicit_cast<size_t>(numEvents)<=events_.size());
	for(int i=0;i<numEvents;++i){
		// [读码思考] 事件里带的是 Channel* 而不是 fd；data.ptr 相比 data.fd 有何好处？又对 Channel 生命周期提出什么要求？
		Channel* channel =static_cast<Channel*>(events_[i].data.ptr);
#ifndef NODEBUG
		int fd=channel->fd();
		ChannelMap::const_iterator it=channels_.find(fd);
		assert(it!=channels_.end());
		assert(it->second==channel);
#endif
		channel->set_revents(events_[i].events);
		activeChannels->push_back(channel);

	}
	
}

void EPollPoller::updateChannel(Channel*channel){
	Poller::assertInLoopThread();
	const int index=channel->index();
	LOG_TRACE<<"fd= "<<channel->fd()<<" events = "<<channel->events()<<" index "<<index;
	// [读码思考] kNew 与 kDeleted 都走 EPOLL_CTL_ADD，差别只在是否已在 channels_；为何不合并成一种状态？
	if(index==kNew||index==kDeleted){
		int fd=channel->fd();
		if(index==kNew){
			assert(channels_.find(fd)==channels_.end());
			channels_[fd]=channel;
		}else{
			assert(channels_.find(fd)!=channels_.end());
			assert(channels_[fd]==channel);
		}
		channel->set_index(kAdded);
		update(EPOLL_CTL_ADD, channel);
	}else{
		int fd=channel->fd();
		(void)fd;
		assert(channels_.find(fd)!=channels_.end());
		assert(channels_[fd]==channel);
		assert(index==kAdded);
		// [读码思考] 已在内核中的 Channel 关心事件清零时，为何立刻 EPOLL_CTL_DEL 而不是 MOD 成 0？标成 kDeleted 而非 kNew 保留了什么信息？
		if(channel->isNoneEvent()){
			update(EPOLL_CTL_DEL,channel);
			channel->set_index(kDeleted);
		}else{
			update(EPOLL_CTL_MOD,channel);
		}
	}
}

void EPollPoller::removeChannel(Channel* channel){
	Poller::assertInLoopThread();
	int fd=channel->fd();
	LOG_TRACE<<"fd= "<<fd;
	assert(channels_.find(fd)!=channels_.end());
	assert(channels_[fd]==channel);
	assert(channel->isNoneEvent());
	int index=channel->index();
	assert(index==kAdded||index==kDeleted);
	size_t n=channels_.erase(fd);
	(void)n;
	assert(n==1);
	// [读码思考] remove 时仅 kAdded 才真正 EPOLL_CTL_DEL，kDeleted 直接改回 kNew；这避免了什么重复系统调用或错误？
	if(index==kAdded){
		update(EPOLL_CTL_DEL,channel);
	}
	channel->set_index(kNew);
}


void EPollPoller::update(int operation,Channel* channel){
	struct epoll_event event;
	memZero(&event, sizeof(event));
	event.events=channel->events();
	event.data.ptr=channel;
	int fd=channel->fd();
	LOG_TRACE<<"epoll_ctl op"<<operationToString(operation)<<" fd "<<fd<<" event = {"<<channel->eventsToString()<<"} ";
	if(::epoll_ctl(epollfd_, operation, fd,&event)<0){
		// [读码思考] 为何 DEL 失败只记 SYSERR 不 abort，而 ADD/MOD 失败要 LOG_SYSFATAL？DEL 失败在什么竞态下“可接受”？
		if(operation==EPOLL_CTL_DEL){
			LOG_SYSERR<<"epoll_ctl  op="<<operationToString(operation)<<" fd = "<<fd;
		}else{
			LOG_SYSFATAL<<"epoll_ctl  op="<<operationToString(operation)<<" fd = "<<fd;
		}
	}
}

const char* EPollPoller::operationToString(int op){
	switch (op) {
		case EPOLL_CTL_ADD:
			return "ADD";
		case EPOLL_CTL_DEL:
			return "DEL";
		case EPOLL_CTL_MOD:
			return "MOD";
		default:
			assert(false&&"ERROR op");
			return "Unknown operation";
	}
}
