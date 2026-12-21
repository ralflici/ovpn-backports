#ifndef _NET_OVPN_LINUX_SEQLOCK_H_
#define _NET_OVPN_LINUX_SEQLOCK_H_

#include <linux/version.h>
#include_next <linux/seqlock.h>

/* In v5.9 seqcount_spinlock_init was a static __always_inline function (it
 * became a macro in v5.10), whereas SEQCNT_SPINLOCK_ZERO has been a macro
 * since v5.9, so guarding with both version and macro avoids breaking either
 * v5.9 or a distro backport.
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 9, 0) && !defined(SEQCNT_SPINLOCK_ZERO)

typedef seqcount_t seqcount_spinlock_t;

#define seqcount_spinlock_init(s, lock)					\
	do {								\
		(void)(lock);						\
		seqcount_init(s);					\
	} while (0)

#endif /* LINUX_VERSION_CODE < KERNEL_VERSION(5, 9, 0) && !defined(SEQCNT_SPINLOCK_ZERO) */

#endif /* _NET_OVPN_LINUX_SEQLOCK_H_ */
