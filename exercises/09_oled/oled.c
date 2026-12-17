/* EXERCISE 09_oled — write your code here.
 * Contract: oled.h. Lessons and hints: README.md in this folder. */
#include "oled.h"

status_t oled_init(oled_t *o, oled_tx_t tx, void *ctx, uint8_t col_offset) {
    /* TODO: implement oled_init (see oled.h) */
    (void)o; (void)tx; (void)ctx; (void)col_offset;
    return ST_TODO;
}

status_t oled_clear(oled_t *o) {
    /* TODO: implement oled_clear (see oled.h) */
    (void)o;
    return ST_TODO;
}

status_t oled_pixel(oled_t *o, int x, int y, bool on) {
    /* TODO: implement oled_pixel (see oled.h) */
    (void)o; (void)x; (void)y; (void)on;
    return ST_TODO;
}

status_t oled_bitmap(oled_t *o, int x, int y, const uint16_t *rows, int w, int h) {
    /* TODO: implement oled_bitmap (see oled.h) */
    (void)o; (void)x; (void)y; (void)rows; (void)w; (void)h;
    return ST_TODO;
}

status_t oled_text(oled_t *o, int x, int y, const char *s) {
    /* TODO: implement oled_text (see oled.h) */
    (void)o; (void)x; (void)y; (void)s;
    return ST_TODO;
}

status_t oled_flush(oled_t *o) {
    /* TODO: implement oled_flush (see oled.h) */
    (void)o;
    return ST_TODO;
}

status_t oled_show_result(oled_t *o, size_t class_id, const char *line, bool confident) {
    /* TODO: implement oled_show_result (see oled.h) */
    (void)o; (void)class_id; (void)line; (void)confident;
    return ST_TODO;
}
