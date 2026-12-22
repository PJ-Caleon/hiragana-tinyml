/* EXERCISE 05_preprocess — implementation.
 * Contract: preprocess.h. Lessons and hints: README.md in this folder. */
#include "preprocess.h"

#include <string.h>

status_t pp_bbox(const canvas_t *c, rect_t *box) {
    if (!c || !box) return ST_ERR_ARG;
    int x0 = CANVAS_W, y0 = CANVAS_H, x1 = -1, y1 = -1;
    for (int y = 0; y < CANVAS_H; y++) {
        for (int x = 0; x < CANVAS_W; x++) {
            if (c->px[y * CANVAS_W + x] < INK_THRESHOLD) continue;
            if (x < x0) x0 = x;
            if (x > x1) x1 = x;
            if (y < y0) y0 = y;
            if (y > y1) y1 = y;
        }
    }
    if (x1 < 0) return ST_ERR_EMPTY;
    *box = (rect_t){x0, y0, x1 - x0 + 1, y1 - y0 + 1};
    return ST_OK;
}

status_t pp_fit(int w, int h, int *nw, int *nh) {
    if (!nw || !nh || w <= 0 || h <= 0) return ST_ERR_ARG;
    int longer = w > h ? w : h;
    int shorter = w > h ? h : w;
    int s = (shorter * MODEL_FIT + longer / 2) / longer;
    if (s < 1) s = 1;
    *nw = w >= h ? MODEL_FIT : s;
    *nh = h >= w ? MODEL_FIT : s;
    return ST_OK;
}

status_t pp_resize(const canvas_t *c, rect_t src, uint8_t *dst, int nw, int nh) {
    if (!c || !dst) return ST_ERR_ARG;
    if (src.x < 0 || src.y < 0 || src.w <= 0 || src.h <= 0 ||
        src.x + src.w > CANVAS_W || src.y + src.h > CANVAS_H ||
        nw <= 0 || nh <= 0 || nw > MODEL_SIDE || nh > MODEL_SIDE)
        return ST_ERR_RANGE;

    memset(dst, 0, MODEL_INPUT);
    int left = (MODEL_SIDE - nw) / 2, top = (MODEL_SIDE - nh) / 2;
    for (int j = 0; j < nh; j++) {
        int ya = j * src.h / nh, yb = ((j + 1) * src.h + nh - 1) / nh;
        for (int i = 0; i < nw; i++) {
            int xa = i * src.w / nw, xb = ((i + 1) * src.w + nw - 1) / nw;
            uint32_t sum = 0;
            for (int y = ya; y < yb; y++)
                for (int x = xa; x < xb; x++)
                    sum += c->px[(src.y + y) * CANVAS_W + src.x + x];
            dst[(top + j) * MODEL_SIDE + left + i] =
                (uint8_t)(sum / (uint32_t)((yb - ya) * (xb - xa)));
        }
    }
    return ST_OK;
}

status_t pp_normalize(const uint8_t *src, size_t n, int8_t *dst) {
    if (!src || !dst) return ST_ERR_ARG;
    unsigned max = 0;
    for (size_t i = 0; i < n; i++)
        if (src[i] > max) max = src[i];
    if (max == 0) return ST_ERR_EMPTY;
    for (size_t i = 0; i < n; i++) dst[i] = (int8_t)(src[i] * 127u / max);
    return ST_OK;
}

status_t preprocess(const canvas_t *c, int8_t *out) {
    static uint8_t scratch[MODEL_INPUT];
    if (!c || !out) return ST_ERR_ARG;
    rect_t box;
    int nw, nh;
    status_t s = pp_bbox(c, &box);
    if (s == ST_OK) s = pp_fit(box.w, box.h, &nw, &nh);
    if (s == ST_OK) s = pp_resize(c, box, scratch, nw, nh);
    if (s == ST_OK) s = pp_normalize(scratch, MODEL_INPUT, out);
    return s;
}
