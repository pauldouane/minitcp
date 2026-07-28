#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include "../src/minitcp.h"

int main(void) {
    // test 1 : buf NULL
    minitcp_header_t out;
    int result = parse_minitcp(NULL, 0, &out);
    assert(result == -1);

    // test 2 : out NULL
    uint8_t buf2[4] = {0};
    int result2 = parse_minitcp(buf2, 4, NULL);
    assert(result2 == -1);

    // test 3 : n < 4
    const uint8_t buf3[1] = {0};
    minitcp_header_t out3;
    int result3 = parse_minitcp(buf3, 1, &out3);
    assert(result3 == -1);

    // test 4 : extraction port
    uint8_t buf4[4] = {0x1F, 0x90, 0x23, 0x82};
    minitcp_header_t out4;
    int result4 = parse_minitcp(buf4, 4, &out4);
    assert(result4 == 0 && out4.src_port == 0x1F90 && out4.dst_port == 0x2382);
    return 0;
}
