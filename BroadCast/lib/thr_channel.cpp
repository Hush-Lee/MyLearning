#include "thr_channel.hpp"

#include <arpa/inet.h>
#include <cstdlib>
#include <cstring>
#include <netinet/in.h>
#include <pthread.h>
#include <sys/socket.h>
#include <syslog.h>
#include <unistd.h>

#include "../include/proto.hpp"
#include "server_conf.hpp"

struct thr_channel_ent_st {
	chnid_t chnid;
	pthread_t tid;
};

static struct thr_channel_ent_st thr_channel[CHNNR];
static int tid_nextpos = 0;

static void *thr_channel_snder(void *ptr) {
	struct msg_channel_st *sbufp;
	struct mlib_listentry_st *ent = static_cast<struct mlib_listentry_st *>(ptr);
	ssize_t len;

	sbufp = static_cast<struct msg_channel_st *>(malloc(MSG_CHANNEL_MAX));
	if (sbufp == nullptr) {
		syslog(LOG_ERR, "malloc(): failed.");
		pthread_exit(nullptr);
	}
	sbufp->chnid = ent->chnid;

	int sd = socket(AF_INET, SOCK_DGRAM, 0);
	if (sd < 0) {
		syslog(LOG_ERR, "socket(): failed.");
		free(sbufp);
		pthread_exit(nullptr);
	}

	struct sockaddr_in raddr;
	raddr.sin_family = AF_INET;
	raddr.sin_port = htons(atoi(server_conf.rcvport));
	inet_pton(AF_INET, server_conf.mgroup, &raddr.sin_addr);

	while (1) {
		len = mlib_readchn(ent->chnid, sbufp->data, maxData());
		if (len < 0) {
			syslog(LOG_WARNING, "mlib_readchn() failed.");
			break;
		}
		if (len == 0) {
			sleep(1);
			continue;
		}
		if (sendto(sd, sbufp, len + sizeof(chnid_t), 0,
		           reinterpret_cast<struct sockaddr *>(&raddr),
		           sizeof(raddr)) < 0) {
			syslog(LOG_WARNING, "sendto(): failed.");
			/* 网络不可用时退避, 避免刷爆日志 */
			sleep(1);
			continue;
		}
	}

	free(sbufp);
	close(sd);
	pthread_exit(nullptr);
}

int thr_channel_create(struct mlib_listentry_st *ptr) {
	if (tid_nextpos >= CHNNR) {
		syslog(LOG_ERR, "too many channels.");
		return -1;
	}

	thr_channel[tid_nextpos].chnid = ptr->chnid;
	int err = pthread_create(&thr_channel[tid_nextpos].tid, nullptr,
	                         thr_channel_snder, ptr);
	if (err) {
		syslog(LOG_ERR, "pthread_create(): failed.");
		return -1;
	}

	tid_nextpos++;
	return 0;
}

int thr_channel_destroy(struct mlib_listentry_st *ptr) {
	for (int i = 0; i < tid_nextpos; ++i) {
		if (thr_channel[i].chnid == ptr->chnid) {
			pthread_cancel(thr_channel[i].tid);
			pthread_join(thr_channel[i].tid, nullptr);
			thr_channel[i].chnid = 0;
			return 0;
		}
	}
	return -1;
}

int thr_channel_destroyall(void) {
	for (int i = 0; i < tid_nextpos; ++i) {
		if (thr_channel[i].chnid != 0) {
			pthread_cancel(thr_channel[i].tid);
			pthread_join(thr_channel[i].tid, nullptr);
		}
	}
	tid_nextpos = 0;
	return 0;
}
