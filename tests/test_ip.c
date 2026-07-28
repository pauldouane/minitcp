#include <assert.h>
#include <stddef.h>
#include "../src/ip.h"

int main(void) {
    // test 1 : buf NULL
    ip_header_t out;
    int result = parse_ip(NULL, 0, &out);
    assert(result == -1);

    // test 2 : n > 24
    ip_header_t out2;
    const uint8_t buf2[10] = {0};
    int result2 = parse_ip(buf2, 10, &out2);
    assert(result2 == -1);

    // test 3 : out == NULL
    uint8_t buf3[24] = {0};
    buf3[4] = 0x45;
    int result3 = parse_ip(buf3, 24, NULL);
    assert(result3 == -1);

    // test 4 : IHL
    ip_header_t out4;
    uint8_t buf4[24] = {0};
    buf4[4] = 0x22;
    int result4 = parse_ip(buf4, 24, &out4);
    assert(result4 == -1);
    return 0;
}
