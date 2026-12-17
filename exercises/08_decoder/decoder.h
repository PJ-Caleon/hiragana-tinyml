#ifndef DECODER_H
#define DECODER_H
#include "inference.h"
#include "protocol.h"
/* Class order is gojuon: a i u e o ka ... wa wo n (training/configs/classes.json) */
status_t decode_codepoint(size_t class_id, uint16_t *codepoint);
status_t decode_romaji(size_t class_id, const char **romaji);
/* NO snprintf/printf: in newlib they link malloc. Format by hand.
 * "ka 93%" if confident, else "? ka 41%". ST_ERR_OVERFLOW if cap too small. */
status_t decode_format(const prediction_t *p, char *buf, size_t cap);
/* PKT_RESULT, len 13: class, pct, confident(0/1), codepoint LE16,
 * romaji[4] (NUL padded), inference_us LE32 */
status_t decode_result_packet(const prediction_t *p, uint32_t infer_us,
                              uint8_t seq, packet_t *out);
#endif
