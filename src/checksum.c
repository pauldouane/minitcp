#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

uint16_t generate_checksum(uint8_t *buf) {
    uint32_t checksum_temp = 0;
    for (size_t i = 0; i < 20; i += 2) {
        checksum_temp += (uint32_t)((buf[i] << 8) | buf[i+1]);
    }
    while (checksum_temp > 0xFFFF) {
        checksum_temp = (checksum_temp >> 16) + (checksum_temp & 0xFFFF);
    }
    return (uint16_t)~checksum_temp;
}
