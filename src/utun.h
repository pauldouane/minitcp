#ifndef MINITCP_UTUN_H
#define MINITCP_UTUN_H

#include <stddef.h>
#include <stdint.h>

int utun_open(char *ifname, size_t ifname_size, uint32_t sc_unit);

#endif
