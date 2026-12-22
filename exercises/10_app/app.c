/* EXERCISE 10_app — implementation.
 * Contract: app.h. Lessons and hints: README.md in this folder. */
#include "app.h"
#include "model_check.h"

status_t app_init(app_t *a, const nn_model_t *m) {
    if (!a || !m) return ST_ERR_ARG;
    a->model = NULL;
    status_t s = drawing_reset(&a->canvas, &a->pen);
    if (s != ST_OK) return s;
    if (model_check(m, sizeof a->arena) != ST_OK) return ST_ERR_MODEL;
    a->model = m;
    return ST_OK;
}

static status_t reply_error(app_out_t *out, uint8_t seq, uint8_t code) {
    out->reply = (packet_t){.type = PKT_ERROR, .seq = seq, .len = 1, .payload = {code}};
    return ST_OK;
}

static status_t submit(app_t *a, const packet_t *in, now_us_t now_us, app_out_t *out) {
    status_t s = preprocess(&a->canvas, a->input);
    if (s == ST_ERR_EMPTY) return reply_error(out, in->seq, PROTO_E_EMPTY);
    if (s != ST_OK) return reply_error(out, in->seq, PROTO_E_MODEL);

    uint32_t start = now_us();
    s = infer_run(a->model, a->input, a->arena, sizeof a->arena, a->logits);
    uint32_t elapsed = now_us() - start;

    if (s == ST_OK)
        s = infer_predict(a->logits, NN_CLASSES, a->model->logit_scale, &out->pred);
    if (s == ST_OK)
        s = decode_result_packet(&out->pred, elapsed, in->seq, &out->reply);
    if (s != ST_OK) return reply_error(out, in->seq, PROTO_E_MODEL);
    out->has_pred = true;

    if (in->payload[0] & 1u) {
        out->scores = (packet_t){.type = PKT_SCORES, .seq = in->seq, .len = NN_CLASSES};
        s = infer_softmax_pct(a->logits, NN_CLASSES, a->model->logit_scale,
                              out->scores.payload);
        out->has_scores = s == ST_OK;
    }
    return ST_OK;
}

status_t app_handle(app_t *a, const packet_t *in, now_us_t now_us, app_out_t *out) {
    if (!a || !in || !now_us || !out) return ST_ERR_ARG;
    *out = (app_out_t){0};
    out->reply = (packet_t){.type = PKT_ACK, .seq = in->seq};

    switch (in->type) {
    case PKT_CLEAR:
        if (in->len != 0) return reply_error(out, in->seq, PROTO_E_LEN);
        return drawing_reset(&a->canvas, &a->pen);
    case PKT_STROKE:
        if (in->len < 3 || in->len > PROTO_MAX_PAYLOAD || !(in->len & 1u))
            return reply_error(out, in->seq, PROTO_E_LEN);
        return drawing_add_points(&a->canvas, &a->pen, &in->payload[1],
                                  (in->len - 1u) / 2u, in->payload[0] & 1u);
    case PKT_SUBMIT:
        if (in->len != 1) return reply_error(out, in->seq, PROTO_E_LEN);
        return submit(a, in, now_us, out);
    default:
        return reply_error(out, in->seq, PROTO_E_TYPE);
    }
}
