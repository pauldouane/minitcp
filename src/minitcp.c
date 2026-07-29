#include "minitcp.h"
#include <arpa/inet.h>
#include <stdint.h>
#include <string.h>

int parse_minitcp(const uint8_t *buf, size_t n, minitcp_header_t *out) {
    if (buf == NULL || out == NULL) return -1;
    if (n < 4) return -1;

    uint16_t src_port;
    memcpy(&src_port, &buf[0], sizeof(uint16_t));
    out->src_port = ntohs(src_port);

    uint16_t dst_port;
    memcpy(&dst_port, &buf[0 + 2], sizeof(uint16_t));
    out->dst_port = ntohs(dst_port);

    return 0;
}

int serialize_minitcp(const minitcp_header_t *header, uint8_t *buf, size_t n) {
    if (header == NULL || buf == NULL) return -1;
    if (n < 4) return -1;

    uint16_t src_port = htons(header->src_port);
    memcpy(&buf[0], &src_port, sizeof(uint16_t));

    uint16_t dst_port = htons(header->dst_port);
    memcpy(&buf[2], &dst_port, sizeof(uint16_t));

    return 0;
}
