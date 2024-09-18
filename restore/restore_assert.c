// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2024 Red Hat, Inc. All Rights Reserved.
 */

#include <stddef.h>
#include <stdlib.h>

#include "config.h"

#include "mlog.h"

/*
 * Override glibc __assert_fail to allow users to optionally ignore assertions.
 *
 * We could optionally require a number of assertions to skip, allowing the user
 * to consider each problem and continue only if a specified number is not
 * exceeded
 */

extern int workaround_assert;

void __xfsrestore_assert_fail(const char *__assertion, const char *__file,
			      unsigned int __line, const char *__function)
{
	static int assert_count;
	assert_count++;

	mlog(MLOG_ERROR|MLOG_NOLOCK, _("%s:%d: %s: Assertion %s failed\n"),
			__file, __line, __function, __assertion);

	if(!workaround_assert) {
		mlog(MLOG_ERROR|MLOG_NOLOCK, _("Recovery may be possible using the `-z` option\n"));
		abort();
	}
}



