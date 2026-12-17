#include <string.h>
#include "unity.h"
#include "model_check.h"
void setUp(void) {}
void tearDown(void) {}
#define OK(x) TEST_ASSERT_EQUAL_INT(ST_OK, (x))
#define IS(e, x) TEST_ASSERT_EQUAL_INT((e), (x))

static const nn_layer_t good[] = {
    {NN_CONV3_RELU_POOL2, 28, 28, 1, 8, 0, 0, 0},  {NN_CONV3_RELU_POOL2, 14, 14, 8, 16, 0, 0, 0},
    {NN_CONV3_RELU_POOL2, 7, 7, 16, 32, 0, 0, 0},  {NN_DENSE_RELU, 1, 1, 288, 128, 0, 0, 0},
    {NN_DENSE_LOGITS, 1, 1, 128, 46, 0, 0, 0}};
static nn_layer_t l[5];
static nn_model_t model(void) { memcpy(l, good, sizeof l); return (nn_model_t){l, 5, 784, 46, 1.0f}; }
static void test_arena_required(void) {
    nn_model_t m = model(); size_t n = 0;
    OK(model_arena_required(&m, &n)); TEST_ASSERT_EQUAL_size_t(1568, n);
    IS(ST_ERR_ARG, model_arena_required(NULL, &n));
}
static void test_good_model_exact_fit(void) { nn_model_t m = model(); OK(model_check(&m, 3136)); }
static void test_arena_one_byte_short(void) { nn_model_t m = model(); IS(ST_ERR_MODEL, model_check(&m, 3135)); }
static void test_broken_chain(void) { nn_model_t m = model(); l[3].in_c = 289; IS(ST_ERR_MODEL, model_check(&m, 4096)); }
static void test_wrong_classes(void) { nn_model_t m = model(); m.n_classes = 10; IS(ST_ERR_MODEL, model_check(&m, 4096)); }
static void test_wrong_input(void) { nn_model_t m = model(); m.input_size = 100; IS(ST_ERR_MODEL, model_check(&m, 4096)); }
static void test_missing_logits_layer(void) { nn_model_t m = model(); m.n_layers = 4; IS(ST_ERR_MODEL, model_check(&m, 4096)); }
static void test_no_layers_or_null(void) {
    nn_model_t m = model(); m.n_layers = 0; IS(ST_ERR_MODEL, model_check(&m, 4096));
    IS(ST_ERR_ARG, model_check(NULL, 4096));
}
static void test_input_check(void) {
    static int8_t in[784];
    IS(ST_ERR_EMPTY, model_input_check(in, 784));
    in[783] = 127; OK(model_input_check(in, 784));
    IS(ST_ERR_ARG, model_input_check(in, 783)); IS(ST_ERR_ARG, model_input_check(NULL, 784));
    in[0] = -1; IS(ST_ERR_RANGE, model_input_check(in, 784));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_arena_required);
    RUN_TEST(test_good_model_exact_fit);
    RUN_TEST(test_arena_one_byte_short);
    RUN_TEST(test_broken_chain);
    RUN_TEST(test_wrong_classes);
    RUN_TEST(test_wrong_input);
    RUN_TEST(test_missing_logits_layer);
    RUN_TEST(test_no_layers_or_null);
    RUN_TEST(test_input_check);
    return UNITY_END();
}
