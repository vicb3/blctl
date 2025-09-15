/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (c) 2025 Vic B <vic@4ever.vip> */

#ifndef _ERR_H
#define _ERR_H
#include <errno.h>
#include <stdio.h>
#include <string.h>

#define ERR_PFX "error: "

#define err(fmt, ...) fprintf(stderr, ERR_PFX fmt "\n", __VA_ARGS__)
#define errs(str) fputs(ERR_PFX str "\n", stderr)
#define STRERR strerror(errno)
#endif
