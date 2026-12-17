#ifndef INFERENCE_H
#define INFERENCE_H
#include <stdbool.h>
#include "nn.h"
#define ARENA_SIZE 4096u
#define CONFIDENCE_MIN_PCT 60u
typedef struct { uint8_t class_id, confidence_pct; bool confident; } prediction_t;

status_t infer_argmax(const int32_t *v, size_t n, size_t *index);   /* ties: first */
/* softmax of v[i]*scale as rounded percentages; must survive huge logits */
status_t infer_softmax_pct(const int32_t *v, size_t n, float scale, uint8_t *pct);
status_t infer_predict(const int32_t *logits, size_t n, float scale, prediction_t *p);
/* check model and input, then run it with the arena split in two */
status_t infer_run(const nn_model_t *m, const int8_t *input, int8_t *arena,
                   size_t arena_size, int32_t *logits);
#endif
