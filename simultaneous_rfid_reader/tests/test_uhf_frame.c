#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "../helpers/uhf_frame.h"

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
    const uint8_t* payload = NULL;
    size_t payload_len = 99;

    /* minimal response, zero-length payload */
    const uint8_t empty[] = {0xBB, 0x01, 0x03, 0x00, 0x00, 0x04, 0x7E};
    CHECK(uhf_frame_payload(empty, sizeof empty, &payload, &payload_len));
    CHECK(payload_len == 0);
    CHECK(payload == &empty[5]);

    /* valid four byte payload */
    const uint8_t four[] = {0xBB, 0x01, 0x03, 0x00, 0x04, 'M', '1', '0', '0', 0x38, 0x7E};
    CHECK(uhf_frame_payload(four, sizeof four, &payload, &payload_len));
    CHECK(payload_len == 4);
    CHECK(memcmp(payload, "M100", 4) == 0);

    /* too short */
    const uint8_t tiny[] = {0xBB, 0x01, 0x03, 0x00};
    CHECK(!uhf_frame_payload(tiny, sizeof tiny, &payload, &payload_len));

    /* no end byte */
    const uint8_t no_end[] = {0xBB, 0x01, 0x03, 0x00, 0x01, 0x00, 0x00};
    CHECK(!uhf_frame_payload(no_end, sizeof no_end, &payload, &payload_len));

    /* declared length wider than the frame */
    const uint8_t short_payload[] = {0xBB, 0x01, 0x03, 0x00, 0x09, 'a', 'b', 0x00, 0x7E};
    CHECK(!uhf_frame_payload(short_payload, sizeof short_payload, &payload, &payload_len));

    /* request frame, not a response */
    const uint8_t request[] = {0xBB, 0x00, 0x22, 0x00, 0x00, 0x22, 0x7E};
    CHECK(!uhf_frame_payload(request, sizeof request, &payload, &payload_len));

    /* NULL frame */
    CHECK(!uhf_frame_payload(NULL, 7, &payload, &payload_len));

    /* NULL outputs are optional */
    CHECK(uhf_frame_payload(four, sizeof four, NULL, NULL));

    /* power scale */
    CHECK(M100_POWER_RAW(12) == 1200);
    CHECK(M100_POWER_RAW(20) == 2000);

    printf("%d checks passed\n", checks);
    return 0;
}
