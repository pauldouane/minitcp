#ifndef MINITCP_MINITCP_H
#define MINITCP_MINITCP_H
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint16_t src_port;
    uint16_t dst_port;
} minitcp_header_t;

int parse_minitcp(const uint8_t *buf, size_t n, minitcp_header_t *out);
int serialize_minitcp(const minitcp_header_t *header, uint8_t *buf, size_t n);

#endif
