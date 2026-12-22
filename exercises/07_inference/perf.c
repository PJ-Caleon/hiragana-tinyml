/* EXERCISE 07_inference — implementation.
 * Contract: perf.h. Lessons and hints: README.md in this folder. */
#include "perf.h"

status_t perf_dwt_init(volatile uint32_t *demcr, volatile uint32_t *ctrl,
                       volatile uint32_t *cyccnt) {
    if (!demcr || !ctrl || !cyccnt) return ST_ERR_ARG;
    *demcr |= 1u << 24;       /* TRCENA */
    *cyccnt = 0;
    *ctrl |= 1u;              /* CYCCNTENA */
    return ST_OK;
}

status_t perf_cycles_to_us(uint32_t start, uint32_t end, uint32_t hz, uint32_t *us) {
    if (!us || !hz) return ST_ERR_ARG;
    *us = (uint32_t)((uint64_t)(uint32_t)(end - start) * 1000000u / hz);
    return ST_OK;
}

status_t perf_stack_paint(uint32_t *low, uint32_t *high) {
    if (!low || !high || high <= low) return ST_ERR_ARG;
    for (uint32_t *p = low; p < high; p++) *p = STACK_PATTERN;
    return ST_OK;
}

status_t perf_stack_unused(const uint32_t *low, const uint32_t *high, size_t *bytes) {
    if (!low || !high || !bytes || high <= low) return ST_ERR_ARG;
    const uint32_t *p = low;
    while (p < high && *p == STACK_PATTERN) p++;
    *bytes = (size_t)(p - low) * sizeof *p;
    return ST_OK;
}
