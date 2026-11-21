/* SPDX-License-Identifier: MIT */
/* Fixed-width Linux statx-compatible record used by RinOS VFS adapters. */
#ifndef RIN_SDK_RIN_FS_STATX_ABI_H
#define RIN_SDK_RIN_FS_STATX_ABI_H

#include <stddef.h>
#include <stdint.h>

#define RIN_AT_STATX_SYNC_TYPE  UINT32_C(0x6000)
#define RIN_AT_STATX_FORCE_SYNC UINT32_C(0x2000)
#define RIN_AT_STATX_DONT_SYNC  UINT32_C(0x4000)

#define RIN_STATX_TYPE             UINT32_C(0x000001)
#define RIN_STATX_MODE             UINT32_C(0x000002)
#define RIN_STATX_NLINK            UINT32_C(0x000004)
#define RIN_STATX_UID              UINT32_C(0x000008)
#define RIN_STATX_GID              UINT32_C(0x000010)
#define RIN_STATX_ATIME            UINT32_C(0x000020)
#define RIN_STATX_MTIME            UINT32_C(0x000040)
#define RIN_STATX_CTIME            UINT32_C(0x000080)
#define RIN_STATX_INO              UINT32_C(0x000100)
#define RIN_STATX_SIZE             UINT32_C(0x000200)
#define RIN_STATX_BLOCKS           UINT32_C(0x000400)
#define RIN_STATX_BASIC_STATS      UINT32_C(0x0007ff)
#define RIN_STATX_BTIME            UINT32_C(0x000800)
#define RIN_STATX_MNT_ID           UINT32_C(0x001000)
#define RIN_STATX_DIOALIGN         UINT32_C(0x002000)
#define RIN_STATX_MNT_ID_UNIQUE    UINT32_C(0x004000)
#define RIN_STATX_SUBVOL           UINT32_C(0x008000)
#define RIN_STATX_WRITE_ATOMIC     UINT32_C(0x010000)
#define RIN_STATX_DIO_READ_ALIGN   UINT32_C(0x020000)
#define RIN_STATX_RESERVED         UINT32_C(0x80000000)
#define RIN_STATX_ALL              UINT32_C(0x000fff)
#define RIN_STATX_V1_SIZE          UINT32_C(256)

typedef struct RinStatxTimestampV1 {
    int64_t tv_sec;
    uint32_t tv_nsec;
    int32_t reserved;
} RinStatxTimestampV1;

typedef struct RinStatxV1 {
    uint32_t stx_mask;
    uint32_t stx_blksize;
    uint64_t stx_attributes;
    uint32_t stx_nlink;
    uint32_t stx_uid;
    uint32_t stx_gid;
    uint16_t stx_mode;
    uint16_t reserved0;
    uint64_t stx_ino;
    uint64_t stx_size;
    uint64_t stx_blocks;
    uint64_t stx_attributes_mask;
    RinStatxTimestampV1 stx_atime;
    RinStatxTimestampV1 stx_btime;
    RinStatxTimestampV1 stx_ctime;
    RinStatxTimestampV1 stx_mtime;
    uint32_t stx_rdev_major;
    uint32_t stx_rdev_minor;
    uint32_t stx_dev_major;
    uint32_t stx_dev_minor;
    uint64_t stx_mnt_id;
    uint32_t stx_dio_mem_align;
    uint32_t stx_dio_offset_align;
    uint64_t stx_subvol;
    uint32_t stx_atomic_write_unit_min;
    uint32_t stx_atomic_write_unit_max;
    uint32_t stx_atomic_write_segments_max;
    uint32_t stx_dio_read_offset_align;
    uint32_t stx_atomic_write_unit_max_opt;
    uint32_t reserved1;
    uint64_t reserved2[8];
} RinStatxV1;

#if defined(__cplusplus) && !defined(MIDL_PASS)
static_assert(sizeof(RinStatxTimestampV1) == 16u,
              "RinStatxTimestampV1 ABI size");
static_assert(sizeof(RinStatxV1) == RIN_STATX_V1_SIZE,
              "RinStatxV1 ABI size");
static_assert(offsetof(RinStatxV1, stx_ino) == 32u,
              "RinStatxV1 inode offset");
static_assert(offsetof(RinStatxV1, stx_atime) == 64u,
              "RinStatxV1 timestamps offset");
static_assert(offsetof(RinStatxV1, stx_mnt_id) == 144u,
              "RinStatxV1 mount offset");
#elif !defined(MIDL_PASS)
_Static_assert(sizeof(RinStatxTimestampV1) == 16u,
               "RinStatxTimestampV1 ABI size");
_Static_assert(sizeof(RinStatxV1) == RIN_STATX_V1_SIZE,
               "RinStatxV1 ABI size");
_Static_assert(offsetof(RinStatxV1, stx_ino) == 32u,
               "RinStatxV1 inode offset");
_Static_assert(offsetof(RinStatxV1, stx_atime) == 64u,
               "RinStatxV1 timestamps offset");
_Static_assert(offsetof(RinStatxV1, stx_mnt_id) == 144u,
               "RinStatxV1 mount offset");
#endif

#endif /* RIN_SDK_RIN_FS_STATX_ABI_H */
