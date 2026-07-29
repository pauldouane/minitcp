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
    out->src_addr = src_addr;

    uint32_t dst_addr;
    memcpy(&dst_addr, &buf[4 + 16], sizeof(uint32_t));
    out->dst_addr = dst_addr;

    return 0;
}

int serialize_ip(const ip_header_t *ip, uint8_t *buf, size_t n) {
    if (ip == NULL || buf == NULL) return -1;
    if (n < 20) return -1;

    buf[0] = 0x45; // Version / IHL -> 8 bits
    buf[1] = 0x00; // Type Of Service

    uint16_t total_length = htons(ip->total_length);
    memcpy(&buf[2], &total_length, sizeof(uint16_t)); // Total Length
    memset(&buf[4], 0, sizeof(uint16_t)); // Identification
    memset(&buf[6], 0, sizeof(uint16_t)); // Flag + Fragment Offset

    buf[8] = 0x40; // TTL
    buf[9] = ip->protocol; // Protocol

    memset(&buf[10], 0, sizeof(uint16_t)); // Header Checksum

    memcpy(&buf[12], &ip->src_addr, sizeof(uint32_t)); // IP Source

    memcpy(&buf[16], &ip->dst_addr, sizeof(uint32_t)); // IP Destination
    return 0;
}
