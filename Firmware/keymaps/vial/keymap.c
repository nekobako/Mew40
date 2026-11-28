// Reports the active layers, modifiers and pressed keys over the HID console interface (usage page 0xff31,
// usage 0x74), which is separate from Vial's Raw HID interface. A report is sent whenever something changes and
// repeated every second, as one line of text:
//
//   vial-overlay/v1/<base64 of the payload>
//
// Payload: 4 bytes of active layer bits (little endian, default layers included), 1 byte of QMK modifier bits
// (one-shot included), then matrix bits in row-major order, least significant bit first.

#include <string.h>
#include "quantum.h"
#include "print.h"

#define PREFIX "vial-overlay/v1/"
#define REPORT_INTERVAL_MS 1000
#define PAYLOAD_BYTES (5 + (MATRIX_ROWS * MATRIX_COLS + 7) / 8)

void housekeeping_task_user(void) {
    static const char base64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    static uint8_t    reported[PAYLOAD_BYTES];
    static uint32_t   reported_at;

    uint8_t payload[PAYLOAD_BYTES] = {0};
    const uint32_t layers = layer_state | default_layer_state;
    for (size_t i = 0; i < 4; i++) {
        payload[i] = layers >> (8 * i);
    }
    payload[4] = get_mods() | get_oneshot_mods();
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        const matrix_row_t matrix_row = matrix_get_row(row);
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            const size_t bit = (size_t)row * MATRIX_COLS + col;
            payload[5 + bit / 8] |= ((matrix_row >> col) & 1) << (bit % 8);
        }
    }

    if (memcmp(payload, reported, PAYLOAD_BYTES) == 0 && timer_elapsed32(reported_at) < REPORT_INTERVAL_MS) {
        return;
    }
    memcpy(reported, payload, PAYLOAD_BYTES);
    reported_at = timer_read32();

    char  encoded[(PAYLOAD_BYTES + 2) / 3 * 4 + 1];
    char *out = encoded;
    for (size_t i = 0; i < PAYLOAD_BYTES; i += 3) {
        const size_t   remaining = PAYLOAD_BYTES - i;
        const uint32_t group     = (uint32_t)payload[i] << 16 | (remaining > 1 ? (uint32_t)payload[i + 1] << 8 : 0) | (remaining > 2 ? payload[i + 2] : 0);
        *out++                   = base64[group >> 18 & 63];
        *out++                   = base64[group >> 12 & 63];
        *out++                   = remaining > 1 ? base64[group >> 6 & 63] : '=';
        *out++                   = remaining > 2 ? base64[group & 63] : '=';
    }
    *out = '\0';
    uprintf("%s%s\n", PREFIX, encoded);
}
