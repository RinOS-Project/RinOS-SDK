/* SPDX-License-Identifier: MIT */
/* Linux cachestat syscall record layouts shared by libc and kernel VFS. */
#ifndef RIN_SDK_LINUX_CACHESTAT_ABI_H
#define RIN_SDK_LINUX_CACHESTAT_ABI_H

#include <stddef.h>
#include <stdint.h>

struct cachestat_range {
    uint64_t off;
    uint64_t len;
};

struct cachestat {
    uint64_t nr_cache;
    uint64_t nr_dirty;
    uint64_t nr_writeback;
    uint64_t nr_evicted;
    uint64_t nr_recently_evicted;
};

#if defined(__cplusplus) && !defined(MIDL_PASS)
static_assert(sizeof(struct cachestat_range) == 16u,
              "cachestat_range ABI size");
static_assert(offsetof(struct cachestat_range, len) == 8u,
              "cachestat_range.len ABI offset");
static_assert(sizeof(struct cachestat) == 40u, "cachestat ABI size");
static_assert(offsetof(struct cachestat, nr_recently_evicted) == 32u,
              "cachestat.nr_recently_evicted ABI offset");
#elif !defined(MIDL_PASS)
_Static_assert(sizeof(struct cachestat_range) == 16u,
               "cachestat_range ABI size");
_Static_assert(offsetof(struct cachestat_range, len) == 8u,
               "cachestat_range.len ABI offset");
_Static_assert(sizeof(struct cachestat) == 40u, "cachestat ABI size");
_Static_assert(offsetof(struct cachestat, nr_recently_evicted) == 32u,
               "cachestat.nr_recently_evicted ABI offset");
#endif

#endif /* RIN_SDK_LINUX_CACHESTAT_ABI_H */
