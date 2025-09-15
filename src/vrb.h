/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#ifndef _VRB_H
#define _VRB_H
#include "ifc.h"

#define VRB_FMT\
	"backlight interface: " IFC_PTH "/%s\n"\
	"current brightness: %lu\n"\
	"maximal brightness: %lu\n"\
	"configured brightness range: %lu-%lu\n"
#define VRB_FMT_STPS\
	"step count: %lu\n"\
	"step size: %0.2f\n"
#define VRB_FMT_SPTV "step s%lu: %lu\n"
#define VRB_FMT_PWR\
	"current power: %lu\n"\
	"power-off:%lu\n"\
	"power-on:%lu\n"
#define VRB_FMT_NEW_BR "new brightness: %lu\n"
#define VRB_FMT_NEW_PWR "new power: %lu\n"

void vrb(void);
#endif
