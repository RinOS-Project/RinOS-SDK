/* SPDX-License-Identifier: MIT */
/* Public, self-contained ABI for NVIDIA Ada generation admission.
 *
 * This header is owned by the SDK. It includes no kernel or OS-Core header
 * and describes only pointer-free, versioned facts: the AD102 resource
 * profile a board must prove, the Ada generation classification of a PCI
 * device ID, and the retained admission record a driver issues after it has
 * bound PCI evidence, BAR/MSI-X resources and an authenticated firmware
 * identity to one device generation and one resource lease.
 *
 * Admission is fail-closed. Only the AD102 row below has an admitted
 * provider; the other Ada generations are classified so that a known Ada
 * device is reported precisely instead of being folded into the AD102
 * provider. A capability bit is present only when the admitted row can
 * service the class; queue, engine and display capabilities are not part of
 * this record and must not be synthesized from it. */

#ifndef RIN_DRIVER_GPU_NVIDIA_ADA_ADMISSION_V1_H
#define RIN_DRIVER_GPU_NVIDIA_ADA_ADMISSION_V1_H

#include <stdint.h>

#include <rin/driver/gpu/firmware_identity_v1.h>
#include <rin/driver/gpu/pci_catalog_v1.h>

#define RIN_GPU_NVIDIA_ADA_ADMISSION_V1_VERSION UINT32_C(0x00010000)

/* AD102 resource profile. These values are the public contract the
 * admission record is checked against; a board that proves less is not
 * admitted. */
#define RIN_GPU_NVIDIA_ADA_CONTROL_BAR_INDEX UINT32_C(0)
#define RIN_GPU_NVIDIA_ADA_VRAM_BAR_INDEX UINT32_C(1)
#define RIN_GPU_NVIDIA_ADA_MIN_CONTROL_BYTES UINT64_C(0x1000000)
#define RIN_GPU_NVIDIA_ADA_MIN_VRAM_BYTES UINT64_C(0x10000000)
#define RIN_GPU_NVIDIA_ADA_MSIX_VECTOR_COUNT UINT32_C(4)
#define RIN_GPU_NVIDIA_ADA_QUEUE_COUNT UINT32_C(3)
#define RIN_GPU_NVIDIA_ADA_GPUVA_PAGE_SHIFT UINT32_C(12)
#define RIN_GPU_NVIDIA_ADA_GPUVA_LEVEL_COUNT UINT32_C(4)
#define RIN_GPU_NVIDIA_ADA_GPUVA_ENTRIES_PER_LEVEL_SHIFT UINT32_C(9)
#define RIN_GPU_NVIDIA_ADA_PHYSICAL_ADDRESS_BITS UINT32_C(48)

/* Ada generations. Only AD102 has an admitted provider row; the remaining
 * values exist so a known non-AD102 Ada device fails closed as a recognized
 * but unadmitted generation. Device IDs are the public PCI IDs of each die
 * (for example AD102: 0x2684, AD103: 0x2704, AD104: 0x2786). */
typedef enum RinGpuNvidiaAdaGenerationV1 {
    RIN_GPU_NVIDIA_ADA_GENERATION_UNKNOWN = 0,
    RIN_GPU_NVIDIA_ADA_GENERATION_AD102 = 1,
    RIN_GPU_NVIDIA_ADA_GENERATION_AD103 = 2,
    RIN_GPU_NVIDIA_ADA_GENERATION_AD104 = 3,
    RIN_GPU_NVIDIA_ADA_GENERATION_AD106 = 4,
    RIN_GPU_NVIDIA_ADA_GENERATION_AD107 = 5
} RinGpuNvidiaAdaGenerationV1;

#define RIN_GPU_NVIDIA_ADA_PROVIDER_NONE UINT32_C(0)
#define RIN_GPU_NVIDIA_ADA_PROVIDER_AD102_V1 UINT32_C(0x41443101)

/* Memory classes the admitted AD102 provider's page-table owner can
 * service: dedicated VRAM and IOMMU-isolated system memory. */
#define RIN_GPU_NVIDIA_ADA_CAP_LOCAL_MEMORY UINT32_C(0x00000001)
#define RIN_GPU_NVIDIA_ADA_CAP_SYSTEM_MEMORY UINT32_C(0x00000002)
#define RIN_GPU_NVIDIA_ADA_CAP_KNOWN \
    (RIN_GPU_NVIDIA_ADA_CAP_LOCAL_MEMORY | \
     RIN_GPU_NVIDIA_ADA_CAP_SYSTEM_MEMORY)

