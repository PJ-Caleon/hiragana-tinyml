/* EXERCISE 09_oled — implementation.
 * Contract: oled.h. Lessons and hints: README.md in this folder. */
#include "oled.h"

#include <string.h>

extern const uint16_t font_hiragana16[46][16];
extern const uint8_t font_ascii8x16[95][16];

status_t oled_init(oled_t *o, oled_tx_t tx, void *ctx, uint8_t col_offset) {
    static const uint8_t setup[] = {
        0xAE,             /* display off */
        0xD5, 0x80,       /* clock */
        0xA8, 0x3F,       /* 64 rows */
        0xD3, 0x00,       /* no vertical offset */
        0x40,             /* start line 0 */
        0x8D, 0x14,       /* charge pump on */
        0x20, 0x02,       /* page addressing */
        0xA1, 0xC8,       /* not mirrored */
        0xDA, 0x12,       /* COM pins */
        0x81, 0xCF,       /* contrast */
        0xD9, 0xF1,
        0xDB, 0x40,
        0xA4, 0xA6,       /* show RAM, not inverted */
        0xAF              /* display on */
    };
    if (!o || !tx) return ST_ERR_ARG;
    memset(o->fb, 0, sizeof o->fb);
    o->tx = tx;
    o->ctx = ctx;
    o->col_offset = col_offset;
    return tx(ctx, 0x00, setup, sizeof setup);
}

status_t oled_clear(oled_t *o) {
    if (!o) return ST_ERR_ARG;
    memset(o->fb, 0, sizeof o->fb);
    return ST_OK;
}

status_t oled_pixel(oled_t *o, int x, int y, bool on) {
    if (!o) return ST_ERR_ARG;
    if (x < 0 || x >= OLED_W || y < 0 || y >= OLED_H) return ST_ERR_RANGE;
    uint8_t *byte = &o->fb[(y / 8) * OLED_W + x];
    uint8_t mask = (uint8_t)(1u << (y % 8));
    if (on) *byte |= mask;
    else *byte &= (uint8_t)~mask;
    return ST_OK;
}

status_t oled_bitmap(oled_t *o, int x, int y, const uint16_t *rows, int w, int h) {
    if (!o || !rows || w <= 0 || w > 16 || h <= 0) return ST_ERR_ARG;
    for (int r = 0; r < h; r++)
        for (int c = 0; c < w; c++)
            if (rows[r] & (1u << (w - 1 - c)))
                (void)oled_pixel(o, x + c, y + r, true);    /* clips */
    return ST_OK;
}

status_t oled_text(oled_t *o, int x, int y, const char *s) {
    if (!o || !s) return ST_ERR_ARG;
    for (; *s; s++, x += 8) {
        unsigned char ch = (unsigned char)*s;
        if (ch < 32 || ch > 126) return ST_ERR_RANGE;
        uint16_t rows[16];
        for (int r = 0; r < 16; r++) rows[r] = font_ascii8x16[ch - 32][r];
        (void)oled_bitmap(o, x, y, rows, 8, 16);
    }
    return ST_OK;
}

status_t oled_flush(oled_t *o) {
    if (!o || !o->tx) return ST_ERR_ARG;
    for (int page = 0; page < OLED_H / 8; page++) {
        uint8_t cmd[3] = {(uint8_t)(0xB0 + page), (uint8_t)(o->col_offset & 0x0F),
                          (uint8_t)(0x10 | (o->col_offset >> 4))};
        status_t s = o->tx(o->ctx, 0x00, cmd, sizeof cmd);
        if (s == ST_OK) s = o->tx(o->ctx, 0x40, &o->fb[page * OLED_W], OLED_W);
        if (s != ST_OK) return s;
    }
    return ST_OK;
}

status_t oled_show_result(oled_t *o, size_t class_id, const char *line, bool confident) {
    if (!o || !line) return ST_ERR_ARG;
    if (class_id >= 46) return ST_ERR_RANGE;
    (void)oled_clear(o);
    (void)oled_bitmap(o, 0, 0, font_hiragana16[class_id], 16, 16);
    status_t s = oled_text(o, 0, 24, line);
    if (s != ST_OK) return s;
    if (!confident) (void)oled_text(o, 112, 0, "?");
    return oled_flush(o);
}
