#ifndef PERF_H
#define PERF_H
#include <stddef.h>
#include <stdint.h>
#include "status.h"
#define STACK_PATTERN 0xDEADBEEFu
status_t perf_dwt_init(volatile uint32_t *demcr, volatile uint32_t *ctrl,
                       volatile uint32_t *cyccnt);
/* correct even if the 32-bit counter wrapped once; hz == 0 is ST_ERR_ARG */
status_t perf_cycles_to_us(uint32_t start, uint32_t end, uint32_t hz, uint32_t *us);
status_t perf_stack_paint(uint32_t *low, uint32_t *high);          /* [low, high) */
status_t perf_stack_unused(const uint32_t *low, const uint32_t *high, size_t *bytes);
#endif
