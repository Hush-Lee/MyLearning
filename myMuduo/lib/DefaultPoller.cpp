// [读码思考] 工厂实现单独拆一个 .cpp、只依赖 EPollPoller 头文件；若把 newDefaultPoller 写进 Poller.cpp 会引入怎样的依赖问题？
#include <Poller.hpp>
#include <EPollPoller.hpp>

#include <cstdlib>
#include <stdlib.h>
// [读码思考] 原版 muduo 会按 MUDUO_USE_POLL 环境变量在 poll/epoll 间切换；这里写死 EPollPoller，若要加第二种后端还缺哪一步？
// [读码思考] 返回裸指针而非 unique_ptr，所有权交给 EventLoop::poller_；这种“调用方接管”契约靠什么保证不泄漏？
Poller* Poller::newDefaultPoller(EventLoop* loop){
	return new EPollPoller(loop);
}
