#ifndef MINITCP_CHECKSUM_H
#define MINITCP_CHECKSUM_H

#include <stdint.h>

uint16_t generate_checksum(uint8_t *buf);

#endif
