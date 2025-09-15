/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#include <errno.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "str.h"

/* string to number */
#define STR_NUM(name, type, func)\
int name(type *dst, const char *str, char **end)\
{ \
	errno = 0;\
	*dst = func(str, end);\
	return (errno || (*end == str)) ? -1 : 0;\
}

/* decimal strtoul */
#define strtoul_d(n, e) strtoul(n, e, 10)


/* bool strings (even/odd position means false/true) */
const char *str_bs[] = {
	"0", "1",
	"off", "on",
	"no", "yes",
	"false", "true",
	NULL
};

/* string to bool */
int str_b(const char *str)
{
	int i;

	for (i = 0; str_bs[i]; i++) {
		if (!strcmp(str, str_bs[i]))
				return i & 1;
	};
	return -1;
}

/* string to ulong */
STR_NUM(str_ul, ulong, strtoul_d)

/* string to float */
STR_NUM(str_f, float, strtof)

/* string to ulong with proportional support: if str ends in % or is
 * a floating point value between 0 and 1, return proportional value
 * from the min - max range */
int str_pul(ulong *dst, ulong min, ulong max, const char *str)
{
	float f;
	char *e;

	if (!str)
		return 0;

	if (str_ul(dst, str, &e))
		return -1;
	if (!*e)
		return 0;
	if ((*e == '%') && (!*(e + 1)) && (*dst <= 100)) {
		*dst = min + ((*dst * (max - min) + 50) / 100);
		return 0;
	} else if (((*e == '.') || (*e == 'e') || (*e == 'E')) &&
		(!str_f(&f, str, &e) && !*e && (f >= 0) && (f <= 1))) {
		*dst = lround(min + (f * (max - min)));
		return 0;
	}
	return -1;
}
