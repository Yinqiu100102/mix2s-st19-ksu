/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _KSU_COMPAT_H
#define _KSU_COMPAT_H

#include <linux/version.h>
#include <linux/uaccess.h>

/*
 * Pre-5.8 kernels name the "no-fault" uaccess helpers differently:
 *   strncpy_from_user_nofault -> strncpy_from_unsafe_user
 *   copy_from_user_nofault   -> probe_user_read
 *   copy_to_user_nofault     -> probe_user_write
 *   copy_from_kernel_nofault -> probe_kernel_read
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 8, 0)
static inline long ksu_strncpy_from_user_nofault(char *dst, const void __user *unsafe_addr, long count)
{
	return strncpy_from_unsafe_user(dst, unsafe_addr, count);
}
#define strncpy_from_user_nofault ksu_strncpy_from_user_nofault
#define copy_from_user_nofault probe_user_read
#define copy_to_user_nofault probe_user_write
#define copy_from_kernel_nofault probe_kernel_read
#define copy_to_kernel_nofault probe_kernel_write
#endif

#endif /* _KSU_COMPAT_H */
