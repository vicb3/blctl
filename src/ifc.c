/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>

#include "err.h"
#include "ifc.h"
#include "str.h"

struct ifc ifc;
char ifc_nm[IFC_NM_MAX];

char *ifc_fnd(void)
{
	DIR *d;
	struct dirent *de;
	char *i = NULL;

	if (!(d = opendir(IFC_PTH))) {
		err("unable to open " IFC_PTH ": %s", STRERR);
		return NULL;
	}
	errno = 0;
	while ((de = readdir(d))) {
		if (!strcmp(de->d_name, ".") ||
		    !strcmp(de->d_name, ".."))
			continue;
		if (i) {
			errs("multiple entries under " IFC_PTH
			    ", unable to autoselect driver");
			ifc_nm[0] = 0;
			goto done;
		}
		strncpy(ifc_nm, de->d_name, IFC_NM_MAX);
		if (ifc_nm[IFC_NM_MAX - 1]) {
			err("entry name %s too long", de->d_name);
			ifc_nm[0] = 0;
			goto done;
		}
		i = ifc_nm;
	}
	if (errno)
		err("unable to read " IFC_PTH ": %s", STRERR);
	else if (!i)
		errs("no entries under " IFC_PTH);
done:
	closedir(d);
	return i;
}

int ifc_opn(const char *ifc, const char *ent, int flags)
{
	char p[IFC_PTH_MAX];
	size_t li, le;
	int f;

	if (strchr(ifc, '/') || !strcmp(ifc, ".") || !strcmp(ifc, "..")) {
		err("invalid interface name: %s", ifc);
		return -1;
	}
	li = strlen(ifc);
	le = strlen(ent);
	if (STRLEN(IFC_PTH) + li + le + 2 >= IFC_PTH_MAX) {
		err("unable to open " IFC_PTH "/%s/%s: pathname too long",
			ifc, ent);
		return -1;
	}
	memcpy(p, IFC_PTH, STRLEN(IFC_PTH));
	p[STRLEN(IFC_PTH)] = '/';
	memcpy(p + STRLEN(IFC_PTH) + 1, ifc, li);
	p[STRLEN(IFC_PTH) + li + 1] = '/';
	memcpy(p + STRLEN(IFC_PTH) + li + 2, ent, le);
	p[STRLEN(IFC_PTH) + li + le + 2] = 0;
	if ((f = open(p, flags)) < 0) {
		err("unable to open %s: %s", p, STRERR);
		return -1;
	}
	return f;
}

int ifc_get(const char *ifc, const char *ent, ulong *val)
{
	int f, r = -1;
	ssize_t c;
	char s[IFC_VAL_MAX], *e;

	if ((f = ifc_opn(ifc, ent, O_RDONLY)) < 0)
		return -1;
	c = read(f, s, IFC_VAL_MAX - 1);
	if (c <= 0) {
		err("unable to read " IFC_PTH "/%s/%s: %s", ifc, ent,
			(c) ? STRERR : "EOF");
		goto done;
	}
	do {
		if (s[c - 1] == '\n')
			s[c - 1] = 0;
		else
			break;
	} while (--c);
	if (str_ul(val, s, &e) || *e) {
		err("unable to parse " IFC_PTH "/%s/%s: %s", ifc, ent, s);
		goto done;
	}
	r = 0;
done:
	close(f);
	return r;
}

int ifc_set(const char *ifc, const char *ent, ulong val)
{
	int f, l, r = 0;
	ssize_t c;
	char s[IFC_VAL_MAX];

	l = snprintf(s, IFC_VAL_MAX, "%lu", val);
	if (l >= IFC_VAL_MAX) {
		err("unable to set " IFC_PTH "/%s/%s to %lu: value too long",
			ifc, ent, val);
		return -1;
	}
	if ((f = ifc_opn(ifc, ent, O_RDWR)) < 0)
		return -1;
	c = write(f, s, l);
	if (c < 0) {
		err("unable to set " IFC_PTH "/%s/%s to %s: %s",
			ifc, ent, s, STRERR);
		r = -1;
	} else if (c < l) {
		err("unable to set " IFC_PTH "/%s/%s to %lu: short write",
			ifc, ent, val);
		r = -1;
	}
	close(f);
	return r;
}
