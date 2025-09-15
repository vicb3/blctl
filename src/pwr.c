/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#include "err.h"
#include "ifc.h"
#include "opt.h"
#include "pwr.h"
#include "str.h"
#include "tps.h"

struct pwr pwr;

/* parse power value */
int pwr_prs(const char *str)
{
	char *e;

	if (!strcmp(str, PWR_CMD_OFF)) {	/* off */
		pwr.act = PWR_ACT_OFF;
		return 0;
	}
	if (!strcmp(str, PWR_CMD_ON)) {		/* on */
		pwr.act = PWR_ACT_ON;
		return 0;
	}
	if (!strcmp(str, PWR_CMD_TGL)) {	/* toggle */
		pwr.act = PWR_ACT_TGL;
		return 0;
	}
	/* direct setting */
	if ((*str != '-') && !str_ul(&pwr.val, str, &e) && !*e) {
		pwr.act = PWR_ACT_SET;
		return 0;
	}
	err("invalid power value: %s", str);
	return -1;
}

/* distance between two values */
#define D(x, y) ((x > y) ? x - y : y - x)

/* calculate power value */
int pwr_clc(void)
{
	switch (pwr.act) {
	case PWR_ACT_OFF:
		pwr.val = opt.pwr_off;
		break;
	case PWR_ACT_ON:
		pwr.val = opt.pwr_on;
		break;
	case PWR_ACT_TGL:
		pwr.val = (D(ifc.pwr, opt.pwr_off) < D(ifc.pwr, opt.pwr_on)) ?
			opt.pwr_on : opt.pwr_off;
		break;
	case PWR_ACT_SET:
		if (pwr.val <= PWR_VAL_MAX)
			return 0;
		err("power value too high (limit " STR(PWR_VAL_MAX) "): %lu",
			pwr.val);
		return -1;
	}
	return 0;
}
