#include "nn.h"

static int8_t requant(int32_t v, int32_t mult) {
    if (v <= 0) return 0;                                   /* ReLU */
    int64_t r = ((int64_t)v * mult + (1 << 23)) >> 24;
    return (int8_t)(r > 127 ? 127 : r);
}

/* 3x3 same-padding convolution fused with ReLU and 2x2 max-pool,
 * so the large un-pooled feature map is never stored. */
static void conv_pool(const nn_layer_t *l, const int8_t *in, int8_t *out) {
    const int H = l->in_h, W = l->in_w, C = l->in_c, O = l->out_c;
    for (int oy = 0; oy < H / 2; oy++)
    for (int ox = 0; ox < W / 2; ox++)
    for (int o = 0; o < O; o++) {
        int32_t best = INT32_MIN;
        for (int y = 2 * oy; y < 2 * oy + 2; y++)
        for (int x = 2 * ox; x < 2 * ox + 2; x++) {
            int32_t acc = l->bias[o];
            for (int ky = -1; ky <= 1; ky++) {
                if (y + ky < 0 || y + ky >= H) continue;
                for (int kx = -1; kx <= 1; kx++) {
                    if (x + kx < 0 || x + kx >= W) continue;
                    const int8_t *p = in + ((y + ky) * W + x + kx) * C;
                    const int8_t *w = l->weights + ((o * 3 + ky + 1) * 3 + kx + 1) * C;
                    for (int c = 0; c < C; c++) acc += p[c] * w[c];
                }
            }
            if (acc > best) best = acc;
        }
        out[(oy * (W / 2) + ox) * O + o] = requant(best, l->mult);
    }
}

static int32_t dot(const nn_layer_t *l, const int8_t *in, int o) {
    const int8_t *w = l->weights + (size_t)o * l->in_c;
    int32_t acc = l->bias[o];
    for (int i = 0; i < l->in_c; i++) acc += in[i] * w[i];
    return acc;
}

status_t nn_run(const nn_model_t *m, const int8_t *input, int8_t *arena,
                size_t half, int32_t *logits) {
    if (!m || !input || !arena || !logits) return ST_ERR_ARG;
    const int8_t *in = input;
    for (unsigned i = 0; i < m->n_layers; i++) {
        const nn_layer_t *l = &m->layers[i];
        int8_t *out = arena + ((i & 1u) ? half : 0);
        switch (l->type) {
        case NN_CONV3_RELU_POOL2: conv_pool(l, in, out); break;
        case NN_DENSE_RELU:
            for (int o = 0; o < l->out_c; o++) out[o] = requant(dot(l, in, o), l->mult);
            break;
        case NN_DENSE_LOGITS:
            for (int o = 0; o < l->out_c; o++) logits[o] = dot(l, in, o);
            return ST_OK;
        default: return ST_ERR_MODEL;
        }
        in = out;
    }
    return ST_ERR_MODEL;
}
