/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#ifndef _HLP_H
#define _HLP_H
#include "brt.h"
#include "dfl.h"
#include "ifc.h"
#include "pwr.h"

#define HLP_STR\
  NAME " " VERSION "\n"\
  "Usage:\n"\
  "    " NAME " [OPTION]... [BRIGTHNESS]\n\n"\
  "    BRIGHTNESS may be one of:\n"\
  "      " BR_CMD_MIN "/" BR_CMD_MAX "  "\
	"minimal/maximal value (see -m/-M)\n"\
  "      " BR_CMD_INC "/" BR_CMD_DEC "  "\
	"step increment/decrement (requires -s)\n"\
  "      sN       step setting to step #N (range 0..CNT-1; requires -s)\n"\
  "      VALUE    numeric brightness value (range MIN..MAX; see -m/-M)\n\n"\
  "Options:\n"\
  "    -c CFG   use config file CFG\n"\
  "    -h       output usage information\n"\
  "    -i IFC   use backlight interface " IFC_PTH "/IFC\n"\
  "    -m MIN   minimal brightness (range 0..MAX, default 0)\n"\
  "    -M MAX   maximal brightness (range 0..HW max, default: HW max)\n"\
  "    -o OFF   power off value for bl_power (default: " STR(DFL_PWR_OFF) ")\n"\
  "    -O ON    power on value for bl_power (default: " STR(DFL_PWR_ON) ")\n"\
  "    -p PWR   power setting (range 0.." STR(PWR_VAL_MAX)\
	" or one of on/off/toggle)\n"\
  "    -r       recurring brightness step increment/decrement\n"\
  "    -s CNT   step count for brightness setting\n"\
  "    -v       output verbose information"
#endif
