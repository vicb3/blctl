/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#ifndef _STR_H
#define _STR_H
#include "tps.h"

/* length of string literal */
#define STRLEN(s) (sizeof(s) - 1)

/* stringification */
#define STR_I(s) #s
#define STR(s) STR_I(s)

/* skip leading characters matching chk() */
#define STR_SKP(str, chk)\
	while (chk(*str))\
		str++

int str_b(const char *str);
int str_ul(ulong *dst, const char *str, char **end);
int str_f(float *dst, const char *str, char **end);
int str_pul(ulong *dst, ulong min, ulong max, const char *str);
#endif
