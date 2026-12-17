/* EXERCISE 01_image_buffer — write your code here.
 * Contract: image.h. Lessons and hints: README.md in this folder. */
#include "image.h"

status_t image_clear(canvas_t *c) {
  // If null
  if (c == NULL) {
    return ST_ERR_ARG;
  }

  *c = (canvas_t){0};
  return ST_OK;
}

status_t image_in_bounds(int x, int y) {
  // range is only from 0 to 63
  if (x < 0 || y < 0) {
    return ST_ERR_RANGE;
  }
  if (x > 63 || y > 63) {
    return ST_ERR_RANGE;
  }
  return ST_OK;
}

status_t image_index(int x, int y, size_t *index) {
  if (index == NULL) {
    return ST_ERR_ARG;
  }

  if ((image_in_bounds(x, y) == ST_OK)) {
    *index = (y * CANVAS_W) + x;
  } else {
    return ST_ERR_RANGE;
  }

  return ST_OK;
}

status_t image_set(canvas_t *c, int x, int y, uint8_t v) {
  /* TODO: implement image_set (see image.h) */
  (void)c;
  (void)x;
  (void)y;
  (void)v;
  return ST_TODO;
}

status_t image_get(const canvas_t *c, int x, int y, uint8_t *v) {
  /* TODO: implement image_get (see image.h) */
  (void)c;
  (void)x;
  (void)y;
  (void)v;
  return ST_TODO;
}
