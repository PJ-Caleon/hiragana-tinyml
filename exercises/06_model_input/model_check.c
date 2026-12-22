/* EXERCISE 06_model_input — implementation.
 * Contract: model_check.h. Lessons and hints: README.md in this folder. */
#include "model_check.h"
#include <stdbool.h>

static size_t layer_out(const nn_layer_t *l) {
    if (l->type == NN_CONV3_RELU_POOL2)
        return (size_t)(l->in_h / 2) * (l->in_w / 2) * l->out_c;
    return l->out_c;
}

status_t model_arena_required(const nn_model_t *m, size_t *half_bytes) {
    if (!m || !half_bytes || !m->layers) return ST_ERR_ARG;
    size_t max = 0;
    for (unsigned i = 0; i < m->n_layers; i++) {
        const nn_layer_t *l = &m->layers[i];
        if (l->type != NN_DENSE_LOGITS && layer_out(l) > max) max = layer_out(l);
    }
    *half_bytes = max;
    return ST_OK;
}

status_t model_check(const nn_model_t *m, size_t arena_size) {
    if (!m) return ST_ERR_ARG;
    if (!m->layers || m->n_layers == 0 || m->input_size != MODEL_INPUT ||
        m->n_classes != NN_CLASSES)
        return ST_ERR_MODEL;

    size_t previous = MODEL_INPUT;
    for (unsigned i = 0; i < m->n_layers; i++) {
        const nn_layer_t *l = &m->layers[i];
        bool last = i + 1u == m->n_layers;
        if (l->type > NN_DENSE_LOGITS) return ST_ERR_MODEL;
        if ((l->type == NN_DENSE_LOGITS) != last) return ST_ERR_MODEL;
        if ((size_t)l->in_h * l->in_w * l->in_c != previous) return ST_ERR_MODEL;
        previous = layer_out(l);
    }
    if (previous != NN_CLASSES) return ST_ERR_MODEL;

    size_t half = 0;
    if (model_arena_required(m, &half) != ST_OK || half > arena_size / 2)
        return ST_ERR_MODEL;
    return ST_OK;
}

status_t model_input_check(const int8_t *input, size_t n) {
    if (!input || n != MODEL_INPUT) return ST_ERR_ARG;
    bool ink = false;
    for (size_t i = 0; i < n; i++) {
        if (input[i] < 0) return ST_ERR_RANGE;
        if (input[i] > 0) ink = true;
    }
    return ink ? ST_OK : ST_ERR_EMPTY;
}
