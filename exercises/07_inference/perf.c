/* EXERCISE 07_inference — write your code here.
 * Contract: perf.h. Lessons and hints: README.md in this folder. */
#include "perf.h"

status_t perf_dwt_init(volatile uint32_t *demcr, volatile uint32_t *ctrl,
                       volatile uint32_t *cyccnt) {
    /* TODO: implement perf_dwt_init (see perf.h) */
    (void)demcr; (void)ctrl; (void)cyccnt;
    return ST_TODO;
}

status_t perf_cycles_to_us(uint32_t start, uint32_t end, uint32_t hz, uint32_t *us) {
    /* TODO: implement perf_cycles_to_us (see perf.h) */
    (void)start; (void)end; (void)hz; (void)us;
    return ST_TODO;
}

status_t perf_stack_paint(uint32_t *low, uint32_t *high) {
    /* TODO: implement perf_stack_paint (see perf.h) */
    (void)low; (void)high;
    return ST_TODO;
}

status_t perf_stack_unused(const uint32_t *low, const uint32_t *high, size_t *bytes) {
    /* TODO: implement perf_stack_unused (see perf.h) */
    (void)low; (void)high; (void)bytes;
    return ST_TODO;
}
