// 01_epoll_lt_vs_et.cpp
//
// 目的：用一个可运行的最小例子，直观理解 epoll 的两种触发模式。
//
// 编译运行：
//   g++ -std=c++20 -Wall -Wextra -g 01_epoll_lt_vs_et.cpp -o 01_epoll
//   ./01_epoll lt      # 水平触发
//   ./01_epoll et      # 边缘触发
//
// 实验方法：
//   程序会创建一个 pipe 并监听读端。启动后用另一终端一次性写入多条数据：
//     printf 'AAAA\nBBBB\nCCCC\n' > /tmp/epoll_test_fifo
//   观察两种模式打印的次数差异。
//
// 关键结论：
//   LT：只要缓冲区还有数据可读，epoll_wait 就持续返回 —— 不读干净也行。
//   ET：只有状态"变化"的那一刻通知一次 —— 必须循环读到 EAGAIN，否则数据就丢了。

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <sys/epoll.h>
#include <sys/stat.h>
#include <unistd.h>

int main(int argc, char **argv) {
	bool use_et = (argc > 1 && strcmp(argv[1], "et") == 0);
	printf("触发模式: %s\n", use_et ? "边缘触发 ET" : "水平触发 LT");

	const char *fifo = "/tmp/epoll_test_fifo";
	unlink(fifo);
	if (mkfifo(fifo, 0666) < 0) {
		perror("mkfifo");
		return 1;
	}

	// 用 O_RDWR 打开，避免阻塞在 open 上（FIFO 的经典坑）
	int rfd = open(fifo, O_RDWR | O_NONBLOCK);
	if (rfd < 0) {
		perror("open fifo");
		return 1;
	}

	// 1) 创建 epoll 实例。epoll_create1 相比 epoll_create 的好处是支持 CLOEXEC
	int epfd = epoll_create1(EPOLL_CLOEXEC);
	if (epfd < 0) {
		perror("epoll_create1");
		return 1;
	}

	// 2) 注册关心的 fd 和事件
	struct epoll_event ev{};
	ev.events = EPOLLIN;
	if (use_et) {
		ev.events |= EPOLLET;   // 关键差别就在这一个标志
	}
	ev.data.fd = rfd;
	if (epoll_ctl(epfd, EPOLL_CTL_ADD, rfd, &ev) < 0) {
		perror("epoll_ctl ADD");
		return 1;
	}

	printf("请另开终端执行: printf 'AAAA\\nBBBB\\nCCCC\\n' > %s\n\n", fifo);

	int round = 0;
	while (round < 6) {
		struct epoll_event events[8];
		// 3) 等待事件。超时设 3 秒，方便观察"什么时候不再返回"
		int n = epoll_wait(epfd, events, 8, 3000);
		if (n < 0) {
			perror("epoll_wait");
			break;
		}
		if (n == 0) {
			printf("[第 %d 轮] epoll_wait 超时，没有事件\n", ++round);
			continue;
		}

		printf("[第 %d 轮] 有 %d 个事件就绪\n", ++round, n);
		for (int i = 0; i < n; ++i) {
			if (events[i].data.fd != rfd) {
				continue;
			}
			// 4) 处理可读事件
			//    LT 模式下读一次就够（下次还会通知）；ET 模式必须循环读到 EAGAIN
			char buf[64];
			ssize_t total = 0;
			for (;;) {
				ssize_t len = read(rfd, buf, sizeof(buf) - 1);
				if (len > 0) {
					buf[len] = '\0';
					printf("    读到 %zd 字节: %s", len, buf);
					total += len;
					if (!use_et) {
						break;   // LT：演示用，读一次就退出循环
					}
				} else if (len == 0) {
					break;
				} else {
					if (errno == EAGAIN || errno == EWOULDBLOCK) {
						// 这是 ET 模式"读干净了"的正常结束标志
						printf("    读到 EAGAIN，说明数据已读干净（共 %zd 字节）\n", total);
					} else {
						perror("    read");
					}
					break;
				}
			}
		}
	}

	close(rfd);
	close(epfd);
	unlink(fifo);
	printf("\n结束。若用 ET 模式且只读了一次没读到 EAGAIN，剩余数据将永远不再通知。\n");
	return 0;
}
