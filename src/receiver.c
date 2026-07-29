#include "ip.h"
#include "minitcp.h"
#include "utun.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <string.h>

int main(void)
{
    char ifname[16];
    size_t ifname_size = sizeof(ifname);
    int fd = utun_open(ifname, ifname_size);
    if (fd == -1) {
        printf("There is a probleme with creation of utun interface.");
        return -1;
    };
    printf("%s\n", ifname);
    printf("Assign IP then press Enter...\n");
    getchar();

    uint8_t buf[65539];
    ip_header_t ip;
    minitcp_header_t minitcp;
    while (1) {
        ssize_t n = read(fd, buf, sizeof(buf));
        if (n == -1) break;
        if (parse_ip(buf, n, &ip) == -1) {
            perror("Error: Parsing Header IP");
            return -1;
        }

        if (ip.protocol == 253) {
            if (parse_minitcp(buf + 4 + ip.header_len, n - 4 - ip.header_len, &minitcp) == -1) {
                perror("Error: Parsing Header MiniTCP");
                return -1;
            }
        }

        printf("Header Length: %d\n", ip.header_len);
        printf("Protocol: %d\n", ip.protocol);
        printf("Total Length: %d\n", ip.total_length);
        struct in_addr src_addr;
        src_addr.s_addr = ip.src_addr;
        printf("Source Address: %s\n", inet_ntoa(src_addr));
        struct in_addr dst_addr;
        dst_addr.s_addr = ip.dst_addr;
        printf("Destination Address: %s\n", inet_ntoa(dst_addr));
    }
    close(fd);
    return 0;
}
