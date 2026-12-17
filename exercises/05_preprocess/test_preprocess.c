#include <string.h>
#include "unity.h"
#include "preprocess.h"
void setUp(void) {}
void tearDown(void) {}
#define OK(x) TEST_ASSERT_EQUAL_INT(ST_OK, (x))
#define IS(e, x) TEST_ASSERT_EQUAL_INT((e), (x))

static canvas_t c; static rect_t box; static uint8_t dst[MODEL_INPUT]; static int8_t in[MODEL_INPUT];
static void fill(int x0, int y0, int w, int h, uint8_t v) {
    for (int y = y0; y < y0 + h; y++) for (int x = x0; x < x0 + w; x++) c.px[y * 64 + x] = v;
}
static void blank(void) { memset(&c, 0, sizeof c); }
static void test_bbox_two_pixels(void) {
    blank(); fill(10, 20, 1, 1, 255); fill(30, 25, 1, 1, 255); OK(pp_bbox(&c, &box));
    IS(10, box.x); IS(20, box.y); IS(21, box.w); IS(6, box.h);
}
static void test_bbox_ignores_faint_noise_and_reports_empty(void) {
    blank(); fill(0, 0, 1, 1, INK_THRESHOLD - 1); IS(ST_ERR_EMPTY, pp_bbox(&c, &box));
    fill(63, 63, 1, 1, INK_THRESHOLD); OK(pp_bbox(&c, &box)); IS(63, box.x); IS(1, box.w);
    IS(ST_ERR_ARG, pp_bbox(NULL, &box));
}
static void test_fit_keeps_aspect(void) {
    int w, h;
    OK(pp_fit(48, 24, &w, &h)); IS(24, w); IS(12, h);
    OK(pp_fit(10, 30, &w, &h)); IS(8, w); IS(24, h);
    OK(pp_fit(64, 1, &w, &h)); IS(24, w); IS(1, h);       /* never collapses to 0 */
    OK(pp_fit(5, 5, &w, &h)); IS(24, w); IS(24, h);       /* small drawings scale up */
    IS(ST_ERR_ARG, pp_fit(0, 3, &w, &h));
}
static void test_resize_centres_and_averages(void) {
    blank(); fill(0, 0, 24, 48, 255); memset(dst, 9, sizeof dst);
    OK(pp_resize(&c, (rect_t){0, 0, 48, 48}, dst, 24, 24));
    TEST_ASSERT_EQUAL_UINT8(0, dst[0]);                    /* margin */
    TEST_ASSERT_EQUAL_UINT8(255, dst[2 * 28 + 2]);         /* left half ink */
    TEST_ASSERT_EQUAL_UINT8(0, dst[2 * 28 + 25]);          /* right half paper */
}
static void test_resize_area_average(void) {
    blank(); fill(0, 0, 1, 2, 200);                        /* 2 of 4 pixels */
    OK(pp_resize(&c, (rect_t){0, 0, 48, 48}, dst, 24, 24));
    TEST_ASSERT_EQUAL_UINT8(100, dst[2 * 28 + 2]);
}
static void test_resize_invalid(void) {
    IS(ST_ERR_RANGE, pp_resize(&c, (rect_t){60, 0, 10, 10}, dst, 24, 24));
    IS(ST_ERR_RANGE, pp_resize(&c, (rect_t){0, 0, 10, 10}, dst, 29, 24));
}
static void test_normalize(void) {
    static const uint8_t s[4] = {0, 50, 100, 200}; int8_t d[4];
    OK(pp_normalize(s, 4, d));
    static const int8_t e[4] = {0, 31, 63, 127}; TEST_ASSERT_EQUAL_INT8_ARRAY(e, d, 4);
    static const uint8_t z[4] = {0}; IS(ST_ERR_EMPTY, pp_normalize(z, 4, d));
}
static void test_pipeline_is_position_and_scale_tolerant(void) {
    static int8_t a[MODEL_INPUT];
    blank(); fill(2, 2, 12, 12, 255); OK(preprocess(&c, a));
    blank(); fill(20, 30, 24, 24, 255); OK(preprocess(&c, in));
    TEST_ASSERT_EQUAL_INT8_ARRAY(a, in, MODEL_INPUT);
    TEST_ASSERT_EQUAL_INT8(127, in[14 * 28 + 14]); TEST_ASSERT_EQUAL_INT8(0, in[0]);
}
static void test_pipeline_empty_canvas(void) { blank(); IS(ST_ERR_EMPTY, preprocess(&c, in)); }

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_bbox_two_pixels);
    RUN_TEST(test_bbox_ignores_faint_noise_and_reports_empty);
    RUN_TEST(test_fit_keeps_aspect);
    RUN_TEST(test_resize_centres_and_averages);
    RUN_TEST(test_resize_area_average);
    RUN_TEST(test_resize_invalid);
    RUN_TEST(test_normalize);
    RUN_TEST(test_pipeline_is_position_and_scale_tolerant);
    RUN_TEST(test_pipeline_empty_canvas);
    return UNITY_END();
}
