/* EXERCISE 02_drawing — implementation.
 * Contract: drawing.h. Lessons and hints: README.md in this folder. */
#include "drawing.h"
#include "image.h"
#include <stdlib.h>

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
  if (c == NULL) {
    return ST_ERR_ARG;
  }

  int dx = abs(x1 - x0);
  int dy = abs(y1 - y0);

  int sx = (x0 < x1) ? 1 : -1;
  int sy = (y0 < y1) ? 1 : -1;

  int err = dx - dy;

  while (1) {
    status_t status = draw_dot(c, x0, y0);
    if (status != ST_OK) {
      return status;
    }

    if (x0 == x1 && y0 == y1) {
      break;
    }

    int e2 = 2 * err;

    if (e2 > -dy) {
      err -= dy;
      x0 += sx;
    }

    if (e2 < dx) {
      err += dx;
      y0 += sy;
    }
  }

  return ST_OK;
}

status_t drawing_reset(canvas_t *c, pen_t *pen) {
  if (c == NULL || pen == NULL) {
    return ST_ERR_ARG;
  }
  *pen = (pen_t){0};
  return image_clear(c);
}

status_t drawing_add_points(canvas_t *c, pen_t *pen, const uint8_t *xy,
                            size_t n_points, bool new_stroke) {
  if (c == NULL || pen == NULL || xy == NULL) {
    return ST_ERR_ARG;
  }
  if (n_points == 0) {
    return ST_ERR_EMPTY;
  }
  if (new_stroke) {
    pen->pen_down = false;
  }

  for (size_t i = 0; i < n_points; i++) {
    int x = 0, y = 0;
    (void)coord_to_canvas(xy[2 * i], &x);
    (void)coord_to_canvas(xy[2 * i + 1], &y);

    status_t status = pen->pen_down
                          ? draw_line(c, pen->last_x, pen->last_y, x, y)
                          : draw_dot(c, x, y);
    if (status != ST_OK) {
      return status;
    }
    pen->last_x = x;
    pen->last_y = y;
    pen->pen_down = true;
  }
  return ST_OK;
}
