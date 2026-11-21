/* SPDX-License-Identifier: MIT */
/* Fixed-width WinCompat thread-control request shared with the scheduler. */
#ifndef RIN_SDK_THREAD_CONTROL_ABI_H
#define RIN_SDK_THREAD_CONTROL_ABI_H

#include <stddef.h>
#include <stdint.h>

#define RIN_THREAD_CONTROL_V1_VERSION UINT16_C(1)
#define RIN_THREAD_CONTROL_V1_SIZE UINT32_C(88)
#define RIN_THREAD_CONTROL_MAX_SUSPEND_COUNT UINT32_C(127)

#define RIN_THREAD_CONTROL_RESOLVE            UINT16_C(1)
#define RIN_THREAD_CONTROL_QUERY              UINT16_C(2)
#define RIN_THREAD_CONTROL_TERMINATE          UINT16_C(3)
#define RIN_THREAD_CONTROL_SUSPEND            UINT16_C(4)
#define RIN_THREAD_CONTROL_RESUME             UINT16_C(5)
#define RIN_THREAD_CONTROL_SET_PRIORITY       UINT16_C(6)
#define RIN_THREAD_CONTROL_RESOLVE_GENERATION UINT16_C(7)
#define RIN_THREAD_CONTROL_GET_AFFINITY       UINT16_C(8)
#define RIN_THREAD_CONTROL_SET_AFFINITY       UINT16_C(9)

#define RIN_THREAD_CONTROL_STATE_ACTIVE UINT32_C(1)
#define RIN_THREAD_CONTROL_STATE_TERMINATED UINT32_C(2)

#define RIN_THREAD_CONTROL_PRIORITY_IDLE          (-15)
#define RIN_THREAD_CONTROL_PRIORITY_LOWEST         (-2)
#define RIN_THREAD_CONTROL_PRIORITY_BELOW_NORMAL   (-1)
#define RIN_THREAD_CONTROL_PRIORITY_NORMAL         0
#define RIN_THREAD_CONTROL_PRIORITY_ABOVE_NORMAL   1
#define RIN_THREAD_CONTROL_PRIORITY_HIGHEST        2
#define RIN_THREAD_CONTROL_PRIORITY_TIME_CRITICAL  15

typedef struct RinThreadControlV1 {
    uint32_t struct_size;
    uint16_t version;
    uint16_t operation;
    uint32_t reserved_header;
    uint32_t process_slot;
    uint64_t process_generation;
    uint64_t thread_id;
    uint64_t thread_generation;
    uint32_t state;
    uint32_t suspend_count;
    uint32_t previous_suspend_count;
    int32_t priority;
    uint32_t exit_code;
    uint32_t reserved0;
    uint32_t reserved1;
    uint32_t reserved2;
    uint64_t reserved[2];
} RinThreadControlV1;

#if defined(__cplusplus) && !defined(MIDL_PASS)
static_assert(sizeof(RinThreadControlV1) == RIN_THREAD_CONTROL_V1_SIZE,
              "RinThreadControlV1 ABI size");
static_assert(offsetof(RinThreadControlV1, process_generation) == 16u,
              "RinThreadControlV1 process generation offset");
static_assert(offsetof(RinThreadControlV1, thread_id) == 24u,
              "RinThreadControlV1 thread ID offset");
static_assert(offsetof(RinThreadControlV1, reserved) == 72u,
              "RinThreadControlV1 reserved offset");
#elif !defined(MIDL_PASS)
_Static_assert(sizeof(RinThreadControlV1) == RIN_THREAD_CONTROL_V1_SIZE,
               "RinThreadControlV1 ABI size");
_Static_assert(offsetof(RinThreadControlV1, process_generation) == 16u,
               "RinThreadControlV1 process generation offset");
_Static_assert(offsetof(RinThreadControlV1, thread_id) == 24u,
               "RinThreadControlV1 thread ID offset");
_Static_assert(offsetof(RinThreadControlV1, reserved) == 72u,
               "RinThreadControlV1 reserved offset");
#endif

#endif /* RIN_SDK_THREAD_CONTROL_ABI_H */
