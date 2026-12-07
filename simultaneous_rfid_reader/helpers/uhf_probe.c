#include "uhf_probe.h"

static const uint32_t probe_rates[] = {9600, 115200, 19200, 384000};
#define PROBE_RATE_COUNT (sizeof(probe_rates) / sizeof(probe_rates[0]))

size_t uhf_probe_rate_count(void) {
    return PROBE_RATE_COUNT;
}

uint32_t uhf_probe_rate_at(size_t pass, size_t index) {
    (void)pass;
    return probe_rates[index % PROBE_RATE_COUNT];
}
