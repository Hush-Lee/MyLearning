#pragma once

#define DEFAULT_MGROUP      "224.2.2.2"
#define DEFAULT_RCVPORT     "1989"
#define DEFAULT_MEDIADIR    "/var/media/"
#define DEFAULT_IF          "eth0"

enum {
	RUN_DAEMON = 1,
	RUN_FOREGROUND
};

struct server_conf_st {
	char *rcvport;
	char *mgroup;
	char *media_dir;
	char runmode;
	char *ifname;
};

extern struct server_conf_st server_conf;
