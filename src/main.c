#include "utun.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    char ifname[16];
    size_t ifname_size = sizeof(ifname);
    int fd = utun_open(ifname, ifname_size);
    if (fd == -1) {
        printf("There is a probleme with création of utun interface.");
        return -1;
    };
    printf("%s\n", ifname);
    uint8_t buf[65539];
    while (1) {
        ssize_t n = read(fd, buf, sizeof(buf));
        printf("Received %zd bytes\n", n);
        if (n == -1) break;
        for (ssize_t i = 0; i < n; i++) {
            printf("%02x ", buf[i]);
        }
        printf("\n");
        fflush(stdout);
    }
    close(fd);
    return 0;
}
