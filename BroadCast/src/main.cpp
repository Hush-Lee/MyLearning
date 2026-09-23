#include <arpa/inet.h>
#include <cerrno>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <getopt.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syslog.h>
#include <sys/types.h>
#include <unistd.h>

#include "../include/proto.hpp"
#include "../include/site_type.hpp"
#include "medialib.hpp"
#include "server_conf.hpp"
#include "thr_channel.hpp"
#include "thr_list.hpp"

// -M	指定多播组
// -P	指定端口
// -F	前台运行
// -D	指定媒体库位置
// -I	指定网络设备
// -H	显示帮助

struct server_conf_st server_conf = {
	.rcvport = const_cast<char *>(DEFAULT_RCVPORT),
	.mgroup = const_cast<char *>(DEFAULT_MGROUP),
	.media_dir = const_cast<char *>(DEFAULT_MEDIADIR),
	.runmode = RUN_DAEMON,
	.ifname = const_cast<char *>(DEFAULT_IF),
};

static int serv_sd = -1;

static void print_help(void) {
	fprintf(stdout,
	        "-M\t指定多播组\n"
	        "-P\t指定端口\n"
	        "-F\t前台运行\n"
	        "-D\t指定媒体库位置\n"
	        "-I\t指定网络设备\n"
	        "-H\t显示帮助\n");
}

static void set_opt(int argc, char **argv) {
	while (1) {
		int c = getopt(argc, argv, "M:P:FD:I:H");
		if (c == -1) {
			break;
		}
		switch (c) {
			case 'M':
				server_conf.mgroup = optarg;
				break;
			case 'P':
				server_conf.rcvport = optarg;
				break;
			case 'F':
				server_conf.runmode = RUN_FOREGROUND;
				break;
			case 'D':
				server_conf.media_dir = optarg;
				break;
			case 'I':
				server_conf.ifname = optarg;
				break;
			case 'H':
				print_help();
				exit(0);
			default:
				exit(1);
		}
	}
}

static void daemon_exit(int s) {
	if (serv_sd >= 0) {
		close(serv_sd);
	}
	closelog();
	exit(0);
}

static int daemonize(void) {
	pid_t pid = fork();
	if (pid < 0) {
		syslog(LOG_ERR, "fork():%s", strerror(errno));
		return -1;
	}
	if (pid > 0) {
		exit(0);
	}

	int fd = open("/dev/null", O_RDWR);
	if (fd < 0) {
		syslog(LOG_WARNING, "open() %s", strerror(errno));
		return -2;
	}
	dup2(fd, 0);
	dup2(fd, 1);
	dup2(fd, 2);
	if (fd > 2) {
		close(fd);
	}

	setsid();
	chdir("/");
	umask(0);

	return 0;
}

static int socket_init(void) {
	serv_sd = socket(AF_INET, SOCK_DGRAM, 0);
	if (serv_sd < 0) {
		syslog(LOG_ERR, "socket():%s", strerror(errno));
		return -1;
	}

	struct ip_mreqn mreq;
	if (inet_pton(AF_INET, server_conf.mgroup, &mreq.imr_multiaddr) != 1) {
		syslog(LOG_ERR, "inet_pton(): invalid mgroup.");
		return -1;
	}
	inet_pton(AF_INET, "0.0.0.0", &mreq.imr_address);
	mreq.imr_ifindex = if_nametoindex(server_conf.ifname);

	/* 指定多播数据从哪张网卡发出 */
	if (setsockopt(serv_sd, IPPROTO_IP, IP_MULTICAST_IF,
	               &mreq, sizeof(mreq)) < 0) {
		syslog(LOG_ERR, "setsockopt():%s", strerror(errno));
		return -1;
	}

	/* 关闭回环, 避免本机收到自己发的多播数据 */
	unsigned char loop = 0;
	if (setsockopt(serv_sd, IPPROTO_IP, IP_MULTICAST_LOOP,
	               &loop, sizeof(loop)) < 0) {
		syslog(LOG_WARNING, "setsockopt(LOOP):%s", strerror(errno));
	}

	return 0;
}

int main(int argc, char **argv) {
	struct sigaction sa;
	sa.sa_handler = daemon_exit;
	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGINT);
	sigaddset(&sa.sa_mask, SIGQUIT);
	sigaddset(&sa.sa_mask, SIGTERM);
	sa.sa_flags = 0;

	sigaction(SIGTERM, &sa, nullptr);
	sigaction(SIGINT, &sa, nullptr);
	sigaction(SIGQUIT, &sa, nullptr);

	set_opt(argc, argv);
	openlog("netradio", LOG_PID | LOG_PERROR, LOG_DAEMON);

	if (server_conf.runmode == RUN_DAEMON) {
		if (daemonize() != 0) {
			exit(1);
		}
	} else if (server_conf.runmode == RUN_FOREGROUND) {
		/* 前台运行, 什么都不做 */
	} else {
		syslog(LOG_ERR, "EINVAL server_conf.runmode.");
		exit(1);
	}

	if (socket_init() != 0) {
		exit(1);
	}

	struct mlib_listentry_st *list;
	int list_size;
	if (mlib_getchnlist(&list, &list_size) != 0) {
		syslog(LOG_ERR, "mlib_getchnlist() failed.");
		exit(1);
	}
	if (list_size <= 0) {
		syslog(LOG_ERR, "no channel found in %s.", server_conf.media_dir);
		exit(1);
	}

	if (thr_list_create(list, list_size) != 0) {
		syslog(LOG_ERR, "thr_list_create() failed.");
		exit(1);
	}

	int i;
	for (i = 0; i < list_size; ++i) {
		if (thr_channel_create(list + i) != 0) {
			syslog(LOG_ERR, "thr_channel_create() failed.");
			exit(1);
		}
	}

	syslog(LOG_DEBUG, "%d channel threads created.", i);

	while (1) {
		pause();
	}

	closelog();
	return 0;
}
