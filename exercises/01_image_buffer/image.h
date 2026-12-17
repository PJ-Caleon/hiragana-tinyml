#ifndef IMAGE_H
#define IMAGE_H
#include <stddef.h>
#include <stdint.h>
#include "status.h"
#define CANVAS_W 64
#define CANVAS_H 64
#define CANVAS_SIZE (CANVAS_W * CANVAS_H)
typedef struct { uint8_t px[CANVAS_SIZE]; } canvas_t;   /* 0 = paper, 255 = ink */

status_t image_clear(canvas_t *c);
status_t image_in_bounds(int x, int y);                  /* ST_OK / ST_ERR_RANGE */
status_t image_index(int x, int y, size_t *index);       /* row-major */
status_t image_set(canvas_t *c, int x, int y, uint8_t v);
status_t image_get(const canvas_t *c, int x, int y, uint8_t *v);
#endif
