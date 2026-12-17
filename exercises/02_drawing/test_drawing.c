#include <string.h>
#include "unity.h"
#include "drawing.h"
void setUp(void) {}
void tearDown(void) {}
#define OK(x) TEST_ASSERT_EQUAL_INT(ST_OK, (x))
#define IS(e, x) TEST_ASSERT_EQUAL_INT((e), (x))

static canvas_t c; static pen_t pen;
static unsigned ink(void) { unsigned n = 0; for (int i = 0; i < CANVAS_SIZE; i++) n += c.px[i] != 0; return n; }
#define PX(x, y) c.px[(y) * 64 + (x)]
static void blank(void) { memset(&c, 0, sizeof c); memset(&pen, 0, sizeof pen); }
static void test_coord_ends_and_rounding(void) {
    int v = -1;
    OK(coord_to_canvas(0, &v)); IS(0, v);   OK(coord_to_canvas(255, &v)); IS(63, v);
    OK(coord_to_canvas(128, &v)); IS(32, v); OK(coord_to_canvas(3, &v)); IS(1, v);
    IS(ST_ERR_ARG, coord_to_canvas(1, NULL));
}
static void test_dot_is_3x3(void) {
    blank(); OK(draw_dot(&c, 10, 10)); TEST_ASSERT_EQUAL_UINT(9, ink());
    TEST_ASSERT_EQUAL_UINT8(255, PX(9, 9)); TEST_ASSERT_EQUAL_UINT8(255, PX(11, 11));
}
static void test_dot_clips_at_corner(void) {
    blank(); OK(draw_dot(&c, 63, 63)); TEST_ASSERT_EQUAL_UINT(4, ink());
    IS(ST_ERR_RANGE, draw_dot(&c, 64, 0)); IS(ST_ERR_ARG, draw_dot(NULL, 0, 0));
}
static void test_line_horizontal(void) {
    blank(); OK(draw_line(&c, 10, 20, 30, 20)); TEST_ASSERT_EQUAL_UINT(23 * 3, ink());
}
static void test_line_has_no_gaps_in_any_direction(void) {
    static const int e[4][4] = {{5,5,40,17}, {40,17,5,5}, {8,50,20,3}, {20,3,8,50}};
    for (int k = 0; k < 4; k++) {
        blank(); OK(draw_line(&c, e[k][0], e[k][1], e[k][2], e[k][3]));
        int dx = e[k][2] - e[k][0], dy = e[k][3] - e[k][1];
        int steep = (dy < 0 ? -dy : dy) > (dx < 0 ? -dx : dx);
        int a = steep ? e[k][1] : e[k][0], b = steep ? e[k][3] : e[k][2];
        for (int m = a < b ? a : b; m <= (a < b ? b : a); m++) {
            int found = 0;
            for (int n = 0; n < 64; n++) found |= steep ? PX(n, m) : PX(m, n);
            TEST_ASSERT_TRUE(found);
        }
        TEST_ASSERT_EQUAL_UINT8(255, PX(e[k][0], e[k][1]));
        TEST_ASSERT_EQUAL_UINT8(255, PX(e[k][2], e[k][3]));
    }
}
static void test_line_single_point_and_bad_end(void) {
    blank(); OK(draw_line(&c, 4, 4, 4, 4)); TEST_ASSERT_EQUAL_UINT(9, ink());
    IS(ST_ERR_RANGE, draw_line(&c, 0, 0, 100, 0));
}
static void test_points_join_across_packets(void) {
    static const uint8_t a[] = {0, 128}, b[] = {255, 128};
    blank(); OK(drawing_add_points(&c, &pen, a, 1, true));
    OK(drawing_add_points(&c, &pen, b, 1, false));
    TEST_ASSERT_EQUAL_UINT8(255, PX(32, 32));
}
static void test_new_stroke_lifts_pen(void) {
    static const uint8_t a[] = {0, 128}, b[] = {255, 128};
    blank(); OK(drawing_add_points(&c, &pen, a, 1, true));
    OK(drawing_add_points(&c, &pen, b, 1, true));
    TEST_ASSERT_EQUAL_UINT8(0, PX(32, 32));
}
static void test_reset_clears_canvas_and_pen(void) {
    blank(); c.px[100] = 9; pen.pen_down = true;
    OK(drawing_reset(&c, &pen)); TEST_ASSERT_EQUAL_UINT(0, ink()); TEST_ASSERT_FALSE(pen.pen_down);
}
static void test_add_points_invalid(void) {
    static const uint8_t a[] = {1, 1};
    IS(ST_ERR_ARG, drawing_add_points(&c, &pen, NULL, 1, true));
    IS(ST_ERR_ARG, drawing_add_points(&c, NULL, a, 1, true));
    IS(ST_ERR_EMPTY, drawing_add_points(&c, &pen, a, 0, true));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_coord_ends_and_rounding);
    RUN_TEST(test_dot_is_3x3);
    RUN_TEST(test_dot_clips_at_corner);
    RUN_TEST(test_line_horizontal);
    RUN_TEST(test_line_has_no_gaps_in_any_direction);
    RUN_TEST(test_line_single_point_and_bad_end);
    RUN_TEST(test_points_join_across_packets);
    RUN_TEST(test_new_stroke_lifts_pen);
    RUN_TEST(test_reset_clears_canvas_and_pen);
    RUN_TEST(test_add_points_invalid);
    return UNITY_END();
}
