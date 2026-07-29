#include "ip.h"
#include "minitcp.h"
#include "utun.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <string.h>

int main(void) {
    char ifname[16];
    size_t ifname_size = sizeof(ifname);
    int fd = utun_open(ifname, ifname_size);

    if (fd == -1) {
        perror("Error: Creation of utun interface");
        return -1;
    }

    printf("%s\n", ifname);
    printf("Assign IP then press Enter...\n");
    getchar();

    uint8_t out_buf[65539];

    ip_header_t out_ip;
    out_ip.total_length = 24;
    out_ip.protocol = 253;
    out_ip.src_addr = inet_addr("10.0.0.2");
    out_ip.dst_addr = inet_addr("10.0.0.1");

    minitcp_header_t out_minitcp;
    out_minitcp.src_port = 1234;
    out_minitcp.dst_port = 5678;

    uint32_t family = AF_INET;
    memcpy(out_buf, &family, sizeof(uint32_t));

    serialize_ip(&out_ip, out_buf + 4, sizeof(out_buf));
    serialize_minitcp(&out_minitcp, out_buf + 4 + 20, sizeof(out_buf) - 4 - 20);

    for (int i = 0; i < 4; i++) {
        printf("%d\n", out_buf[i]);
    }

    if (write(fd, out_buf, 28) == -1) {
        perror("Error: write");
        close(fd);
        return -1;
    }
    printf("Sent. Press Enter to close...\n");
    getchar();
    close(fd);
    return 0;
}
