/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#include <math.h>

#include "brt.h"
#include "err.h"
#include "ifc.h"
#include "opt.h"
#include "str.h"

struct br br;

/* parse brightness value */
int br_prs(const char *str)
{
	char *e;

	if (!strcmp(str, BR_CMD_DEC)) {	/* step decrement */
		br.stp = 1;
		br.rel = -1;
		return 0;
	}
	if (!strcmp(str, BR_CMD_INC)) {	/* step increment */
		br.stp = 1;
		br.rel = 1;
		return 0;
	}
	if (!strcmp(str, BR_CMD_MAX)) {	/* maximal brightness */
		br.val = opt.max;
		return 0;
	}
	if (!strcmp(str, BR_CMD_MIN)) {	/* minimal brightness */
		br.val = opt.min;
		return 0;
	}

	if (*str == 's') {		/* step setting */
		br.stp = 1;
		str++;
		if ((*str != '-') && !str_ul(&br.val, str, &e) && !*e)
			return 0;
	} else if ((*str != '-') && !str_pul(&br.val, opt.min, opt.max, str))
		return 0;

	err("invalid brightness value: %s", str);
	return -1;
}

/* calculate brightness value */
int br_clc(void)
{
	if (br.stp) {		/* step mode */
		if (!opt.stps) {
			errs("steps not configured");
			return -1;
		}
		if (br.val >= opt.stps) {
			errs("step value exceeds configured steps");
			return -1;
		}
		if (br.rel) {	/* relative setting */
			/* determine current step */
			if (ifc.br < opt.min)
				ifc.stp = 0;
			else if (ifc.br > opt.max)
				ifc.stp = opt.stps - 1;
			else
				ifc.stp = roundf(
					(float)(ifc.br - opt.min) / opt.stp);
			/* calculate new step value */
			if (br.rel > 0) {	/* step up */
				if (ifc.stp >= opt.stps - 1)
					br.val = (opt.rcr) ? 0 : opt.stps - 1;
				else
					br.val = ifc.stp + 1;
			} else {		/* step down */
				if (ifc.stp == 0)
					br.val = (opt.rcr) ? opt.stps - 1 : 0;
				else
					br.val = ifc.stp - 1;
			}
		}
		br.val = lroundf((br.val * opt.stp) + opt.min);
	} else {		/* direct setting */
		if (br.val < opt.min || br.val > opt.max) {
			err("brightness value out of range (%lu-%lu): %lu",
				opt.min, opt.max, br.val);
			return -1;
		}
	}
	return 0;
}
