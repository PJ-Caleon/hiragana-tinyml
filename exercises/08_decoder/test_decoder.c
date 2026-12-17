#include <string.h>
#include "unity.h"
#include "decoder.h"
void setUp(void) {}
void tearDown(void) {}
#define OK(x) TEST_ASSERT_EQUAL_INT(ST_OK, (x))
#define IS(e, x) TEST_ASSERT_EQUAL_INT((e), (x))

static void test_codepoint_spots(void) {
    static const struct { int id; uint16_t cp; } e[] = {{0,0x3042},{5,0x304B},{11,0x3057},{17,0x3064},{44,0x3092},{45,0x3093}};
    for (int i = 0; i < 6; i++) { uint16_t cp = 0; OK(decode_codepoint((size_t)e[i].id, &cp)); TEST_ASSERT_EQUAL_HEX16(e[i].cp, cp); }
}
static void test_codepoints_follow_gojuon_order(void) {
    uint16_t prev = 0x3041, cp = 0;
    for (size_t i = 0; i < 46; i++) { OK(decode_codepoint(i, &cp)); TEST_ASSERT_TRUE(cp > prev && cp <= 0x3093); prev = cp; }
}
static void test_romaji_all_classes(void) {
    static const char *const e = "a i u e o ka ki ku ke ko sa shi su se so ta chi tsu te to na ni nu ne no ha hi fu he ho ma mi mu me mo ya yu yo ra ri ru re ro wa wo n ";
    char all[256] = ""; const char *r;
    for (size_t i = 0; i < 46; i++) { OK(decode_romaji(i, &r)); strcat(all, r); strcat(all, " "); }
    TEST_ASSERT_EQUAL_STRING(e, all);
}
static void test_out_of_range(void) {
    uint16_t cp; const char *r;
    IS(ST_ERR_RANGE, decode_codepoint(46, &cp)); IS(ST_ERR_RANGE, decode_romaji(46, &r));
    IS(ST_ERR_ARG, decode_codepoint(0, NULL));
}
static void test_format(void) {
    char b[16]; prediction_t p = {5, 93, true};
    OK(decode_format(&p, b, sizeof b)); TEST_ASSERT_EQUAL_STRING("ka 93%", b);
    p.confident = false; p.confidence_pct = 41; OK(decode_format(&p, b, sizeof b)); TEST_ASSERT_EQUAL_STRING("? ka 41%", b);
    IS(ST_ERR_OVERFLOW, decode_format(&p, b, 8)); IS(ST_ERR_ARG, decode_format(NULL, b, 8));
}
static void test_result_packet(void) {
    prediction_t p = {5, 93, true}; packet_t k;
    OK(decode_result_packet(&p, 0x01020304u, 9, &k));
    static const uint8_t e[13] = {5, 93, 1, 0x4B, 0x30, 'k', 'a', 0, 0, 4, 3, 2, 1};
    IS(PKT_RESULT, k.type); IS(9, k.seq); IS(13, k.len); TEST_ASSERT_EQUAL_HEX8_ARRAY(e, k.payload, 13);
    p.class_id = 46; IS(ST_ERR_RANGE, decode_result_packet(&p, 0, 0, &k));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_codepoint_spots);
    RUN_TEST(test_codepoints_follow_gojuon_order);
    RUN_TEST(test_romaji_all_classes);
    RUN_TEST(test_out_of_range);
    RUN_TEST(test_format);
    RUN_TEST(test_result_packet);
    return UNITY_END();
}
