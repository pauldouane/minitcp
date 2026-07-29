#include "utun.h"
#include <stddef.h>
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
    printf("Press Enter to close...\n");
    getchar();
    close(fd);
    return 0;
}
