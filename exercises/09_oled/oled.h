/* 128x64 mono OLED, I2C. Works for SSD1306 (col_offset 0) and SH1106
 * (col_offset 2). Check which one you own; see docs/hardware_setup.md */
#ifndef OLED_DRIVER_H
#define OLED_DRIVER_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "status.h"
#define OLED_W 128
#define OLED_H 64
/* control 0x00 = commands, 0x40 = pixel data */
typedef status_t (*oled_tx_t)(void *ctx, uint8_t control, const uint8_t *d, size_t n);
typedef struct {
    uint8_t fb[OLED_W * OLED_H / 8];   /* page layout: byte = 8 vertical pixels */
    oled_tx_t tx;
    void *ctx;
    uint8_t col_offset;
} oled_t;

status_t oled_init(oled_t *o, oled_tx_t tx, void *ctx, uint8_t col_offset);
status_t oled_clear(oled_t *o);
status_t oled_pixel(oled_t *o, int x, int y, bool on);        /* off-screen: ST_ERR_RANGE */
/* rows[r]: bit (w-1) is the left-most pixel. Clips at the edges. */
status_t oled_bitmap(oled_t *o, int x, int y, const uint16_t *rows, int w, int h);
status_t oled_text(oled_t *o, int x, int y, const char *s);   /* 8x16 ASCII */
status_t oled_flush(oled_t *o);                               /* page addressing */
/* clear, kana 16x16 at (0,0), `line` at (0,24), "?" at (112,0) if unsure, flush */
status_t oled_show_result(oled_t *o, size_t class_id, const char *line, bool confident);
#endif
