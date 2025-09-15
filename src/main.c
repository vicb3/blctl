/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>

#include "brt.h"
#include "cfg.h"
#include "err.h"
#include "hlp.h"
#include "ifc.h"
#include "opt.h"
#include "pwr.h"
#include "str.h"
#include "vrb.h"

int main(int argc, char *argv[])
{
	int r = EXIT_FAILURE;

	/* parse options */
	if (opt_get(argc, argv))
		return EXIT_FAILURE;
	if (opt.hlp) {		/* show help */
		puts(HLP_STR);
		return EXIT_SUCCESS;
	}
	/* load config file */
	if (opt.cfg && cfg_get(opt.cfg, CFG_CF_MAX))
		goto done;
	/* select interface */
	if (!opt.ifc && cfg.ifc)
		opt.ifc = cfg.ifc;
	if (!opt.ifc && !(opt.ifc = ifc_fnd()))
		goto done;
	/* use config values for unset options */
	if (!opt.str.max && cfg.max)
		opt.str.max = cfg.max;
	if (!opt.str.min && cfg.min)
		opt.str.min = cfg.min;
	if (!opt.str.pwr_off && cfg.pwr_off)
		opt.str.pwr_off = cfg.pwr_off;
	if (!opt.str.pwr_on && cfg.pwr_on)
		opt.str.pwr_on = cfg.pwr_on;
	if (!opt.rcr && cfg.rcr && ((opt.rcr = str_b(cfg.rcr)) < 0)) {
		err("invalid " CFG_OPT_RCR " value %s in %s", cfg.rcr, opt.cfg);
		goto done;
	}
	if (!opt.str.stps && cfg.stps)
		opt.str.stps = cfg.stps;

	/* get current values from driver */
	if (ifc_get(opt.ifc, IFC_FN_BR, &ifc.br) ||
	    ifc_get(opt.ifc, IFC_FN_BR_MAX, &ifc.max))
		goto done;
	
	/* parse & check option values */
	if (opt_prs(ifc.max) || opt_chk(ifc.max))
		goto done;

	/* parse & calculate new power value */
	if (opt.pwr) {
		if (ifc_get(opt.ifc, IFC_FN_PWR, &ifc.pwr))
			goto done;
		if (pwr_prs(opt.pwr) || pwr_clc())
			goto done;
	}

	/* calculate step size */
	if (opt.stps)
		opt.stp = (float)(opt.max - opt.min) / (opt.stps - 1);

	if (opt.vrb)		/* show verbose info */
		vrb();

	if (pwr.act) {		/* set new power value */
		if (opt.vrb)
			printf(VRB_FMT_NEW_PWR, pwr.val);
		if (ifc_set(opt.ifc, IFC_FN_PWR, pwr.val))
			goto done;
	}

	if (argc <= optind) {	/* no brightness setting */
		r = EXIT_SUCCESS;
		goto done;
	}

	/* parse & calculate new brightness value */
	STR_SKP(argv[optind], isspace);
	if (br_prs(argv[optind]) || br_clc())
		goto done;

	/* set new brightness value */
	if (opt.vrb)
		printf(VRB_FMT_NEW_BR, br.val);
	if (ifc_set(opt.ifc, IFC_FN_BR, br.val))
		goto done;
	r = EXIT_SUCCESS;
done:
	cfg_free();
	return r;
}
