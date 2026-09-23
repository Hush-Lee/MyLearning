// 02_eventfd_wakeup.cpp
//
// 目的：理解 muduo 的 queueInLoop + eventfd 唤醒机制。
//
// 这是 muduo 最精妙的设计之一，也是"为什么不能只用 condition_variable"的答案。
//
// 问题场景：
//   IO 线程阻塞在 epoll_wait() 上等网络事件。这时另一个线程想让它去做点事
//   （比如：主线程 accept 了新连接，要把连接分给这个 IO 线程处理）。
//   怎么叫醒一个阻塞在 epoll_wait 里的线程？
//
//   × 用 condition_variable —— 不行。cv 和 epoll_wait 是两个独立的等待点，
//     唤醒 cv 不会让 epoll_wait 返回。
//   √ 用 eventfd —— 把 eventfd 也注册进 epoll。想唤醒时往 eventfd 写 8 字节，
//     它立刻变成"可读"，epoll_wait 自然返回，IO 线程就知道"有任务来了"。
//
// 编译运行：
//   g++ -std=c++20 -Wall -Wextra -g 02_eventfd_wakeup.cpp -o 02_eventfd -pthread
//   ./02_eventfd

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <atomic>
#include <chrono>
#include <functional>
#include <mutex>
#include <string>
#include <sys/epoll.h>
#include <sys/eventfd.h>
#include <thread>
#include <unistd.h>
#include <vector>

// 这是一个极简版的 EventLoop，只保留了 muduo 里最关键的两个机制：
//   1. epoll 等待 IO 事件
//   2. eventfd + 任务队列 实现跨线程投递
class MiniEventLoop {
public:
	MiniEventLoop() {
		epfd_ = epoll_create1(EPOLL_CLOEXEC);

		// 关键一步：创建一个 eventfd，并把它注册进 epoll
		// EFD_NONBLOCK 避免唤醒后读阻塞；EFD_CLOEXEC 避免 fd 泄漏给子进程
		wakeup_fd_ = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);

		struct epoll_event ev{};
		ev.events = EPOLLIN;
		ev.data.fd = wakeup_fd_;
		epoll_ctl(epfd_, EPOLL_CTL_ADD, wakeup_fd_, &ev);
	}

	~MiniEventLoop() {
		close(wakeup_fd_);
		close(epfd_);
	}

	void run() {
		thread_id_ = std::this_thread::get_id();
		running_ = true;
		printf("[IO线程 %s] 进入事件循环\n", tid_str().c_str());

		while (running_) {
			struct epoll_event events[8];
			int n = epoll_wait(epfd_, events, 8, 2000);
			if (n < 0) {
				if (errno == EINTR) {
					continue;
				}
				perror("epoll_wait");
				break;
			}

			for (int i = 0; i < n; ++i) {
				if (events[i].data.fd == wakeup_fd_) {
					handle_wakeup();
				}
			}

			do_pending_tasks();
		}
		printf("[IO线程 %s] 退出事件循环\n", tid_str().c_str());
	}

	// 模仿 muduo 的 runInLoop
	void run_in_loop(std::function<void()> cb) {
		if (std::this_thread::get_id() == thread_id_) {
			cb();              // 同线程：直接执行，无需加锁
		} else {
			queue_in_loop(std::move(cb));   // 跨线程：投递 + 唤醒
		}
	}

	void stop() { running_ = false; }

private:
	// 模仿 muduo 的 queueInLoop
	void queue_in_loop(std::function<void()> cb) {
		{
			std::lock_guard<std::mutex> lock(mutex_);
			pending_.push_back(std::move(cb));
		}
		wakeup();   // 投递完必须唤醒，否则 IO 线程还阻塞着
	}

	// 写 8 字节的 1，让 eventfd 变为可读
	void wakeup() {
		uint64_t one = 1;
		ssize_t n = write(wakeup_fd_, &one, sizeof(one));
		if (n != sizeof(one)) {
			perror("write eventfd");
		}
	}

	// eventfd 的读规则：必须读满 8 字节，读走之后计数器清零
	void handle_wakeup() {
		uint64_t val = 0;
		ssize_t n = read(wakeup_fd_, &val, sizeof(val));
		if (n != sizeof(val)) {
			if (errno != EAGAIN) {
				perror("read eventfd");
			}
			return;
		}
		printf("[IO线程 %s] 被唤醒（eventfd 计数=%llu）\n",
		       tid_str().c_str(), static_cast<unsigned long long>(val));
	}

	// 模仿 muduo 的 doPendingFunctors
	void do_pending_tasks() {
		std::vector<std::function<void()>> tasks;
		{
			// muduo 的技巧：用 swap 把整个队列换出来，而不是在锁内逐个执行。
			// 这样临界区极小，且避免"任务里再调 queue_in_loop 导致死锁"。
			std::lock_guard<std::mutex> lock(mutex_);
			tasks.swap(pending_);
		}
		for (auto &task : tasks) {
			task();
		}
	}

	std::string tid_str() {
		return std::to_string(
			std::hash<std::thread::id>{}(thread_id_) % 10000);
	}

	int epfd_{-1};
	int wakeup_fd_{-1};
	std::atomic<bool> running_{false};
	std::thread::id thread_id_;
	std::mutex mutex_;
	std::vector<std::function<void()>> pending_;
};

int main() {
	printf("=== eventfd 跨线程唤醒演示 ===\n\n");
	printf("场景：IO 线程阻塞在 epoll_wait 上，主线程要给它派发任务\n\n");

	MiniEventLoop loop;
	std::jthread io_thread([&loop] { loop.run(); });

	// 让 IO 线程先进入 epoll_wait 阻塞状态
	std::this_thread::sleep_for(std::chrono::milliseconds(300));

	for (int i = 1; i <= 3; ++i) {
		printf("[主线程]      派发第 %d 个任务\n", i);
		// 注意：这个 lambda 会在 IO 线程里执行
		loop.run_in_loop([i] {
			printf("[IO线程]      执行第 %d 个任务（在线程内执行，无需加锁）\n", i);
		});
		std::this_thread::sleep_for(std::chrono::milliseconds(500));
	}

	std::this_thread::sleep_for(std::chrono::milliseconds(500));
	printf("\n[主线程]      通知退出\n");
	loop.stop();
	io_thread.request_stop();
	std::this_thread::sleep_for(std::chrono::milliseconds(2500));

	printf("\n结论：\n");
	printf("  eventfd 是唤醒阻塞在 epoll_wait 的线程的唯一可靠手段。\n");
	printf("  condition_variable 做不到这一点 —— 它和 epoll_wait 是两套等待机制。\n");
	printf("  这正是 muduo 用 eventfd 而不是 cv 的原因。\n");
	return 0;
}
