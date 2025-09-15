/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#ifndef _IFC_H
#define _IFC_H
#include <limits.h>

#include "tps.h"

#define IFC_PTH		"/sys/class/backlight"
#define IFC_FN_BR	"brightness"
#define IFC_FN_BR_MAX	"max_brightness"
#define IFC_FN_PWR	"bl_power"

/* lengths */
#define IFC_NM_MAX	256
#define IFC_PTH_MAX	PATH_MAX
#define IFC_VAL_MAX	22

struct ifc {
	ulong br;	/* current brightness value */
	ulong max;	/* maximal brightness value */
	ulong pwr;	/* current power value */
	ulong stp;	/* current step (calculated) */
};

extern struct ifc ifc;

char *ifc_fnd(void);
int ifc_get(const char *ifc, const char *fnm, ulong *val);
int ifc_set(const char *ifc, const char *fnm, ulong val);
#endif
