#include <stdint.h>
#include <stdio.h>
#include "../helpers/uhf_probe.h"

/* ufbt compiles this file into the fap too; keep its main off the ARM link. */
#ifndef __arm__
static int checks;

#define CHECK(cond)                                                \
    do {                                                           \
        checks++;                                                  \
        if(!(cond)) {                                              \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            return 1;                                              \
        }                                                          \
    } while(0)

int main(void) {
    const uint32_t expected[] = {9600, 115200, 19200, 384000};
    CHECK(uhf_probe_rate_count() == 4);
    CHECK(UHF_PROBE_PASSES >= 2);
    CHECK(UHF_PROBE_SETTLE_MS >= 800);
    CHECK(UHF_PROBE_TIMEOUT_MS >= 3000);
    CHECK(UHF_RESPONSE_TIMEOUT_MS >= 100);
    for(size_t i = 0; i < uhf_probe_rate_count(); i++) {
        CHECK(uhf_probe_rate_at(0, i) == expected[i]);
        CHECK(uhf_probe_rate_at(1, i) == expected[i]);
    }
    /* the schedule wraps rather than running off the table */
    CHECK(uhf_probe_rate_at(0, uhf_probe_rate_count()) == expected[0]);
    printf("%d checks passed\n", checks);
    return 0;
}
#endif
