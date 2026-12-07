#pragma once
#include <stddef.h>
#include <stdint.h>

/* The module needs up to 100 ms after power-on before it parses frames. */
#define UHF_PROBE_SETTLE_MS 1000

/* Keep probing past the boot settle until this budget is spent. */
#define UHF_PROBE_TIMEOUT_MS 6000
#define UHF_RESPONSE_TIMEOUT_MS 200
#define UHF_PROBE_PASSES 3

size_t uhf_probe_rate_count(void);
uint32_t uhf_probe_rate_at(size_t pass, size_t index);
