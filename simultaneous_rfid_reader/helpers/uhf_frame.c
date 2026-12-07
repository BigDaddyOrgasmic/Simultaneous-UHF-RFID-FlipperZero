#include "uhf_frame.h"

bool uhf_frame_payload(
    const uint8_t* frame,
    size_t length,
    const uint8_t** payload,
    size_t* payload_length) {
    if(frame == NULL || length < UHF_FRAME_MIN) return false;
    if(frame[0] != UHF_FRAME_START || frame[length - 1] != UHF_FRAME_END) return false;
    if(frame[1] != 0x01) return false; // responses only
    size_t declared = ((size_t)frame[3] << 8) | frame[4];
    if(UHF_FRAME_HDR + declared + 2 > length) return false; // payload + checksum + end
    if(payload) *payload = frame + UHF_FRAME_HDR;
    if(payload_length) *payload_length = declared;
    return true;
}
