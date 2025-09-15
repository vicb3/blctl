/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#include <fcntl.h>
#include <stdlib.h>
#ifdef CFG_MMAP
#include <sys/mman.h>
#endif
#include <sys/stat.h>
#include <unistd.h>

#include "cfg.h"
#include "err.h"
#include "str.h"

cfgs cfg;

/* config entries */
#define CFGE(id, dst) {id, STRLEN(id), dst}
struct cfge {
	const char *id;
	size_t ln;
	char **dst;
} cfge[] = {
	CFGE(CFG_OPT_IFC, &cfg.ifc),
	CFGE(CFG_OPT_MAX, &cfg.max),
	CFGE(CFG_OPT_MIN, &cfg.min),
	CFGE(CFG_OPT_PWR_OFF, &cfg.pwr_off),
	CFGE(CFG_OPT_PWR_ON, &cfg.pwr_on),
	CFGE(CFG_OPT_RCR, &cfg.rcr),
	CFGE(CFG_OPT_STPS, &cfg.stps),
	{NULL, 0, NULL}
};

#define SPC(c) ((c == ' ') || (c == '\t') || (c == '\r'))

/* parse line data between s and (not included) e */
int cfg_dprs(const char *s, const char *e)
{
	const char *en, *sv;	/* end of name, start of value */
	struct cfge *ce;

	while (SPC(*(e - 1)))	/* strip trailing space */
		e--;
	en = s;
	while (*en != '=')	/* find separator */
		if (++en >= e)	/* no separator */
			return -1;
	sv = en + 1;
	if (sv >= e)		/* no value */
		return -1;
	while (SPC(*(en - 1)))	/* strip trailing space from name */
		en--;
	while (SPC(*sv))	/* strip leading space from value */
		if (++sv >= e)	/* no value */
			return -1;

	for (ce = cfge; ce->id; ce++) {
		if ((size_t) (en - s) != ce->ln)
			continue;
		if (memcmp(s, ce->id, en - s))
			continue;
		if (*ce->dst)
			return -1;
		if (!(*ce->dst = malloc(e - sv + 1)))
			return -1;
		memcpy(*ce->dst, sv, e - sv);
		(*ce->dst)[e - sv] = '\0';
		return 0;
	}
	return -1;
}

ulong cfg_prs(const char *c, size_t l)
{
	const char *d = NULL, *e = c + l;
	ulong n = 0;
	int r;
line:
	n++;
	while (SPC(*c))		/* leading space */
		if (++c >= e)	/* stop on EOF */
			goto done;
	if (*c == '#')		/* comment */
		goto cmnt;
	if (*c == '\n') {	/* blank line */
		if (++c >= e)	/* stop on EOF */
			goto done;
		goto line;
	}
	d = c;
data:
	if (++c >= e)		/* stop on EOF */
		goto done;
	if (*c == '#') {	/* comment after data */
		r = cfg_dprs(d, c);
		d = NULL;
		if (r)		/* stop on parse error */
			goto done;
		goto cmnt;
	}
	if (*c != '\n')		/* find EOL */
		goto data;
	r = cfg_dprs(d, c);
	d = NULL;
	if (r || (++c >= e))	/* stop on parse error or EOF */
		goto done;
	goto line;
cmnt:
	if (++c >= e)		/* stop on EOF */
		goto done;
	while (*c != '\n')	/* find EOL */
		if (++c >= e)	/* stop on EOF */
			goto done;
	if (++c >= e)		/* stop on EOF */
		goto done;
	goto line;
done:
	if (d)			/* parse last unterminated line */
		r = cfg_dprs(d, c);
	return r ? n : 0;
}

int cfg_get(const char *cf, size_t max)
{
	char *b = NULL;
	int f;
	ulong n;
	struct stat s;
	int r = -1;
#ifndef CFG_MMAP
	ssize_t p;
	size_t t = 0;
#endif

	if ((f = open(cf, O_RDONLY)) < 0) {
		err("unable to open %s: %s", cf, STRERR);
		return -1;
	}
	if (fstat(f, &s) < 0) {
		err("unable to stat %s: %s", cf, STRERR);
		goto fail;
	}
	if ((size_t) s.st_size > max) {
		err("size of %s exceeds maximum of %zu bytes", cf, max);
		goto fail;
	}
	if (!s.st_size) {
		r = 0;
		goto fail;
	}
#ifdef CFG_MMAP
	b = mmap(NULL, s.st_size, PROT_READ, MAP_PRIVATE, f, 0);
	close(f);
	if (b == MAP_FAILED) {
		err("unable to map %s: %s", cf, STRERR);
		return -1;
	}
#else
	if (!(b = malloc(s.st_size))) {
		err("unable to allocate memory for %s", cf);
		goto fail;
	}
read:
	p = read(f, b + t, s.st_size - t);
	if (p < 0) {
		if (errno == EINTR)
			goto read;
		err("unable to read %s: %s", cf, STRERR);
		goto fail;
	}
	if (!p)
		s.st_size = t;
	else if ((t += p) < (size_t) s.st_size)
		goto read;
	close(f);
#endif
	if ((n = cfg_prs(b, s.st_size)))
		err("parsing of %s failed on line %lu", cf, n);
#ifdef CFG_MMAP
	munmap((void *) b, s.st_size);
#else
	free(b);
#endif
	return n ? -1 : 0;
fail:
#ifndef CFG_MMAP
	free(b);
#endif
	close(f);
	return r;
}

void cfg_free(void)
{
	struct cfge *ce;

	for (ce = cfge; ce->id; ce++)
		if (*ce->dst)
			free(*ce->dst);
}
