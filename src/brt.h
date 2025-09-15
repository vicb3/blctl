/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#ifndef _BRT_H
#define _BRT_H
#include "tps.h"

#define BR_CMD_DEC "dec"
#define BR_CMD_INC "inc"
#define BR_CMD_MAX "max"
#define BR_CMD_MIN "min"

struct br {
	int stp;	/* step mode */
	int rel;	/* relative change */
	int rcr;	/* recurring mode */
	ulong val;	/* value to set */
};

extern struct br br;

int br_prs(const char *str);
int br_clc(void);
#endif
