/* Provided infrastructure test: should pass before you write anything. */
#include "unity.h"
#include "nn.h"
void setUp(void) {}
void tearDown(void) {}
static void test_dense_requantizes_and_clamps(void) {
    static const int8_t w0[4] = {1, 0, 0, 100}, w1[4] = {1, 0, 0, 1};
    static const int32_t b[2] = {-5, 0};
    static const nn_layer_t l[] = {{NN_DENSE_RELU, 1, 1, 2, 2, w0, b, 1 << 23},
                                   {NN_DENSE_LOGITS, 1, 1, 2, 2, w1, b, 0}};
    static const nn_model_t m = {l, 2, 2, 2, 1.0f};
    int8_t in[2] = {25, 100}, arena[8]; int32_t out[2];
    TEST_ASSERT_EQUAL_INT(ST_OK, nn_run(&m, in, arena, 4, out));
    TEST_ASSERT_EQUAL_INT32(10 - 5, out[0]);   /* (25-5)/2 = 10 */
    TEST_ASSERT_EQUAL_INT32(127, out[1]);      /* 100*100/2 clamps */
}
static void test_conv_pool(void) {
    static const int8_t w[9] = {0, 0, 0, 0, 1, 0, 0, 0, 0}, id[1] = {1};
    static const int32_t b[1] = {0};
    static const nn_layer_t l[] = {{NN_CONV3_RELU_POOL2, 2, 2, 1, 1, w, b, 1 << 24},
                                   {NN_DENSE_LOGITS, 1, 1, 1, 1, id, b, 0}};
    static const nn_model_t m = {l, 2, 4, 1, 1.0f};
    int8_t in[4] = {3, 9, 4, 1}, arena[2]; int32_t out[1];
    TEST_ASSERT_EQUAL_INT(ST_OK, nn_run(&m, in, arena, 1, out));
    TEST_ASSERT_EQUAL_INT32(9, out[0]);
}
int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_dense_requantizes_and_clamps);
    RUN_TEST(test_conv_pool);
    return UNITY_END();
}