/* The admitted firmware identity was authenticated (signed admission). */
#define RIN_GPU_NVIDIA_ADA_ADMISSION_FLAG_FIRMWARE_AUTHENTICATED \
    UINT32_C(0x00000001)
#define RIN_GPU_NVIDIA_ADA_ADMISSION_FLAG_KNOWN \
    RIN_GPU_NVIDIA_ADA_ADMISSION_FLAG_FIRMWARE_AUTHENTICATED

/* Classify a PCI device ID alone. Returns UNKNOWN for a non-NVIDIA vendor
 * or an unlisted device ID. This is a routing hint only; it never admits a
 * device. */
static inline RinGpuNvidiaAdaGenerationV1
rin_gpu_nvidia_ada_generation_v1_classify(uint16_t vendor_id,
                                          uint16_t device_id)
{
    static const struct {
        uint16_t device_id;
        uint16_t generation;
    } table[] = {
        /* AD102 */
        {UINT16_C(0x2684), RIN_GPU_NVIDIA_ADA_GENERATION_AD102},
        {UINT16_C(0x2685), RIN_GPU_NVIDIA_ADA_GENERATION_AD102},
        {UINT16_C(0x2689), RIN_GPU_NVIDIA_ADA_GENERATION_AD102},
        /* AD103 */
        {UINT16_C(0x2702), RIN_GPU_NVIDIA_ADA_GENERATION_AD103},
        {UINT16_C(0x2704), RIN_GPU_NVIDIA_ADA_GENERATION_AD103},
        {UINT16_C(0x2705), RIN_GPU_NVIDIA_ADA_GENERATION_AD103},
        {UINT16_C(0x2709), RIN_GPU_NVIDIA_ADA_GENERATION_AD103},
        {UINT16_C(0x2757), RIN_GPU_NVIDIA_ADA_GENERATION_AD103},
        /* AD104 */
        {UINT16_C(0x2782), RIN_GPU_NVIDIA_ADA_GENERATION_AD104},
        {UINT16_C(0x2783), RIN_GPU_NVIDIA_ADA_GENERATION_AD104},
        {UINT16_C(0x2786), RIN_GPU_NVIDIA_ADA_GENERATION_AD104},
        /* AD106 */
        {UINT16_C(0x2803), RIN_GPU_NVIDIA_ADA_GENERATION_AD106},
        {UINT16_C(0x2805), RIN_GPU_NVIDIA_ADA_GENERATION_AD106},
        /* AD107 */
        {UINT16_C(0x2882), RIN_GPU_NVIDIA_ADA_GENERATION_AD107},
        {UINT16_C(0x28a0), RIN_GPU_NVIDIA_ADA_GENERATION_AD107},
        {UINT16_C(0x28e0), RIN_GPU_NVIDIA_ADA_GENERATION_AD107},
        {UINT16_C(0x28e1), RIN_GPU_NVIDIA_ADA_GENERATION_AD107},
    };
    uint32_t index;

    if (vendor_id != RIN_GPU_PCI_VENDOR_NVIDIA)
        return RIN_GPU_NVIDIA_ADA_GENERATION_UNKNOWN;
    for (index = 0u; index < (uint32_t)(sizeof(table) / sizeof(table[0]));
         ++index)
        if (table[index].device_id == device_id)
            return (RinGpuNvidiaAdaGenerationV1)table[index].generation;
    return RIN_GPU_NVIDIA_ADA_GENERATION_UNKNOWN;
}

/* Retained admission record. Published by the driver only after PCI
 * identity, BAR/MSI-X resources and the authenticated firmware identity
 * have been bound to the same device cookie/generation and resource lease.
 * Board identity stays exact: the subsystem pair is retained, and a zero
 * (wildcard) pair is never valid. */
typedef struct RinGpuNvidiaAdaAdmissionV1 {
    uint32_t struct_size;
    uint32_t version;
    uint32_t generation;
    uint32_t provider;
    uint32_t capabilities;
    uint32_t flags;
    uint16_t vendor_id;
    uint16_t device_id;
    uint16_t subsystem_vendor_id;
    uint16_t subsystem_device_id;
    uint8_t pci_revision;
    uint8_t reserved0[3];
    uint32_t reserved1;
    uint64_t firmware_version;
    uint64_t firmware_generation;
    uint64_t device_cookie;
    uint64_t device_generation;
    uint64_t resource_lease;
    uint64_t control_bar_bytes;
    uint64_t vram_bar_bytes;
    uint32_t msix_vector_count;
    uint32_t queue_count;
    uint8_t content_hash[RIN_GPU_FIRMWARE_V1_SHA256_BYTES];
    uint8_t trusted_key_id[RIN_GPU_FIRMWARE_V1_SHA256_BYTES];
    uint64_t reserved[2];
} RinGpuNvidiaAdaAdmissionV1;

