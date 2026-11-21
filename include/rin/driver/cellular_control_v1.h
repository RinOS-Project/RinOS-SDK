/* SPDX-License-Identifier: MIT */
/* Pointer-free cellular modem control records shared by network services and drivers. */
#ifndef RIN_DRIVER_CELLULAR_CONTROL_V1_H
#define RIN_DRIVER_CELLULAR_CONTROL_V1_H

#include <stdint.h>

#define RIN_NETWORK_MBIM_CONTROL_VERSION UINT32_C(1)
#define RIN_NETWORK_MBIM_APN_MAX UINT32_C(100)
#define RIN_NETWORK_MBIM_CREDENTIAL_MAX UINT32_C(64)
#define RIN_NETWORK_MBIM_SIM_PIN_MAX UINT32_C(10)
#define RIN_NETWORK_MBIM_ADDRESS_MAX UINT32_C(4)

#define RIN_NETWORK_MBIM_OPERATION_CONNECT UINT32_C(1)
#define RIN_NETWORK_MBIM_OPERATION_DISCONNECT UINT32_C(2)
#define RIN_NETWORK_MBIM_OPERATION_QUERY UINT32_C(3)

#define RIN_NETWORK_MBIM_IP_IPV4 UINT32_C(1)
#define RIN_NETWORK_MBIM_IP_IPV6 UINT32_C(2)
#define RIN_NETWORK_MBIM_IP_IPV4V6 UINT32_C(3)

#define RIN_NETWORK_MBIM_AUTH_NONE UINT32_C(0)
#define RIN_NETWORK_MBIM_AUTH_PAP UINT32_C(1)
#define RIN_NETWORK_MBIM_AUTH_CHAP UINT32_C(2)
#define RIN_NETWORK_MBIM_AUTH_MSCHAP UINT32_C(3)

#define RIN_NETWORK_MBIM_RESULT_CONNECTED UINT32_C(0x01)
#define RIN_NETWORK_MBIM_RESULT_IPV4 UINT32_C(0x02)
#define RIN_NETWORK_MBIM_RESULT_IPV6 UINT32_C(0x04)
#define RIN_NETWORK_MBIM_RESULT_KNOWN_FLAGS \
    (RIN_NETWORK_MBIM_RESULT_CONNECTED | RIN_NETWORK_MBIM_RESULT_IPV4 | \
     RIN_NETWORK_MBIM_RESULT_IPV6)

#define RIN_NETWORK_MBIM_IP_AVAILABLE_ADDRESS UINT32_C(0x01)
#define RIN_NETWORK_MBIM_IP_AVAILABLE_GATEWAY UINT32_C(0x02)
#define RIN_NETWORK_MBIM_IP_AVAILABLE_DNS UINT32_C(0x04)
#define RIN_NETWORK_MBIM_IP_AVAILABLE_MTU UINT32_C(0x08)
#define RIN_NETWORK_MBIM_IP_AVAILABLE_KNOWN_FLAGS \
    (RIN_NETWORK_MBIM_IP_AVAILABLE_ADDRESS | \
     RIN_NETWORK_MBIM_IP_AVAILABLE_GATEWAY | \
     RIN_NETWORK_MBIM_IP_AVAILABLE_DNS | RIN_NETWORK_MBIM_IP_AVAILABLE_MTU)

#pragma pack(push, 1)

typedef struct RinNetworkMbimControlRequestV1 {
    uint32_t version;
    uint32_t struct_size;
    uint32_t operation;
    uint32_t ip_type;
    uint32_t auth_protocol;
    char apn[RIN_NETWORK_MBIM_APN_MAX];
    char username[RIN_NETWORK_MBIM_CREDENTIAL_MAX];
    char password[RIN_NETWORK_MBIM_CREDENTIAL_MAX];
    char sim_pin[RIN_NETWORK_MBIM_SIM_PIN_MAX];
    uint8_t reserved[4];
} RinNetworkMbimControlRequestV1;

typedef struct RinNetworkMbimIPv4AddressV1 {
    uint8_t address[4];
    uint8_t prefix_length;
    uint8_t reserved[3];
} RinNetworkMbimIPv4AddressV1;

typedef struct RinNetworkMbimIPv6AddressV1 {
    uint8_t address[16];
    uint8_t prefix_length;
    uint8_t reserved[7];
} RinNetworkMbimIPv6AddressV1;

typedef struct RinNetworkMbimControlResultV1 {
    uint32_t version;
    uint32_t struct_size;
    uint32_t operation;
    uint32_t flags;
    uint32_t ipv4_address_count;
    uint32_t ipv6_address_count;
    uint32_t ipv4_dns_count;
    uint32_t ipv6_dns_count;
    uint32_t ipv4_available;
    uint32_t ipv6_available;
    uint32_t ipv4_mtu;
    uint32_t ipv6_mtu;
    uint8_t ipv4_gateway[4];
    uint8_t ipv6_gateway[16];
    uint32_t reserved;
    RinNetworkMbimIPv4AddressV1 ipv4_addresses[
        RIN_NETWORK_MBIM_ADDRESS_MAX];
    RinNetworkMbimIPv6AddressV1 ipv6_addresses[
        RIN_NETWORK_MBIM_ADDRESS_MAX];
    uint8_t ipv4_dns[RIN_NETWORK_MBIM_ADDRESS_MAX][4];
    uint8_t ipv6_dns[RIN_NETWORK_MBIM_ADDRESS_MAX][16];
    uint64_t reserved1;
} RinNetworkMbimControlResultV1;

typedef struct RinNetworkMbimControlIoctlV1 {
    RinNetworkMbimControlRequestV1 request;
    RinNetworkMbimControlResultV1 result;
} RinNetworkMbimControlIoctlV1;

#pragma pack(pop)

#if defined(__cplusplus)
static_assert(sizeof(RinNetworkMbimControlRequestV1) == 262u,
              "cellular control request ABI drift");
static_assert(sizeof(RinNetworkMbimIPv4AddressV1) == 8u,
              "cellular IPv4 address ABI drift");
static_assert(sizeof(RinNetworkMbimIPv6AddressV1) == 24u,
              "cellular IPv6 address ABI drift");
static_assert(sizeof(RinNetworkMbimControlResultV1) == 288u,
              "cellular control result ABI drift");
static_assert(sizeof(RinNetworkMbimControlIoctlV1) == 550u,
              "cellular control ioctl ABI drift");
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(RinNetworkMbimControlRequestV1) == 262u,
               "cellular control request ABI drift");
_Static_assert(sizeof(RinNetworkMbimIPv4AddressV1) == 8u,
               "cellular IPv4 address ABI drift");
_Static_assert(sizeof(RinNetworkMbimIPv6AddressV1) == 24u,
               "cellular IPv6 address ABI drift");
_Static_assert(sizeof(RinNetworkMbimControlResultV1) == 288u,
               "cellular control result ABI drift");
_Static_assert(sizeof(RinNetworkMbimControlIoctlV1) == 550u,
               "cellular control ioctl ABI drift");
#endif

#endif /* RIN_DRIVER_CELLULAR_CONTROL_V1_H */
