/* EXERCISE 05_preprocess — write your code here.
 * Contract: preprocess.h. Lessons and hints: README.md in this folder. */
#include "preprocess.h"

status_t pp_bbox(const canvas_t *c, rect_t *box) {
    /* TODO: implement pp_bbox (see preprocess.h) */
    (void)c; (void)box;
    return ST_TODO;
}

status_t pp_fit(int w, int h, int *nw, int *nh) {
    /* TODO: implement pp_fit (see preprocess.h) */
    (void)w; (void)h; (void)nw; (void)nh;
    return ST_TODO;
}

status_t pp_resize(const canvas_t *c, rect_t src, uint8_t *dst, int nw, int nh) {
    /* TODO: implement pp_resize (see preprocess.h) */
    (void)c; (void)src; (void)dst; (void)nw; (void)nh;
    return ST_TODO;
}

status_t pp_normalize(const uint8_t *src, size_t n, int8_t *dst) {
    /* TODO: implement pp_normalize (see preprocess.h) */
    (void)src; (void)n; (void)dst;
    return ST_TODO;
}

status_t preprocess(const canvas_t *c, int8_t *out) {
    /* TODO: implement preprocess (see preprocess.h) */
    (void)c; (void)out;
    return ST_TODO;
}
