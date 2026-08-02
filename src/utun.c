#include "utun.h"
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/sys_domain.h>
#include <sys/kern_control.h>
#include <net/if_utun.h>
#include <sys/ioctl.h>
#include <unistd.h>

int utun_open(char *ifname, size_t ifname_size, uint32_t sc_unit) {
    struct ctl_info ctl;
    struct sockaddr_ctl sc;
    int fd = -1;

    memset(&ctl, 0, sizeof(ctl));
    strncpy(ctl.ctl_name, UTUN_CONTROL_NAME, sizeof(ctl.ctl_name) - 1);
    fd = socket(PF_SYSTEM, SOCK_DGRAM, SYSPROTO_CONTROL);

    if (fd == -1) return -1;

    if (ioctl(fd, CTLIOCGINFO, &ctl) == -1) {
        close(fd);
        return -1;
    }

    sc.sc_family = AF_SYSTEM;
    sc.sc_len = sizeof(sc);
    sc.ss_sysaddr = AF_SYS_CONTROL;
    sc.sc_id = ctl.ctl_id;
    sc.sc_unit = sc_unit;

    if (connect(fd, (struct sockaddr *)&sc, sizeof(sc)) == -1) {
        perror("Error: ");
        close(fd);
        return -1;
    }

    socklen_t len = (socklen_t)ifname_size;
    if (getsockopt(fd, SYSPROTO_CONTROL, UTUN_OPT_IFNAME, ifname, &len) == -1) {
        close(fd);
        return -1;
    }

    return fd;
}
