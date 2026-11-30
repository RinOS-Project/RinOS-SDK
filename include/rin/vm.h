/* SPDX-License-Identifier: MIT */
/* Versioned userspace ABI for kernel-owned x86 virtual machines. */
#ifndef RIN_SDK_VM_H
#define RIN_SDK_VM_H

#include <stdint.h>

#include "rin/contract_abi.h"
#include "rin/syscall_abi.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RIN_VM_ABI_VERSION UINT16_C(1)
#define RIN_VM_MAX_VCPUS UINT32_C(16)
#define RIN_VM_MAX_MEMORY_BYTES UINT64_C(0x10000000)
#define RIN_VM_MAX_TRANSFER_BYTES UINT32_C(65536)
#define RIN_VM_MAX_DEVICES UINT32_C(32)
#define RIN_VM_ABI_REQUEST_SIZE_BYTES UINT32_C(632)
#define RIN_VM_ABI_RESPONSE_SIZE_BYTES UINT32_C(688)

#define RIN_VM_FEATURE_VMX UINT64_C(0x0001)
#define RIN_VM_FEATURE_SVM UINT64_C(0x0002)
#define RIN_VM_FEATURE_EPT_NPT UINT64_C(0x0004)
#define RIN_VM_FEATURE_VCPU_TIMER UINT64_C(0x0008)
#define RIN_VM_FEATURE_EXTERNAL_INTERRUPTS UINT64_C(0x0010)
#define RIN_VM_FEATURE_X86_64_GUEST UINT64_C(0x0020)

typedef uint64_t RinVmHandle;
typedef uint64_t RinVmVcpuHandle;

typedef enum RinVmBackendV1 {
    RIN_VM_BACKEND_NONE = 0,
    RIN_VM_BACKEND_VMX = 1,
    RIN_VM_BACKEND_SVM = 2
} RinVmBackendV1;

typedef enum RinVmOperationV1 {
    RIN_VM_OP_QUERY = 1,
    RIN_VM_OP_CREATE = 2,
    RIN_VM_OP_DESTROY = 3,
    RIN_VM_OP_MEMORY_READ = 4,
    RIN_VM_OP_MEMORY_WRITE = 5,
    RIN_VM_OP_VCPU_CREATE = 6,
    RIN_VM_OP_VCPU_RUN = 7,
    RIN_VM_OP_VCPU_SET_STATE = 8,
    RIN_VM_OP_VCPU_DESTROY = 9,
    RIN_VM_OP_DEVICE_REGISTER = 10,
    RIN_VM_OP_DEVICE_UNREGISTER = 11,
    RIN_VM_OP_VCPU_SET_TIMER = 12,
    RIN_VM_OP_VCPU_CANCEL_TIMER = 13,
    RIN_VM_OP_VCPU_INJECT_INTERRUPT = 14,
    RIN_VM_OP_VCPU_STOP = 15,
    RIN_VM_OP_VCPU_WAIT = 16
} RinVmOperationV1;

typedef enum RinVmStatusV1 {
    RIN_VM_STATUS_OK = 0,
    RIN_VM_STATUS_DENIED = -1, /* -EPERM */
    RIN_VM_STATUS_NOT_FOUND = -2, /* -ENOENT */
    RIN_VM_STATUS_HARDWARE_FAILURE = -5, /* -EIO */
    RIN_VM_STATUS_LIMIT = -7, /* -E2BIG */
    RIN_VM_STATUS_OUT_OF_MEMORY = -12, /* -ENOMEM */
    RIN_VM_STATUS_FAULT = -14, /* -EFAULT */
    RIN_VM_STATUS_ALREADY_EXISTS = -17, /* -EEXIST */
    RIN_VM_STATUS_BUSY = -16, /* -EBUSY */
    RIN_VM_STATUS_INVALID_ARGUMENT = -22, /* -EINVAL */
    RIN_VM_STATUS_INVALID_STATE = -71, /* -EPROTO */
    RIN_VM_STATUS_UNSUPPORTED = -207 /* -EOPNOTSUPP */
} RinVmStatusV1;

typedef enum RinVmGuestModeV1 {
    RIN_VM_GUEST_IA32 = 1,
    RIN_VM_GUEST_X86_64 = 2
} RinVmGuestModeV1;

typedef enum RinVmExitReasonV1 {
    RIN_VM_EXIT_UNKNOWN = 0,
    RIN_VM_EXIT_EXTERNAL_INTERRUPT = 1,
    RIN_VM_EXIT_EXCEPTION = 2,
    RIN_VM_EXIT_MEMORY_FAULT = 3,
    RIN_VM_EXIT_HALT = 4,
    RIN_VM_EXIT_IO = 5,
    RIN_VM_EXIT_MSR = 6,
    RIN_VM_EXIT_SHUTDOWN = 7,
    RIN_VM_EXIT_INVALID_GUEST = 8,
    RIN_VM_EXIT_CPU_RECOVERY_REQUIRED = 9,
    RIN_VM_EXIT_CPUID = 10,
    RIN_VM_EXIT_NMI = 11,
    RIN_VM_EXIT_CONTROL_REGISTER = 12,
    RIN_VM_EXIT_DEBUG_REGISTER = 13,
    RIN_VM_EXIT_CANCELED = 14,
    RIN_VM_EXIT_HOST_SUSPEND = 15
} RinVmExitReasonV1;

typedef enum RinVmDeviceKindV1 {
    RIN_VM_DEVICE_IO_PORTS = 1,
    RIN_VM_DEVICE_MMIO = 2
} RinVmDeviceKindV1;

/* Capability syscalls accept only fixed records and caller-owned transfer
 * buffers. Host physical addresses and VMX/SVM control structures never cross
 * this boundary. */
static inline int32_t rin_vm_call_v1(RinVmAbiRequestV1* request,
                                     RinVmAbiResponseV1* response)
{
#if !defined(syscall)
    extern long syscall(long number, ...);
#endif
    if (request == 0 || response == 0) return RIN_VM_STATUS_INVALID_ARGUMENT;
    return (int32_t)syscall(RIN_SYS_VM_CALL, request, response);
}

#ifdef __cplusplus
}
#endif

#endif /* RIN_SDK_VM_H */