static inline int rin_gpu_nvidia_ada_digest_v1_nonzero(const uint8_t* digest)
{
    uint32_t index;
    uint8_t any = 0u;

    if (!digest) return 0;
    for (index = 0u; index < RIN_GPU_FIRMWARE_V1_SHA256_BYTES; ++index)
        any = (uint8_t)(any | digest[index]);
    return any != 0u;
}

/* Structural validation of a retained admission record: only the admitted
 * AD102 row, exact resource-profile minima, and capability/flag coherence
 * are accepted. */
static inline int rin_gpu_nvidia_ada_admission_v1_valid(
    const RinGpuNvidiaAdaAdmissionV1* admission)
{
    if (!admission || admission->struct_size != sizeof(*admission) ||
        admission->version != RIN_GPU_NVIDIA_ADA_ADMISSION_V1_VERSION ||
        admission->generation != RIN_GPU_NVIDIA_ADA_GENERATION_AD102 ||
        admission->provider != RIN_GPU_NVIDIA_ADA_PROVIDER_AD102_V1 ||
        admission->capabilities != RIN_GPU_NVIDIA_ADA_CAP_KNOWN ||
        admission->flags != RIN_GPU_NVIDIA_ADA_ADMISSION_FLAG_KNOWN ||
        admission->vendor_id != RIN_GPU_PCI_VENDOR_NVIDIA ||
        admission->device_id != RIN_GPU_PCI_NVIDIA_ADA_DEVICE ||
        admission->subsystem_vendor_id == 0u ||
        admission->subsystem_device_id == 0u ||
        admission->reserved0[0] != 0u || admission->reserved0[1] != 0u ||
        admission->reserved0[2] != 0u || admission->reserved1 != 0u ||
        admission->firmware_version == 0u ||
        admission->firmware_generation == 0u ||
        admission->device_cookie == 0u || admission->device_generation == 0u ||
        admission->resource_lease == 0u ||
        admission->control_bar_bytes < RIN_GPU_NVIDIA_ADA_MIN_CONTROL_BYTES ||
        admission->vram_bar_bytes < RIN_GPU_NVIDIA_ADA_MIN_VRAM_BYTES ||
        admission->msix_vector_count < RIN_GPU_NVIDIA_ADA_MSIX_VECTOR_COUNT ||
        admission->msix_vector_count > RIN_GPU_PCI_MAX_MSIX_VECTORS ||
        admission->queue_count != RIN_GPU_NVIDIA_ADA_QUEUE_COUNT ||
        !rin_gpu_nvidia_ada_digest_v1_nonzero(admission->content_hash) ||
        !rin_gpu_nvidia_ada_digest_v1_nonzero(admission->trusted_key_id) ||
        admission->reserved[0] != 0u || admission->reserved[1] != 0u)
        return 0;
    return 1;
}

/* Owner-boundary revalidation: the retained record must still belong to
 * the exact board identity, device generation and resource lease it was
 * issued for. Lease replacement or a device reset therefore invalidates
 * the admission. */
static inline int rin_gpu_nvidia_ada_admission_v1_matches(
    const RinGpuNvidiaAdaAdmissionV1* admission, uint16_t vendor_id,
    uint16_t device_id, uint16_t subsystem_vendor_id,
    uint16_t subsystem_device_id, uint64_t device_cookie,
    uint64_t device_generation, uint64_t resource_lease)
{
    return rin_gpu_nvidia_ada_admission_v1_valid(admission) &&
           admission->vendor_id == vendor_id &&
           admission->device_id == device_id &&
           admission->subsystem_vendor_id == subsystem_vendor_id &&
           admission->subsystem_device_id == subsystem_device_id &&
           admission->device_cookie == device_cookie &&
           admission->device_generation == device_generation &&
           admission->resource_lease == resource_lease;
}

#if defined(__cplusplus)
static_assert(sizeof(RinGpuNvidiaAdaAdmissionV1) == 184u,
              "NVIDIA Ada admission ABI drift");
#else
_Static_assert(sizeof(RinGpuNvidiaAdaAdmissionV1) == 184u,
               "NVIDIA Ada admission ABI drift");
#endif

#endif /* RIN_DRIVER_GPU_NVIDIA_ADA_ADMISSION_V1_H */
