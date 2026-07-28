#ifndef MINITCP_UTUN_H
#define MINITCP_UTUN_H

#include <stddef.h>

int utun_open(char *ifname, size_t ifname_size);

#endif
