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

  if (c == NULL) {
    return ST_ERR_ARG;
  }

  status_t status = image_in_bounds(x, y);
  if (status != ST_OK) {
    return status;
  }

  size_t index = 0;

  status = image_index(x, y, &index);
  if (status != ST_OK) {
    return status;
  }

  c->px[index] = v;
  return ST_OK;
}

status_t image_get(const canvas_t *c, int x, int y, uint8_t *v) {
  if (c == NULL) {
    return ST_ERR_ARG;
  }
  if (v == NULL) {
    return ST_ERR_ARG;
  }

  size_t index = 0;
  status_t status = image_index(x, y, &index);
  if (status != ST_OK) {
    return status;
  }

  *v = c->px[index];
  return ST_OK;
}
