/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#ifndef _PWR_H
#define _PWR_H

#define PWR_ACT_NONE	0
#define PWR_ACT_SET	1
#define PWR_ACT_ON	2
#define PWR_ACT_OFF	3
#define PWR_ACT_TGL	4

#define PWR_CMD_ON	"on"
#define PWR_CMD_OFF	"off"
#define PWR_CMD_TGL	"toggle"

#define PWR_VAL_MAX	4

struct pwr {
	uint act;	/* one of PWR_ACT_* */
	ulong val;	/* value to set */
};

extern struct pwr pwr;

int pwr_prs(const char *str);
int pwr_clc(void);
#endif
