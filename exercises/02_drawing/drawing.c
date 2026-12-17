/* EXERCISE 02_drawing — write your code here.
 * Contract: drawing.h. Lessons and hints: README.md in this folder. */
#include "drawing.h"
#include "image.h"

status_t coord_to_canvas(uint8_t v, int *out) {
  if (out == NULL) {
    return ST_ERR_ARG;
  }
  // 0..255 to 0...63
  *out = (uint8_t)(((uint16_t)v * 63u + 127u) / 255u);
  return ST_OK;
}

status_t draw_dot(canvas_t *c, int x, int y) {
  if (c == NULL) {
    return ST_ERR_ARG;
  }

  if (x < 0 || x >= 64 || y < 0 || y >= 64) {
    return ST_ERR_RANGE;
  }

  for (int dy = -1; dy <= 1; dy++) {
    for (int dx = -1; dx <= 1; dx++) {
      int py = dy + y;
      int px = dx + x;

      size_t index = 0;
      status_t status = image_index(px, py, &index);

      if (status != ST_OK) {
        continue;
      }

      c->px[index] = 255;
    }
  }

  return ST_OK;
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
