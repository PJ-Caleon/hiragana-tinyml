/* EXERCISE 02_drawing — write your code here.
 * Contract: drawing.h. Lessons and hints: README.md in this folder. */
#include "drawing.h"

status_t coord_to_canvas(uint8_t v, int *out) {
  if (out == NULL) {
    return ST_ERR_ARG;
  }
  // 0..255 to 0...63
  *out = (uint8_t)(((uint16_t)v * 63u + 127u) / 255u);
  return ST_OK;
}

status_t draw_dot(canvas_t *c, int x, int y) {
  /* TODO: implement draw_dot (see drawing.h) */
  (void)c;
  (void)x;
  (void)y;
  return ST_TODO;
}

status_t draw_line(canvas_t *c, int x0, int y0, int x1, int y1) {
  /* TODO: implement draw_line (see drawing.h) */
  (void)c;
  (void)x0;
  (void)y0;
  (void)x1;
  (void)y1;
  return ST_TODO;
}

status_t drawing_reset(canvas_t *c, pen_t *pen) {
  /* TODO: implement drawing_reset (see drawing.h) */
  (void)c;
  (void)pen;
  return ST_TODO;
}

status_t drawing_add_points(canvas_t *c, pen_t *pen, const uint8_t *xy,
                            size_t n_points, bool new_stroke) {
  /* TODO: implement drawing_add_points (see drawing.h) */
  (void)c;
  (void)pen;
  (void)xy;
  (void)n_points;
  (void)new_stroke;
  return ST_TODO;
}
