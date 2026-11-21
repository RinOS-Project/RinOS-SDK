/* SPDX-License-Identifier: MIT */
/* Fixed-width CPU-time ABI shared by libc and both target kernels. */
#ifndef RIN_SDK_CPU_TIME_ABI_H
#define RIN_SDK_CPU_TIME_ABI_H

/* A freestanding libcxx translation unit may already own the public
 * `_STDINT_H` definitions. Re-importing the compiler's hosted x86_64
 * typedefs there changes uint64_t from Rin's unsigned-long-long ABI and
 * causes a conflicting redeclaration. Kernel/hosted users still include the
 * normal stdint owner when no compatible definition is present. */
#if !defined(_STDINT_H)
#include <stdint.h>
#endif

#include "abi.h"
#include "../syscall_abi.h"

#define RIN_CPU_TIME_SCOPE_PROCESS 1u
#define RIN_CPU_TIME_SCOPE_THREAD  2u

#define RIN_CPU_TIME_CLOCK_ABI_VERSION UINT16_C(2)
#define RIN_CPU_TIME_CLOCK_OP_QUERY UINT16_C(0)
#define RIN_CPU_TIME_CLOCK_OP_CREATE_PROCESS UINT16_C(1)
#define RIN_CPU_TIME_CLOCK_OP_CREATE_THREAD UINT16_C(2)
#define RIN_CPU_TIME_CLOCK_ID_BASE INT32_C(-4096)
#define RIN_CPU_TIME_CLOCK_ID_COUNT UINT32_C(64)

typedef struct RinCpuTimeClockV2 {
    uint32_t struct_size;
    uint16_t version;
    uint16_t operation;
    int32_t clock_id;
    int32_t target_id;
    uint16_t scope;
    uint16_t reserved0;
    uint32_t target_process_slot;
    uint64_t target_process_generation;
    int32_t target_thread_id;
    uint32_t reserved1;
    uint64_t target_thread_generation;
    uint64_t cpu_time_ns;
    uint64_t reserved[2];
} RinCpuTimeClockV2;

#ifndef MIDL_PASS
static inline int rin_cpu_time_scope_is_valid(uint16_t scope)
{
    return scope == RIN_CPU_TIME_SCOPE_PROCESS ||
           scope == RIN_CPU_TIME_SCOPE_THREAD;
}

static inline int rin_cpu_time_v1_request_is_valid(const RinCpuTimeV1* value)
{
    return value && value->struct_size == sizeof(*value) &&
           value->version == RIN_CPU_TIME_ABI_VERSION &&
           rin_cpu_time_scope_is_valid(value->scope) &&
           value->reserved0 == 0u && value->reserved1 == 0u;
}

static inline int rin_cpu_time_clock_id_is_dynamic(int32_t clock_id)
{
    return clock_id <= RIN_CPU_TIME_CLOCK_ID_BASE &&
           clock_id > RIN_CPU_TIME_CLOCK_ID_BASE -
                          (int32_t)RIN_CPU_TIME_CLOCK_ID_COUNT;
}

static inline int rin_cpu_time_clock_v2_request_is_valid(
    const RinCpuTimeClockV2* value)
{
    if (value == NULL || value->struct_size != sizeof(*value) ||
        value->version != RIN_CPU_TIME_CLOCK_ABI_VERSION ||
        value->reserved0 != 0u || value->reserved1 != 0u ||
        value->reserved[0] != 0u || value->reserved[1] != 0u ||
        value->scope != 0u || value->target_process_slot != 0u ||
        value->target_process_generation != 0u ||
        value->target_thread_id != 0 ||
        value->target_thread_generation != 0u || value->cpu_time_ns != 0u)
        return 0;
    if (value->operation == RIN_CPU_TIME_CLOCK_OP_QUERY)
        return rin_cpu_time_clock_id_is_dynamic(value->clock_id) &&
               value->target_id == 0;
    if (value->clock_id != 0) return 0;
    if (value->operation == RIN_CPU_TIME_CLOCK_OP_CREATE_PROCESS)
        return value->target_id >= 0;
    if (value->operation == RIN_CPU_TIME_CLOCK_OP_CREATE_THREAD)
        return value->target_id > 0;
    return 0;
}

#if defined(__cplusplus)
static_assert(sizeof(RinCpuTimeClockV2) == 72u,
              "RinCpuTimeClockV2 ABI size drift");
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(RinCpuTimeClockV2) == 72u,
               "RinCpuTimeClockV2 ABI size drift");
#endif
#endif /* !MIDL_PASS */

#endif /* RIN_SDK_CPU_TIME_ABI_H */
