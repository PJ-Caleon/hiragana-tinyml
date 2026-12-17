/* Provided infrastructure: tiny static INT8 inference runtime. No heap. */
#ifndef NN_H
#define NN_H
#include <stddef.h>
#include <stdint.h>
#include "status.h"

#define NN_CLASSES 46
typedef enum { NN_CONV3_RELU_POOL2, NN_DENSE_RELU, NN_DENSE_LOGITS } nn_type_t;

typedef struct {
    uint8_t type;
    uint16_t in_h, in_w, in_c;   /* dense: in_h = in_w = 1, in_c = number of inputs */
    uint16_t out_c;              /* conv: filters; dense: units */
    const int8_t *weights;       /* conv: [out_c][3][3][in_c]; dense: [out_c][in_c] */
    const int32_t *bias;         /* [out_c] */
    int32_t mult;                /* Q24 requantize multiplier */
} nn_layer_t;

typedef struct {
    const nn_layer_t *layers;
    uint8_t n_layers;
    uint16_t input_size, n_classes;
    float logit_scale;           /* real_logit = int32_logit * logit_scale */
} nn_model_t;

/* Runs the model. `arena` holds two buffers of `half` bytes each (ping-pong).
 * NO size checking here: validate with model_check() first (exercise 06).
 * Activations are HWC; input is int8 0..127. */
status_t nn_run(const nn_model_t *m, const int8_t *input, int8_t *arena,
                size_t half, int32_t *logits);
#endif
