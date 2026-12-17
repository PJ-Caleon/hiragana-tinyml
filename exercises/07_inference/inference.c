/* EXERCISE 07_inference — write your code here.
 * Contract: inference.h. Lessons and hints: README.md in this folder. */
#include "inference.h"

status_t infer_argmax(const int32_t *v, size_t n, size_t *index) {
    /* TODO: implement infer_argmax (see inference.h) */
    (void)v; (void)n; (void)index;
    return ST_TODO;
}

status_t infer_softmax_pct(const int32_t *v, size_t n, float scale, uint8_t *pct) {
    /* TODO: implement infer_softmax_pct (see inference.h) */
    (void)v; (void)n; (void)scale; (void)pct;
    return ST_TODO;
}

status_t infer_predict(const int32_t *logits, size_t n, float scale, prediction_t *p) {
    /* TODO: implement infer_predict (see inference.h) */
    (void)logits; (void)n; (void)scale; (void)p;
    return ST_TODO;
}

status_t infer_run(const nn_model_t *m, const int8_t *input, int8_t *arena,
                   size_t arena_size, int32_t *logits) {
    /* TODO: implement infer_run (see inference.h) */
    (void)m; (void)input; (void)arena; (void)arena_size; (void)logits;
    return ST_TODO;
}
