#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define UHF_FRAME_START 0xBB
#define UHF_FRAME_END   0x7E
#define UHF_FRAME_HDR   5 // start, type, command, length hi, length lo
#define UHF_FRAME_MIN   7 // header, checksum, end

/* RF power is hundredths of dBm on the wire: 12 dBm is 1200. */
#define M100_POWER_RAW(dbm) ((uint16_t)(dbm) * 100u)

_Static_assert(M100_POWER_RAW(20) == 2000u, "power scale must be hundredths of dBm");

/* Validate a complete M100 response frame and expose its payload.
 * False on short, mis-framed, truncated or non-response frames. */
bool uhf_frame_payload(
    const uint8_t* frame,
    size_t length,
    const uint8_t** payload,
    size_t* payload_length);
