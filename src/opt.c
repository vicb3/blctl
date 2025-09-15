/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#include <ctype.h>
#include <unistd.h>

#include "dfl.h"
#include "err.h"
#include "opt.h"
#include "pwr.h"
#include "str.h"

opts opt = {
	.pwr_off = DFL_PWR_OFF,
	.pwr_on = DFL_PWR_ON
};

int opt_get(int argc, char *argv[])
{
	int o;

	opterr = 0;
	while ((o = getopt(argc, argv, OPT_STR)) > 0) {
		switch(o) {
		case 'c':
			opt.cfg = optarg;
			break;
		case 'h':
			opt.hlp = 1;
			break;
		case 'i':
			opt.ifc = optarg;
			break;
		case 'M':
			STR_SKP(optarg, isspace);
			opt.str.max = optarg;
			break;
		case 'm':
			STR_SKP(optarg, isspace);
			opt.str.min = optarg;
			break;
		case 'O':
			STR_SKP(optarg, isspace);
			opt.str.pwr_on = optarg;
			break;
		case 'o':
			STR_SKP(optarg, isspace);
			opt.str.pwr_off = optarg;
			break;
		case 'p':
			STR_SKP(optarg, isspace);
			opt.pwr = optarg;
			break;
		case 'r':
			opt.rcr = 1;
			break;
		case 's':
			STR_SKP(optarg, isspace);
			opt.str.stps = optarg;
			break;
		case 'v':
			opt.vrb = 1;
			break;
		case ':':
			err("missing option argument for -%c", optopt);
			return -1;
		default:
			err("unknown option -%c", optopt);
			return -1;
		}
	}
	return 0;
}

int opt_prs(ulong ifc_max)
{
	char *e;
	
	opt.max = ifc_max;
	if (opt.str.max && ((*opt.str.max == '-') ||
		str_pul(&opt.max, 0, ifc_max, opt.str.max))) {
		err("invalid max value: %s", opt.str.max);
		return -1;	
	}
	if (opt.str.min && ((*opt.str.min == '-') ||
		str_pul(&opt.min, 0, opt.max, opt.str.min))) {
		err("invalid min value: %s", opt.str.min);
		return -1;	
	}
	if (opt.str.pwr_off && ((*opt.str.pwr_off == '-') ||
		(str_ul(&opt.pwr_off, opt.str.pwr_off, &e) || *e))) {
		err("invalid power off value: %s", opt.str.pwr_off);
		return -1;	
	}
	if (opt.str.pwr_on && ((*opt.str.pwr_on == '-') ||
		(str_ul(&opt.pwr_on, opt.str.pwr_on, &e) || *e))) {
		err("invalid power on value: %s", opt.str.pwr_on);
		return -1;	
	}
	if (opt.str.stps && ((*opt.str.stps == '-') ||
		(str_ul(&opt.stps, opt.str.stps, &e) || *e))) {
		err("invalid step count: %s", opt.str.stps);
		return -1;	
	}
	return 0;
}

int opt_chk(ulong ifc_max)
{
	if (!opt.max) {
		errs("max value unknown or zero");
		return -1;
	}
	if (opt.max > ifc_max) {
		err("max value too high (driver limit %lu): %lu",
			ifc_max, opt.max);
		return -1;
	}
	if (opt.min > opt.max) {
		err("min value too high (limit %lu): %lu", opt.max, opt.min);
		return -1;
	}
	if (opt.pwr_off > PWR_VAL_MAX) {
		err("power off value too high (limit " STR(PWR_VAL_MAX)
			"): %lu", opt.pwr_off);
		return -1;
	}
	if (opt.pwr_on > PWR_VAL_MAX) {
		err("power on value too high (limit " STR(PWR_VAL_MAX)
			" ): %lu", opt.pwr_on);
		return -1;
	}
	if (opt.stps == 1) {
		errs("step count too low");
		return -1;
	}
	if (opt.stps > (opt.max - opt.min + 1)) {
		err("step count too high: %lu", opt.stps);
		return -1;
	}
	return 0;
}
