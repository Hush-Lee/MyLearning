#pragma once
#include <Classes.hpp>
#include <functional>
#include <memory>
#include <string>
class Timestamp;
class EventLoop;
class Channel:noncopyable{
public:
	using EventCallback=std::function<void()>;
	using ReadEventCallback=std::function<void(Timestamp)>;
	Channel(EventLoop*loop,int fd);
	~Channel();

	void handleEvent(Timestamp receiveTime);
	void setReadCallback(ReadEventCallback cb) { readCallback_ = std::move(cb); }
	void setWriteCallback(EventCallback cb)
	{ writeCallback_ = std::move(cb); }
	void setCloseCallback(EventCallback cb)
	{ closeCallback_ = std::move(cb); }
	void setErrorCallback(EventCallback cb)
	{ errorCallback_ = std::move(cb); }

	/// Tie this channel to the owner object managed by shared_ptr,
	/// prevent the owner object being destroyed in handleEvent.
	void tie(const std::shared_ptr<void>&);
	// [读码思考] tie_ 为什么是 weak_ptr 而不是 shared_ptr？handleEvent 里 lock() 失败意味着什么？

	int fd() const { return fd_; }
	int events() const { return events_; }
	void set_revents(int revt) { revents_ = revt; } // used by pollers
	// int revents() const { return revents_; }
	bool isNoneEvent() const { return events_ == kNoneEvent; }

	// [读码思考] enableReading 为何改完 events_ 必须立刻 update()？update/remove 又为何绕道 EventLoop 而不直接调 Poller？
	void enableReading() { events_ |= kReadEvent; update(); }
	void disableReading() { events_ &= ~kReadEvent; update(); }
	void enableWriting() { events_ |= kWriteEvent; update(); }
	void disableWriting() { events_ &= ~kWriteEvent; update(); }
	void disableAll() { events_ = kNoneEvent; update(); }
	bool isWriting() const { return events_ & kWriteEvent; }
	bool isReading() const { return events_ & kReadEvent; }

	// for Poller
	int index() { return index_; }
	void set_index(int idx) { index_ = idx; }

	// for debug
	std::string reventsToString() const;
	std::string eventsToString() const;

	void doNotLogHup() { logHup_ = false; }

	EventLoop* ownerLoop() { return loop_; }
	void remove();

private:
	static std::string eventsToString(int fd, int ev);

	void update();
	void handleEventWithGuard(Timestamp receiveTime);

	static const int kNoneEvent;
	static const int kReadEvent;
	static const int kWriteEvent;

	// [读码思考] Channel 只持裸 EventLoop* 和 fd，既不拥有 loop 也不 close(fd)；所有权落在谁手里？若析构时顺手 close(fd) 会怎样？
	EventLoop* loop_;
	const int  fd_;
	// [读码思考] 为何拆成 events_（关心）/revents_（就绪）两个字段，而不是 poll 后直接覆盖 events_？
	int        events_;
	int        revents_; // it's the received event types of epoll or poll
	// [读码思考] index_ 的 kNew/kAdded/kDeleted 三态解决了什么问题？去掉它 Poller 会怎样？
	int        index_; // used by Poller.
	bool       logHup_;

	std::weak_ptr<void> tie_;
	bool tied_;
	bool eventHandling_;
	bool addedToLoop_;
	ReadEventCallback readCallback_;
	EventCallback writeCallback_;
	EventCallback closeCallback_;
	EventCallback errorCallback_;

};
