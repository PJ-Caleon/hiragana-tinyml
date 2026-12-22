/* EXERCISE 03_uart — implementation.
 * Contract: ring.h. Lessons and hints: README.md in this folder. */
#include "ring.h"

status_t ring_init(ring_t *r) {
    if (!r) return ST_ERR_ARG;
    r->head = 0;
    r->tail = 0;
    return ST_OK;
}

/* head and tail count forever; only the array index wraps */
status_t ring_push(ring_t *r, uint8_t b) {
    if (!r) return ST_ERR_ARG;
    if ((uint16_t)(r->head - r->tail) >= RING_CAP) return ST_ERR_OVERFLOW;
    r->data[r->head % RING_CAP] = b;
    r->head++;
    return ST_OK;
}

status_t ring_pop(ring_t *r, uint8_t *b) {
    if (!r || !b) return ST_ERR_ARG;
    if (r->head == r->tail) return ST_ERR_EMPTY;
    *b = r->data[r->tail % RING_CAP];
    r->tail++;
    return ST_OK;
}
