#include <string.h>
#include "unity.h"
#include "inference.h"
#include "perf.h"
void setUp(void) {}
void tearDown(void) {}
#define OK(x) TEST_ASSERT_EQUAL_INT(ST_OK, (x))
#define IS(e, x) TEST_ASSERT_EQUAL_INT((e), (x))

static void test_argmax(void) {
    static const int32_t v[] = {-5, 9, 2, 9}; size_t i = 99;
    OK(infer_argmax(v, 4, &i)); TEST_ASSERT_EQUAL_size_t(1, i);
    IS(ST_ERR_EMPTY, infer_argmax(v, 0, &i)); IS(ST_ERR_ARG, infer_argmax(NULL, 4, &i));
}
static void test_softmax_equal_scores(void) {
    static const int32_t v[4] = {7, 7, 7, 7}; uint8_t p[4];
    OK(infer_softmax_pct(v, 4, 0.5f, p)); TEST_ASSERT_EACH_EQUAL_UINT8(25, p, 4);
}
static void test_softmax_huge_values_do_not_overflow(void) {
    static const int32_t v[3] = {2000000, 1000000, -2000000}; uint8_t p[3];
    OK(infer_softmax_pct(v, 3, 0.01f, p)); IS(100, p[0]); IS(0, p[1]); IS(0, p[2]);
}
static void test_softmax_known_ratio(void) {
    static const int32_t v[2] = {1099, 0}; uint8_t p[2];    /* e^1.099 ~ 3 */
    OK(infer_softmax_pct(v, 2, 0.001f, p)); IS(75, p[0]); IS(25, p[1]);
}
static int32_t z[NN_CLASSES];
static void test_predict_confident_and_unsure(void) {
    prediction_t p; memset(z, 0, sizeof z); z[12] = 100;
    OK(infer_predict(z, NN_CLASSES, 1.0f, &p)); IS(12, p.class_id); IS(100, p.confidence_pct); TEST_ASSERT_TRUE(p.confident);
    memset(z, 0, sizeof z); OK(infer_predict(z, NN_CLASSES, 1.0f, &p)); TEST_ASSERT_FALSE(p.confident); IS(2, p.confidence_pct);
    IS(ST_ERR_ARG, infer_predict(z, NN_CLASSES + 1, 1.0f, &p));
}
static int8_t in[784], arena[ARENA_SIZE], w[46 * 784]; static int32_t bias[46], logits[46];
static void test_run_uses_model(void) {
    nn_layer_t l = {NN_DENSE_LOGITS, 1, 1, 784, 46, w, bias, 0}; nn_model_t m = {&l, 1, 784, 46, 1.0f};
    bias[5] = 1000; in[0] = 1;
    OK(infer_run(&m, in, arena, sizeof arena, logits)); IS(1000, logits[5]);
    m.n_classes = 3; IS(ST_ERR_MODEL, infer_run(&m, in, arena, sizeof arena, logits));
}
static void test_dwt_enable(void) {
    volatile uint32_t demcr = 0, ctrl = 0x40000000u, cyc = 55;
    OK(perf_dwt_init(&demcr, &ctrl, &cyc));
    TEST_ASSERT_EQUAL_HEX32(1u << 24, demcr); TEST_ASSERT_EQUAL_HEX32(0x40000001u, ctrl); TEST_ASSERT_EQUAL_UINT32(0, cyc);
}
static void test_cycles_with_wrap(void) {
    uint32_t us = 0;
    OK(perf_cycles_to_us(0, 84000000u, 84000000u, &us)); TEST_ASSERT_EQUAL_UINT32(1000000u, us);
    OK(perf_cycles_to_us(0xFFFFFFACu, 84u, 84000000u, &us)); TEST_ASSERT_EQUAL_UINT32(2, us);
    IS(ST_ERR_ARG, perf_cycles_to_us(0, 1, 0, &us));
}
static void test_stack_watermark(void) {
    static uint32_t s[64]; size_t n = 0;
    OK(perf_stack_paint(s, s + 64)); OK(perf_stack_unused(s, s + 64, &n)); TEST_ASSERT_EQUAL_size_t(256, n);
    s[40] = 1; OK(perf_stack_unused(s, s + 64, &n)); TEST_ASSERT_EQUAL_size_t(160, n);
    IS(ST_ERR_ARG, perf_stack_paint(s + 1, s));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_argmax);
    RUN_TEST(test_softmax_equal_scores);
    RUN_TEST(test_softmax_huge_values_do_not_overflow);
    RUN_TEST(test_softmax_known_ratio);
    RUN_TEST(test_predict_confident_and_unsure);
    RUN_TEST(test_run_uses_model);
    RUN_TEST(test_dwt_enable);
    RUN_TEST(test_cycles_with_wrap);
    RUN_TEST(test_stack_watermark);
    return UNITY_END();
}
