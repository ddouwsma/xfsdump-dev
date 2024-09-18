// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (C) 2024 Red Hat, Inc. All Rights Reserved.
 */

#ifndef _XFS_RESTORE_ASSERT_H_
#define _XFS_RESTORE_ASSERT_H_

#if defined(assert)
#undef assert
extern void __xfsrestore_assert_fail(const char *__assertion, const char *__file,
				     unsigned int __line, const char *__function);
#define assert(expr) \
	((expr) ? (void)0 : \
	__xfsrestore_assert_fail(#expr, __FILE__, __LINE__, __func__))
#endif

#endif /* _XFS_RESTORE_ASSERT_H_ */
