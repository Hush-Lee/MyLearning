#include "thr_list.hpp"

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

static pthread_t tid_list;
static int list_size;
static struct mlib_listentry_st *list_ent;

static void *thr_list(void *p) {
	int totalsize = 0;
	struct msg_list_st *entlistp;

	for (int i = 0; i < list_size; ++i) {
		totalsize += sizeof(struct msg_listentry_st) +
		             strlen(list_ent[i].desc) + 1;
	}

	entlistp = static_cast<struct msg_list_st *>(malloc(totalsize));
	if (entlistp == nullptr) {
		syslog(LOG_ERR, "malloc(): failed.");
		pthread_exit(nullptr);
	}

	entlistp->chnid = LISTCHNID;

	size_t offset = sizeof(chnid_t);
	for (int i = 0; i < list_size; ++i) {
		struct msg_listentry_st *entry =
			reinterpret_cast<struct msg_listentry_st *>(
				reinterpret_cast<char *>(entlistp) + offset);
		entry->chnid = list_ent[i].chnid;
		size_t desclen = strlen(list_ent[i].desc) + 1;
		memcpy(entry->desc, list_ent[i].desc, desclen);
		offset += sizeof(struct msg_listentry_st) + desclen;
	}

	int sd = socket(AF_INET, SOCK_DGRAM, 0);
	if (sd < 0) {
		syslog(LOG_ERR, "socket(): failed.");
		free(entlistp);
		pthread_exit(nullptr);
	}

	struct sockaddr_in raddr;
	raddr.sin_family = AF_INET;
	raddr.sin_port = htons(atoi(server_conf.rcvport));
	inet_pton(AF_INET, server_conf.mgroup, &raddr.sin_addr);

	while (1) {
		int len = sendto(sd, entlistp, offset, 0,
		                 reinterpret_cast<struct sockaddr *>(&raddr),
		                 sizeof(raddr));
		if (len < 0) {
			syslog(LOG_WARNING, "sendto(): failed.");
		}
		sleep(1);
	}
	free(entlistp);
	close(sd);
	pthread_exit(nullptr);
}

int thr_list_create(struct mlib_listentry_st *listp, int size) {
	list_ent = listp;
	list_size = size;

	int err = pthread_create(&tid_list, nullptr, thr_list, nullptr);
	if (err) {
		syslog(LOG_ERR, "pthread_create(): failed.");
		return -1;
	}
	return 0;
}

void thr_list_destroy(void) {
	pthread_cancel(tid_list);
	pthread_join(tid_list, nullptr);
}
