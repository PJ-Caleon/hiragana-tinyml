#ifndef RING_H
#define RING_H
#include <stdint.h>
#include "status.h"
#define RING_CAP 128u                    /* power of two; ALL 128 slots usable */
typedef struct {
    uint8_t data[RING_CAP];
    volatile uint16_t head, tail;        /* head: producer (ISR), tail: consumer */
} ring_t;
status_t ring_init(ring_t *r);
status_t ring_push(ring_t *r, uint8_t b);      /* full: ST_ERR_OVERFLOW, data kept */
status_t ring_pop(ring_t *r, uint8_t *b);      /* empty: ST_ERR_EMPTY */
#endif
