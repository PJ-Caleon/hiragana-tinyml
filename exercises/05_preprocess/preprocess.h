/* Exact specification: docs/preprocessing.md. Training runs THIS code too. */
#ifndef PREPROCESS_H
#define PREPROCESS_H
#include "image.h"
#define MODEL_SIDE 28
#define MODEL_INPUT (MODEL_SIDE * MODEL_SIDE)
#define MODEL_FIT 24
#define INK_THRESHOLD 64
typedef struct { int x, y, w, h; } rect_t;

status_t pp_bbox(const canvas_t *c, rect_t *box);          /* ST_ERR_EMPTY if no ink */
status_t pp_fit(int w, int h, int *nw, int *nh);
/* area-average `src` into an nw x nh region centred in a 28x28 buffer */
status_t pp_resize(const canvas_t *c, rect_t src, uint8_t *dst, int nw, int nh);
status_t pp_normalize(const uint8_t *src, size_t n, int8_t *dst);
status_t preprocess(const canvas_t *c, int8_t *out);       /* out[MODEL_INPUT] */
#endif
