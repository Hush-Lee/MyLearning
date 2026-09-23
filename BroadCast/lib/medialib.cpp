#include "medialib.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <glob.h>
#include <syslog.h>
#include <unistd.h>

#include "../include/proto.hpp"
#include "mytbf.hpp"
#include "server_conf.hpp"

#define PATHSIZE 1024

struct channel_context_st {
	chnid_t chnid;
	char desc[MAXDESC];
	glob_t mp3glob;
	int pos;
	int fd;
	off_t offset;
	mytbf_t *tbf;
};

static struct channel_context_st channel[MAXCHNID + 1];

static struct channel_context_st *path2entry(const char *path) {
	char pathstr[PATHSIZE];
	char *pos;
	glob_t globes;
	FILE *fp;
	struct channel_context_st *me;

	static chnid_t curr_id = MINCHNID;

	/* path 形如 /var/media/ch1, 取最后一段作为频道描述 */
	strncpy(pathstr, path, PATHSIZE - 1);
	pathstr[PATHSIZE - 1] = '\0';
	pos = strrchr(pathstr, '/');
	if (pos == nullptr) {
		/* 没有 / 说明不是合法频道目录, 忽略 */
		return nullptr;
	}
	*pos = '\0';
	pos++;

	/* 如果目录下没有 mp3, 该目录不算一个频道 */
	snprintf(pathstr, PATHSIZE, "%s/*.mp3", path);
	if (glob(pathstr, 0, nullptr, &globes) != 0) {
		return nullptr;
	}
	if (globes.gl_pathc <= 0) {
		globfree(&globes);
		return nullptr;
	}

	if (curr_id > MAXCHNID) {
		globfree(&globes);
		return nullptr;
	}
	me = &channel[curr_id];
	me->chnid = curr_id;
	curr_id++;

	strncpy(me->desc, pos, MAXDESC - 1);
	me->desc[MAXDESC - 1] = '\0';
	me->mp3glob = globes;
	me->pos = 0;
	me->offset = 0;
	me->fd = 0;
	me->tbf = mytbf_init(80, 800);
	if (me->tbf == nullptr) {
		syslog(LOG_ERR, "mytbf_init() failed.");
		globfree(&globes);
		return nullptr;
	}

	return me;
}

int mlib_getchnlist(struct mlib_listentry_st **result, int *resnum) {
	char path[PATHSIZE];
	struct mlib_listentry_st *ptr;
	struct channel_context_st *res;
	int num = 0;

	for (int i = 0; i <= MAXCHNID; ++i) {
		channel[i].chnid = 0;
		channel[i].fd = -1;
	}

	snprintf(path, PATHSIZE, "%s/*", server_conf.media_dir);

	glob_t globes;
	int err = glob(path, 0, nullptr, &globes);
	if (err != 0) {
		if (err == GLOB_NOMATCH) {
			*result = nullptr;
			*resnum = 0;
			return 0;
		}
		syslog(LOG_ERR, "glob(): failed.");
		return -1;
	}

	ptr = static_cast<struct mlib_listentry_st *>(
		malloc(sizeof(struct mlib_listentry_st) * globes.gl_pathc));
	if (ptr == nullptr) {
		syslog(LOG_ERR, "malloc() error");
		globfree(&globes);
		exit(1);
	}

	for (size_t i = 0; i < globes.gl_pathc; ++i) {
		res = path2entry(globes.gl_pathv[i]);
		if (res == nullptr) {
			continue;
		}
		ptr[num].chnid = res->chnid;
		strncpy(ptr[num].desc, res->desc, MAXDESC - 1);
		ptr[num].desc[MAXDESC - 1] = '\0';
		num++;
	}

	globfree(&globes);

	*result = ptr;
	*resnum = num;

	return 0;
}

int mlib_freechnlist(struct mlib_listentry_st *ptr) {
	if (ptr != nullptr) {
		free(ptr);
	}
	return 0;
}

ssize_t mlib_readchn(chnid_t chnid, void *buf, size_t size) {
	if (chnid < MINCHNID || chnid > MAXCHNID) {
		return -1;
	}

	struct channel_context_st *me = &channel[chnid];
	if (me->chnid != chnid) {
		return -1;
	}

	int len = read(me->fd, buf, size);
	if (len < 0) {
		return -1;
	}

	/* 当前文件读完, 切到下一个 mp3, 循环播放 */
	if (len == 0) {
		close(me->fd);
		me->pos++;
		if (static_cast<size_t>(me->pos) >= me->mp3glob.gl_pathc) {
			me->pos = 0;
		}
		me->fd = open(me->mp3glob.gl_pathv[me->pos], O_RDONLY);
		if (me->fd < 0) {
			syslog(LOG_WARNING, "open() failed.");
			return -1;
		}
		len = read(me->fd, buf, size);
	}

	return len;
}
