/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#ifndef _OPT_H
#define _OPT_H
#include "tps.h"

#define OPT_STR ":c:hi:M:m:O:o:p:rs:v"

typedef struct {
	char *max;
	char *min;
	char *pwr_off;
	char *pwr_on;
	char *stps;
} opts_str;

typedef struct {
	opts_str str;
	char *cfg;
	int hlp;
	char *ifc;
	ulong max;
	ulong min;
	char *pwr;
	ulong pwr_off;
	ulong pwr_on;
	int rcr;
	float stp;
	ulong stps;
	int vrb;
} opts;

extern opts opt;
int opt_get(int argc, char *argv[]);
int opt_prs(ulong drv_max);
int opt_chk(ulong drv_max);
#endif
