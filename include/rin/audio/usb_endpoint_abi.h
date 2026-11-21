/* SPDX-License-Identifier: MIT */
/* Generation-bound USB Audio endpoint request and completion records. */
#ifndef RIN_AUDIO_USB_ENDPOINT_ABI_H
#define RIN_AUDIO_USB_ENDPOINT_ABI_H

#include <stdint.h>

#define RIN_AUDIO_USB_ENDPOINT_VERSION UINT32_C(1)
#define RIN_AUDIO_USB_ENDPOINT_MAX_BYTES UINT32_C(3072)

#define RIN_AUDIO_USB_ENDPOINT_SUBMIT UINT32_C(12)
#define RIN_AUDIO_USB_ENDPOINT_POLL UINT32_C(13)
#define RIN_AUDIO_USB_ENDPOINT_CANCEL UINT32_C(14)
#define RIN_AUDIO_USB_ENDPOINT_DETACH UINT32_C(15)
#define RIN_AUDIO_USB_ENDPOINT_POSITION UINT32_C(16)

#define RIN_AUDIO_USB_ENDPOINT_PLAYBACK UINT32_C(1)
#define RIN_AUDIO_USB_ENDPOINT_CAPTURE UINT32_C(2)
#define RIN_AUDIO_USB_ENDPOINT_DIRECTION_MASK \
    (RIN_AUDIO_USB_ENDPOINT_PLAYBACK | RIN_AUDIO_USB_ENDPOINT_CAPTURE)

#define RIN_AUDIO_USB_ENDPOINT_COMPLETION_NONE UINT32_C(0)
#define RIN_AUDIO_USB_ENDPOINT_COMPLETION_SUCCESS UINT32_C(1)
#define RIN_AUDIO_USB_ENDPOINT_COMPLETION_CANCELLED UINT32_C(2)
#define RIN_AUDIO_USB_ENDPOINT_COMPLETION_DEVICE_ERROR UINT32_C(3)

typedef struct RinAudioUsbEndpointTokenV1 {
    uint32_t struct_size;
    uint32_t version;
    uint64_t device_id;
    uint32_t port_generation;
    uint32_t profile_index;
    uint32_t protocol;
    uint32_t direction;
    uint64_t reserved[2];
} RinAudioUsbEndpointTokenV1;

typedef struct RinAudioUsbEndpointTransferResultV1 {
    uint32_t struct_size;
    uint32_t version;
    uint64_t submission_id;
    uint32_t completion;
    uint32_t transferred_bytes;
    uint64_t position_frames;
    uint64_t reserved[2];
} RinAudioUsbEndpointTransferResultV1;

typedef struct RinAudioUsbEndpointSubmitV1 {
    uint32_t struct_size;
    uint32_t version;
    RinAudioUsbEndpointTokenV1 token;
    uint64_t buffer_address;
    uint32_t buffer_bytes;
    uint32_t reserved0;
    uint64_t result_address;
    uint64_t reserved[1];
} RinAudioUsbEndpointSubmitV1;

typedef struct RinAudioUsbEndpointPollV1 {
    uint32_t struct_size;
    uint32_t version;
    RinAudioUsbEndpointTokenV1 token;
    uint64_t submission_id;
    uint64_t buffer_address;
    uint32_t buffer_bytes;
    uint32_t reserved0;
    uint64_t result_address;
    uint64_t reserved[1];
} RinAudioUsbEndpointPollV1;

typedef struct RinAudioUsbEndpointCancelV1 {
    uint32_t struct_size;
    uint32_t version;
    RinAudioUsbEndpointTokenV1 token;
    uint64_t submission_id;
    uint64_t reserved[2];
} RinAudioUsbEndpointCancelV1;

typedef struct RinAudioUsbEndpointDetachV1 {
    uint32_t struct_size;
    uint32_t version;
    RinAudioUsbEndpointTokenV1 token;
    uint64_t reserved[2];
} RinAudioUsbEndpointDetachV1;

typedef struct RinAudioUsbEndpointPositionV1 {
    uint32_t struct_size;
    uint32_t version;
    RinAudioUsbEndpointTokenV1 token;
    uint64_t position_frames;
    uint64_t reserved[2];
} RinAudioUsbEndpointPositionV1;

#if defined(__cplusplus)
static_assert(sizeof(RinAudioUsbEndpointTokenV1) == 48u,
              "USB Audio endpoint token ABI drift");
static_assert(sizeof(RinAudioUsbEndpointTransferResultV1) == 48u,
              "USB Audio endpoint result ABI drift");
static_assert(sizeof(RinAudioUsbEndpointSubmitV1) == 88u,
              "USB Audio endpoint submit ABI drift");
static_assert(sizeof(RinAudioUsbEndpointPollV1) == 96u,
              "USB Audio endpoint poll ABI drift");
static_assert(sizeof(RinAudioUsbEndpointCancelV1) == 80u,
              "USB Audio endpoint cancel ABI drift");
static_assert(sizeof(RinAudioUsbEndpointDetachV1) == 72u,
              "USB Audio endpoint detach ABI drift");
static_assert(sizeof(RinAudioUsbEndpointPositionV1) == 80u,
              "USB Audio endpoint position ABI drift");
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(RinAudioUsbEndpointTokenV1) == 48u,
               "USB Audio endpoint token ABI drift");
_Static_assert(sizeof(RinAudioUsbEndpointTransferResultV1) == 48u,
               "USB Audio endpoint result ABI drift");
_Static_assert(sizeof(RinAudioUsbEndpointSubmitV1) == 88u,
               "USB Audio endpoint submit ABI drift");
_Static_assert(sizeof(RinAudioUsbEndpointPollV1) == 96u,
               "USB Audio endpoint poll ABI drift");
_Static_assert(sizeof(RinAudioUsbEndpointCancelV1) == 80u,
               "USB Audio endpoint cancel ABI drift");
_Static_assert(sizeof(RinAudioUsbEndpointDetachV1) == 72u,
               "USB Audio endpoint detach ABI drift");
_Static_assert(sizeof(RinAudioUsbEndpointPositionV1) == 80u,
               "USB Audio endpoint position ABI drift");
#endif

#endif /* RIN_AUDIO_USB_ENDPOINT_ABI_H */
