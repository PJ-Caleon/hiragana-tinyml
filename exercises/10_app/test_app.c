#include <string.h>
#include "unity.h"
#include "app.h"
void setUp(void) {}
void tearDown(void) {}
#define OK(x) TEST_ASSERT_EQUAL_INT(ST_OK, (x))
#define IS(e, x) TEST_ASSERT_EQUAL_INT((e), (x))

static int8_t w[46 * 784]; static int32_t bias[46];
static const nn_layer_t layer = {NN_DENSE_LOGITS, 1, 1, 784, 46, w, bias, 0};
static const nn_model_t fake = {&layer, 1, 784, 46, 1.0f};     /* always says class 5 */
static app_t a; static app_out_t o; static uint32_t t;
static uint32_t now(void) { return t += 250; }
static status_t send(uint8_t type, uint8_t len, const uint8_t *d) {
    packet_t k = {.type = type, .seq = 3, .len = len}; if (len) memcpy(k.payload, d, len);
    return app_handle(&a, &k, now, &o);
}
static void start(void) { bias[5] = 1000; OK(app_init(&a, &fake)); }
static const uint8_t STROKE[] = {1, 20, 20, 200, 200}, DIAG[] = {1}, PLAIN[] = {0};
static void test_stroke_is_acked_and_drawn(void) {
    start(); OK(send(PKT_STROKE, 5, STROKE)); IS(PKT_ACK, o.reply.type); IS(3, o.reply.seq);
    TEST_ASSERT_EQUAL_UINT8(255, a.canvas.px[5 * 64 + 5]);
}
static void test_submit_returns_result(void) {
    start(); OK(send(PKT_STROKE, 5, STROKE)); OK(send(PKT_SUBMIT, 1, PLAIN));
    IS(PKT_RESULT, o.reply.type); IS(5, o.reply.payload[0]); IS(250, o.reply.payload[9]);
    TEST_ASSERT_TRUE(o.has_pred); TEST_ASSERT_FALSE(o.has_scores);
}
static void test_submit_with_diagnostics(void) {
    start(); OK(send(PKT_STROKE, 5, STROKE)); OK(send(PKT_SUBMIT, 1, DIAG));
    TEST_ASSERT_TRUE(o.has_scores); IS(PKT_SCORES, o.scores.type); IS(46, o.scores.len); IS(100, o.scores.payload[5]);
}
static void test_empty_submit_is_error(void) {
    start(); OK(send(PKT_SUBMIT, 1, PLAIN)); IS(PKT_ERROR, o.reply.type); IS(PROTO_E_EMPTY, o.reply.payload[0]);
}
static void test_clear_erases(void) {
    start(); OK(send(PKT_STROKE, 5, STROKE)); OK(send(PKT_CLEAR, 0, NULL)); IS(PKT_ACK, o.reply.type);
    TEST_ASSERT_EACH_EQUAL_UINT8(0, a.canvas.px, CANVAS_SIZE);
}
static void test_bad_packets(void) {
    start();
    OK(send(PKT_STROKE, 4, STROKE)); IS(PKT_ERROR, o.reply.type); IS(PROTO_E_LEN, o.reply.payload[0]);
    OK(send(PKT_SUBMIT, 0, NULL)); IS(PROTO_E_LEN, o.reply.payload[0]);
    OK(send(0x7E, 0, NULL)); IS(PROTO_E_TYPE, o.reply.payload[0]);
    IS(ST_ERR_ARG, app_handle(&a, NULL, now, &o));
}
static void test_init_rejects_bad_model(void) {
    static const nn_model_t bad = {&layer, 0, 784, 46, 1.0f}; IS(ST_ERR_MODEL, app_init(&a, &bad));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_stroke_is_acked_and_drawn);
    RUN_TEST(test_submit_returns_result);
    RUN_TEST(test_submit_with_diagnostics);
    RUN_TEST(test_empty_submit_is_error);
    RUN_TEST(test_clear_erases);
    RUN_TEST(test_bad_packets);
    RUN_TEST(test_init_rejects_bad_model);
    return UNITY_END();
}
