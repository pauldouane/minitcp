#ifndef MINITCP_IP_H
#define MINITCP_IP_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t header_len;
    uint16_t total_length;
    uint8_t protocol;
    uint32_t src_addr;
    uint32_t dst_addr;
} ip_header_t;

int parse_ip(const uint8_t *buf, size_t n, ip_header_t *out);
int serialize_ip(const ip_header_t *ip, uint8_t *buf, size_t n);

#endif
