#ifndef MODEL_CHECK_H
#define MODEL_CHECK_H
#include "nn.h"
#include "preprocess.h"
/* Bytes of the LARGEST activation any non-logits layer produces. */
status_t model_arena_required(const nn_model_t *m, size_t *half_bytes);
/* ST_OK only if: pointers non-NULL, input_size == 784, n_classes == 46,
 * first layer consumes 784 values, each layer's input matches the previous
 * output, last layer is NN_DENSE_LOGITS with 46 units, and no earlier one is,
 * and two buffers of arena_size/2 bytes are big enough. Else ST_ERR_MODEL. */
status_t model_check(const nn_model_t *m, size_t arena_size);
/* n == 784, every value in 0..127, at least one non-zero. */
status_t model_input_check(const int8_t *input, size_t n);
#endif
