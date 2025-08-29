#include <Poller.hpp>
#include <EPollPoller.hpp>

#include <cstdlib>
#include <stdlib.h>
Poller* Poller::newDefaultPoller(EventLoop* loop){
	return new EPollPoller(loop);
}
