#include "ip.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <arpa/inet.h>

int parse_ip(const uint8_t *buf, size_t n, ip_header_t *out) {
    if (buf == NULL) return -1;
    if (n < 20 + 4) return -1;

    uint8_t ihl = buf[4] & 0x0F;
    if (ihl < 5 || ihl > 15) return -1;

    if (out == NULL) return -1;

    out->header_len = ihl * 4;

    uint16_t total_length;
    memcpy(&total_length, &buf[4 + 2], sizeof(uint16_t));
    out->total_length = ntohs(total_length);

    if (out->total_length > n - 4) return -1;

    out->protocol = buf[4 + 9];

    uint32_t src_addr;
    memcpy(&src_addr, &buf[4 + 12], sizeof(uint32_t));
    out->src_addr = ntohl(src_addr);

    uint32_t dst_addr;
    memcpy(&dst_addr, &buf[4 + 16], sizeof(uint32_t));
    out->dst_addr = ntohl(dst_addr);

    return 0;
}
