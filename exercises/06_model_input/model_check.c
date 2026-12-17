/* EXERCISE 06_model_input — write your code here.
 * Contract: model_check.h. Lessons and hints: README.md in this folder. */
#include "model_check.h"

status_t model_arena_required(const nn_model_t *m, size_t *half_bytes) {
    /* TODO: implement model_arena_required (see model_check.h) */
    (void)m; (void)half_bytes;
    return ST_TODO;
}

status_t model_check(const nn_model_t *m, size_t arena_size) {
    /* TODO: implement model_check (see model_check.h) */
    (void)m; (void)arena_size;
    return ST_TODO;
}

status_t model_input_check(const int8_t *input, size_t n) {
    /* TODO: implement model_input_check (see model_check.h) */
    (void)input; (void)n;
    return ST_TODO;
}
