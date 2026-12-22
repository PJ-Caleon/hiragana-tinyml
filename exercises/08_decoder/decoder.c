/* EXERCISE 08_decoder — implementation.
 * Contract: decoder.h. Lessons and hints: README.md in this folder. */
#include "decoder.h"

static const uint16_t codepoints[NN_CLASSES] = {
    0x3042, 0x3044, 0x3046, 0x3048, 0x304A, 0x304B, 0x304D, 0x304F, 0x3051, 0x3053, 0x3055, 0x3057, 0x3059, 0x305B, 0x305D, 0x305F, 0x3061, 0x3064, 0x3066, 0x3068, 0x306A, 0x306B, 0x306C, 0x306D, 0x306E, 0x306F, 0x3072, 0x3075, 0x3078, 0x307B, 0x307E, 0x307F, 0x3080, 0x3081, 0x3082, 0x3084, 0x3086, 0x3088, 0x3089, 0x308A, 0x308B, 0x308C, 0x308D, 0x308F, 0x3092, 0x3093};

static const char *const names[NN_CLASSES] = {
    "a", "i", "u", "e", "o", "ka", "ki", "ku", "ke", "ko", "sa", "shi", "su", "se", "so", "ta", "chi", "tsu", "te", "to", "na", "ni", "nu", "ne", "no", "ha", "hi", "fu", "he", "ho", "ma", "mi", "mu", "me", "mo", "ya", "yu", "yo", "ra", "ri", "ru", "re", "ro", "wa", "wo", "n"};

status_t decode_codepoint(size_t class_id, uint16_t *codepoint) {
    if (!codepoint) return ST_ERR_ARG;
    if (class_id >= NN_CLASSES) return ST_ERR_RANGE;
    *codepoint = codepoints[class_id];
    return ST_OK;
}

status_t decode_romaji(size_t class_id, const char **romaji) {
    if (!romaji) return ST_ERR_ARG;
    if (class_id >= NN_CLASSES) return ST_ERR_RANGE;
    *romaji = names[class_id];
    return ST_OK;
}

status_t decode_format(const prediction_t *p, char *buf, size_t cap) {
    if (!p || !buf) return ST_ERR_ARG;
    const char *name;
    status_t s = decode_romaji(p->class_id, &name);
    if (s != ST_OK) return s;

    char tmp[16];
    size_t n = 0;
    unsigned pct = p->confidence_pct;
    if (!p->confident) { tmp[n++] = '?'; tmp[n++] = ' '; }
    while (*name) tmp[n++] = *name++;
    tmp[n++] = ' ';
    if (pct >= 100) tmp[n++] = (char)('0' + pct / 100);
    if (pct >= 10) tmp[n++] = (char)('0' + pct / 10 % 10);
    tmp[n++] = (char)('0' + pct % 10);
    tmp[n++] = '%';
    tmp[n++] = '\0';

    if (n > cap) return ST_ERR_OVERFLOW;
    for (size_t i = 0; i < n; i++) buf[i] = tmp[i];
    return ST_OK;
}

status_t decode_result_packet(const prediction_t *p, uint32_t infer_us,
                              uint8_t seq, packet_t *out) {
    if (!p || !out) return ST_ERR_ARG;
    uint16_t cp;
    const char *name;
    status_t s = decode_codepoint(p->class_id, &cp);
    if (s == ST_OK) s = decode_romaji(p->class_id, &name);
    if (s != ST_OK) return s;

    *out = (packet_t){.type = PKT_RESULT, .seq = seq, .len = 13};
    uint8_t *d = out->payload;
    d[0] = p->class_id;
    d[1] = p->confidence_pct;
    d[2] = p->confident ? 1 : 0;
    d[3] = (uint8_t)cp;
    d[4] = (uint8_t)(cp >> 8);
    for (int i = 0; i < 4 && name[i]; i++) d[5 + i] = (uint8_t)name[i];
    for (int i = 0; i < 4; i++) d[9 + i] = (uint8_t)(infer_us >> (8 * i));
    return ST_OK;
}
