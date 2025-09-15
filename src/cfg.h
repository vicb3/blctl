/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#ifndef _CFG_H
#define _CFG_H

#define CFG_CF_MAX 4096

#define CFG_OPT_IFC	"iface"
#define CFG_OPT_MAX	"max"
#define CFG_OPT_MIN	"min"
#define CFG_OPT_PWR_OFF	"power-off"
#define CFG_OPT_PWR_ON	"power-on"
#define CFG_OPT_RCR	"recur"
#define CFG_OPT_STPS	"steps"

typedef struct {
	char *ifc;
	char *max;
	char *min;
	char *pwr_off;
	char *pwr_on;
	char *rcr;
	char *stps;
} cfgs;

#ifndef _CFG_C
extern cfgs cfg;
#endif
int cfg_get(const char *pn, size_t max);
void cfg_free(void);
#endif
