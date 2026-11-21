/* SPDX-License-Identifier: MIT */
/* Copy-only USB Audio publication records passed from the kernel to services. */
#ifndef RIN_AUDIO_USB_PUBLICATION_ABI_H
#define RIN_AUDIO_USB_PUBLICATION_ABI_H

#include <stdint.h>

#include <rin/driver/usb/audio/uac1_catalog_v1.h>
#include <rin/driver/usb/audio/uac2_catalog_v2.h>

#define RIN_AUDIO_USB_PUBLICATION_VERSION UINT32_C(1)
#define RIN_AUDIO_USB_PUBLICATION_EVENT_DISCOVERED UINT32_C(1)
#define RIN_AUDIO_USB_PUBLICATION_EVENT_ENDPOINT_ACTIVE UINT32_C(2)
#define RIN_AUDIO_USB_PUBLICATION_EVENT_REVOKED UINT32_C(3)
#define RIN_AUDIO_USB_PUBLICATION_PROTOCOL_UAC1 UINT32_C(0x01)
#define RIN_AUDIO_USB_PUBLICATION_PROTOCOL_UAC2 UINT32_C(0x02)
#define RIN_AUDIO_USB_PUBLICATION_PROTOCOL_MASK \
    (RIN_AUDIO_USB_PUBLICATION_PROTOCOL_UAC1 | \
     RIN_AUDIO_USB_PUBLICATION_PROTOCOL_UAC2)

typedef struct RinAudioUsbPublicationRecordV1 {
    uint32_t struct_size;
    uint32_t version;
    uint32_t event;
    uint32_t protocol_flags;
    uint32_t endpoint_active;
    uint32_t profile_index;
    uint64_t device_id;
    uint32_t port_index;
    uint32_t port_generation;
    uint32_t device_address;
    uint32_t bus_speed;
    uint16_t vendor_id;
    uint16_t product_id;
    uint16_t device_version;
    uint16_t active_protocol;
    RinUsbAudioUac1CatalogV1 uac1;
    RinUsbAudioUac2CatalogV1 uac2;
    uint64_t reserved[3];
} RinAudioUsbPublicationRecordV1;

#if defined(__cplusplus)
static_assert(sizeof(RinAudioUsbPublicationRecordV1) == 1712u,
              "USB Audio publication ABI drift");
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(RinAudioUsbPublicationRecordV1) == 1712u,
               "USB Audio publication ABI drift");
#endif

#endif /* RIN_AUDIO_USB_PUBLICATION_ABI_H */
