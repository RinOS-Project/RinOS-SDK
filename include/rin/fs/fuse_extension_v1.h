/* SPDX-License-Identifier: MIT */
#ifndef RIN_FS_FUSE_EXTENSION_V1_H
#define RIN_FS_FUSE_EXTENSION_V1_H

#include <stdint.h>

/* RinOS FUSE extension requests use a private opcode range outside Linux FUSE.
 * An unsupported daemon must return ENOSYS; the kernel must not replace an
 * identity-checked request with an ordinary RENAME or UNLINK. */
#define RIN_FUSE_EXPECTED_RENAME_OPCODE UINT32_C(0x52494e52)
#define RIN_FUSE_EXPECTED_RENAME_VERSION UINT32_C(1)
#define RIN_FUSE_EXPECTED_UNLINK_OPCODE UINT32_C(0x52494e55)
#define RIN_FUSE_EXPECTED_UNLINK_VERSION UINT32_C(1)

#define RIN_FUSE_EXPECTED_RENAME_NOREPLACE UINT32_C(1)
#define RIN_FUSE_EXPECTED_RENAME_EXCHANGE UINT32_C(2)
#define RIN_FUSE_EXPECTED_RENAME_WHITEOUT UINT32_C(4)

/* Version 1 requires an exact struct_size, zero reserved fields and no
 * unknown flags. NUL-terminated old/new names follow the fixed payload. */
typedef struct RinFuseExpectedRenameV1 {
    uint32_t struct_size;
    uint32_t version;
    uint32_t flags;
    uint32_t reserved;
    uint64_t new_directory_node;
    uint64_t expected_node_id;
    uint64_t expected_inode;
    uint64_t expected_generation;
} RinFuseExpectedRenameV1;

typedef struct RinFuseExpectedUnlinkV1 {
    uint32_t struct_size;
    uint32_t version;
    uint32_t reserved0;
    uint32_t reserved1;
    uint64_t expected_node_id;
    uint64_t expected_inode;
    uint64_t expected_generation;
} RinFuseExpectedUnlinkV1;

#endif /* RIN_FS_FUSE_EXTENSION_V1_H */
