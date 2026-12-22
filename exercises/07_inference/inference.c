/* EXERCISE 07_inference — implementation.
 * Contract: inference.h. Lessons and hints: README.md in this folder. */
#include "inference.h"

#include <math.h>
#include "model_check.h"

status_t infer_argmax(const int32_t *v, size_t n, size_t *index) {
    if (!v || !index) return ST_ERR_ARG;
    if (n == 0) return ST_ERR_EMPTY;
    size_t best = 0;
    for (size_t i = 1; i < n; i++)
        if (v[i] > v[best]) best = i;
    *index = best;
    return ST_OK;
}

/* subtracting the maximum keeps every exponent <= 0, so expf cannot overflow */
status_t infer_softmax_pct(const int32_t *v, size_t n, float scale, uint8_t *pct) {
    if (!pct) return ST_ERR_ARG;
    size_t top = 0;
    status_t s = infer_argmax(v, n, &top);
    if (s != ST_OK) return s;
    float sum = 0.0f;
    for (size_t i = 0; i < n; i++)
        sum += expf(((float)v[i] - (float)v[top]) * scale);
    for (size_t i = 0; i < n; i++)
        pct[i] = (uint8_t)(100.0f * expf(((float)v[i] - (float)v[top]) * scale) / sum + 0.5f);
    return ST_OK;
}

status_t infer_predict(const int32_t *logits, size_t n, float scale, prediction_t *p) {
    uint8_t pct[NN_CLASSES];
    if (!logits || !p || n > NN_CLASSES) return ST_ERR_ARG;
    size_t top = 0;
    status_t s = infer_argmax(logits, n, &top);
    if (s == ST_OK) s = infer_softmax_pct(logits, n, scale, pct);
    if (s != ST_OK) return s;
    p->class_id = (uint8_t)top;
    p->confidence_pct = pct[top];
    p->confident = pct[top] >= CONFIDENCE_MIN_PCT;
    return ST_OK;
}

status_t infer_run(const nn_model_t *m, const int8_t *input, int8_t *arena,
                   size_t arena_size, int32_t *logits) {
    if (!m || !input || !arena || !logits) return ST_ERR_ARG;
    status_t s = model_check(m, arena_size);
    if (s == ST_OK) s = model_input_check(input, MODEL_INPUT);
    if (s != ST_OK) return s;
    return nn_run(m, input, arena, arena_size / 2, logits);
}
