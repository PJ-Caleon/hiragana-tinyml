/* The whole device as a pure function: packet in, packets out. */
#ifndef APP_H
#define APP_H
#include "decoder.h"
#include "drawing.h"
#include "preprocess.h"
typedef struct {
    canvas_t canvas;
    pen_t pen;
    int8_t input[MODEL_INPUT];
    int8_t arena[ARENA_SIZE];
    int32_t logits[NN_CLASSES];
    const nn_model_t *model;
} app_t;
typedef struct {
    packet_t reply;                 /* ACK, RESULT or ERROR; seq = request seq */
    packet_t scores;                /* valid if has_scores: 46 percentages */
    prediction_t pred;              /* valid if has_pred */
    bool has_scores, has_pred;
} app_out_t;
typedef uint32_t (*now_us_t)(void);

status_t app_init(app_t *a, const nn_model_t *m);
/* CLEAR (len 0) -> ACK. STROKE [flags, x,y,...] (odd len >= 3, flags bit0 =
 * new stroke) -> ACK. SUBMIT [flags] (len 1, bit0 = send scores) -> RESULT.
 * Problems -> ERROR with one PROTO_E_* byte, and ST_OK (a reply was made). */
status_t app_handle(app_t *a, const packet_t *in, now_us_t now_us, app_out_t *out);
#endif
