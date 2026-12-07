#pragma once
#include <stddef.h>
#include <stdint.h>

/* The module needs up to 100 ms after power-on before it parses frames. */
#define UHF_PROBE_SETTLE_MS 1000

/* Two full passes give a late-booting module a second chance. */
#define UHF_PROBE_PASSES 3

size_t uhf_probe_rate_count(void);
uint32_t uhf_probe_rate_at(size_t pass, size_t index);
