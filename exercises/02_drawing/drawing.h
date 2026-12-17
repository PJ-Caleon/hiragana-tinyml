#ifndef DRAWING_H
#define DRAWING_H
#include "image.h"
#include <stdbool.h>
typedef struct {
  int last_x, last_y;
  bool pen_down;
} pen_t;

/* 0..255 -> 0..63, rounded to nearest: 0->0, 255->63 */
status_t coord_to_canvas(uint8_t v, int *out);
/* 3x3 block of ink centred on (x,y); parts outside the canvas are skipped.
 * A centre outside the canvas is ST_ERR_RANGE. */
status_t draw_dot(canvas_t *c, int x, int y);
/* dots along every pixel of the line, both ends included */
status_t draw_line(canvas_t *c, int x0, int y0, int x1, int y1);
status_t drawing_reset(canvas_t *c, pen_t *pen);
/* xy = x0,y0,x1,y1,... in 0..255. new_stroke: do NOT join to the last point. */
status_t drawing_add_points(canvas_t *c, pen_t *pen, const uint8_t *xy,
                            size_t n_points, bool new_stroke);
#endif
