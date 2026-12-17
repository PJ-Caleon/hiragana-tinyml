#include <string.h>
#include "unity.h"
#include "image.h"
void setUp(void) {}
void tearDown(void) {}
#define OK(x) TEST_ASSERT_EQUAL_INT(ST_OK, (x))
#define IS(e, x) TEST_ASSERT_EQUAL_INT((e), (x))

static canvas_t c;
static void test_clear_zeroes_every_pixel(void) {
    memset(&c, 0xAA, sizeof c);
    OK(image_clear(&c));
    TEST_ASSERT_EACH_EQUAL_UINT8(0, c.px, CANVAS_SIZE);
}
static void test_clear_null(void) { IS(ST_ERR_ARG, image_clear(NULL)); }
static void test_bounds_corners(void) {
    OK(image_in_bounds(0, 0)); OK(image_in_bounds(63, 63));
    IS(ST_ERR_RANGE, image_in_bounds(-1, 0)); IS(ST_ERR_RANGE, image_in_bounds(0, -1));
    IS(ST_ERR_RANGE, image_in_bounds(64, 0)); IS(ST_ERR_RANGE, image_in_bounds(0, 64));
}
static void test_index_is_row_major(void) {
    size_t i = 0;
    OK(image_index(3, 2, &i)); TEST_ASSERT_EQUAL_size_t(131, i);
    OK(image_index(63, 63, &i)); TEST_ASSERT_EQUAL_size_t(4095, i);
}
static void test_index_rejects_bad_input(void) {
    size_t i = 7;
    IS(ST_ERR_RANGE, image_index(64, 0, &i)); TEST_ASSERT_EQUAL_size_t(7, i);
    IS(ST_ERR_ARG, image_index(0, 0, NULL));
}
static void test_set_then_get(void) {
    uint8_t v = 0; memset(&c, 0, sizeof c);
    OK(image_set(&c, 5, 9, 200)); TEST_ASSERT_EQUAL_UINT8(200, c.px[9 * 64 + 5]);
    OK(image_get(&c, 5, 9, &v)); TEST_ASSERT_EQUAL_UINT8(200, v);
}
static void test_set_out_of_range_changes_nothing(void) {
    memset(&c, 0, sizeof c);
    IS(ST_ERR_RANGE, image_set(&c, 64, 1, 255)); /* would wrap to the next row */
    TEST_ASSERT_EACH_EQUAL_UINT8(0, c.px, CANVAS_SIZE);
}
static void test_get_set_null(void) {
    uint8_t v;
    IS(ST_ERR_ARG, image_set(NULL, 0, 0, 1)); IS(ST_ERR_ARG, image_get(NULL, 0, 0, &v));
    IS(ST_ERR_ARG, image_get(&c, 0, 0, NULL));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_clear_zeroes_every_pixel);
    RUN_TEST(test_clear_null);
    RUN_TEST(test_bounds_corners);
    RUN_TEST(test_index_is_row_major);
    RUN_TEST(test_index_rejects_bad_input);
    RUN_TEST(test_set_then_get);
    RUN_TEST(test_set_out_of_range_changes_nothing);
    RUN_TEST(test_get_set_null);
    return UNITY_END();
}
