/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#include <math.h>
#include <stdio.h>

#include "opt.h"
#include "pwr.h"
#include "vrb.h"

void vrb(void)
{
	ulong s;

	printf(VRB_FMT, opt.ifc, ifc.br, ifc.max,
		opt.min, opt.max);
	if (opt.stps) {
		printf(VRB_FMT_STPS, opt.stps, opt.stp);
		for (s = 0; s < opt.stps; s++)
			printf(VRB_FMT_SPTV, s,
				lroundf((s * opt.stp) + opt.min));
	}
	if (pwr.act) {
		printf(VRB_FMT_PWR, ifc.pwr, opt.pwr_off, opt.pwr_on);
	}
}
