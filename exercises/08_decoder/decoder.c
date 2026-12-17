/* EXERCISE 08_decoder — write your code here.
 * Contract: decoder.h. Lessons and hints: README.md in this folder. */
#include "decoder.h"

status_t decode_codepoint(size_t class_id, uint16_t *codepoint) {
    /* TODO: implement decode_codepoint (see decoder.h) */
    (void)class_id; (void)codepoint;
    return ST_TODO;
}

status_t decode_romaji(size_t class_id, const char **romaji) {
    /* TODO: implement decode_romaji (see decoder.h) */
    (void)class_id; (void)romaji;
    return ST_TODO;
}

status_t decode_format(const prediction_t *p, char *buf, size_t cap) {
    /* TODO: implement decode_format (see decoder.h) */
    (void)p; (void)buf; (void)cap;
    return ST_TODO;
}

status_t decode_result_packet(const prediction_t *p, uint32_t infer_us,
                              uint8_t seq, packet_t *out) {
    /* TODO: implement decode_result_packet (see decoder.h) */
    (void)p; (void)infer_us; (void)seq; (void)out;
    return ST_TODO;
}
