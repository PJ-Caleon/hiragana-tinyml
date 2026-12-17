#include <string.h>
#include "unity.h"
#include "i2c.h"
#include "oled.h"
void setUp(void) {}
void tearDown(void) {}
#define OK(x) TEST_ASSERT_EQUAL_INT(ST_OK, (x))
#define IS(e, x) TEST_ASSERT_EQUAL_INT((e), (x))

static i2c_regs_t i2; static rcc_regs_t rcc; static gpio_regs_t gb;
static void test_i2c_pins(void) {
    memset(&rcc, 0, sizeof rcc); memset(&gb, 0, sizeof gb); gb.MODER = 0x280u;
    OK(i2c_gpio_init(&rcc, &gb));
    TEST_ASSERT_EQUAL_HEX32(0x280u | (2u << 12) | (2u << 14), gb.MODER);
    TEST_ASSERT_EQUAL_HEX32(3u << 6, gb.OTYPER); TEST_ASSERT_EQUAL_HEX32((1u << 12) | (1u << 14), gb.PUPDR);
    TEST_ASSERT_EQUAL_HEX32(0x44000000u, gb.AFR[0]);
    TEST_ASSERT_BITS_HIGH(1u << 1, rcc.AHB1ENR); TEST_ASSERT_BITS_HIGH(1u << 21, rcc.APB1ENR);
}
static void test_i2c_timing(void) {
    memset(&i2, 0, sizeof i2); OK(i2c_init(&i2, 42000000u));
    TEST_ASSERT_EQUAL_UINT32(42, i2.CR2 & 0x3F); TEST_ASSERT_EQUAL_UINT32(210, i2.CCR & 0xFFF);
    TEST_ASSERT_EQUAL_UINT32(43, i2.TRISE); TEST_ASSERT_BITS_HIGH(1u, i2.CR1);
}
static void test_i2c_write_outcomes(void) {
    static const uint8_t d[] = {0x12, 0x34};
    memset(&i2, 0, sizeof i2); i2.SR1 = 0x87;               /* SB ADDR BTF TXE */
    OK(i2c_write(&i2, 0x3C, 0x40, d, 2, 100)); TEST_ASSERT_EQUAL_HEX32(0x34, i2.DR); TEST_ASSERT_BITS_HIGH(1u << 9, i2.CR1);
    memset(&i2, 0, sizeof i2); IS(ST_ERR_TIMEOUT, i2c_write(&i2, 0x3C, 0, d, 2, 100)); TEST_ASSERT_BITS_HIGH(1u << 9, i2.CR1);
    memset(&i2, 0, sizeof i2); i2.SR1 = 0x401;              /* SB + NACK */
    IS(ST_ERR_BUS, i2c_write(&i2, 0x3C, 0, d, 2, 100)); TEST_ASSERT_BITS_HIGH(1u << 9, i2.CR1);
}
/* fake bus records everything */
static uint8_t cmds[256], data[2048]; static size_t nc, nd;
static status_t tx(void *ctx, uint8_t ctl, const uint8_t *d, size_t n) {
    (void)ctx; uint8_t *b = ctl ? data : cmds; size_t *k = ctl ? &nd : &nc;
    TEST_ASSERT_TRUE(ctl == 0x00 || ctl == 0x40); TEST_ASSERT_TRUE(*k + n <= (ctl ? sizeof data : sizeof cmds));
    memcpy(b + *k, d, n); *k += n; return ST_OK;
}
static oled_t o;
static void reset(uint8_t off) { OK(oled_init(&o, tx, NULL, off)); nc = nd = 0; }
static unsigned lit(void) { unsigned n = 0; for (size_t i = 0; i < sizeof o.fb; i++) n += (unsigned)__builtin_popcount(o.fb[i]); return n; }
static void test_init_sequence(void) {
    nc = 0; OK(oled_init(&o, tx, NULL, 0));
    TEST_ASSERT_TRUE(nc > 2); int pump = 0;
    for (size_t i = 0; i + 1 < nc; i++) pump |= cmds[i] == 0x8D && cmds[i + 1] == 0x14;
    TEST_ASSERT_TRUE(pump); TEST_ASSERT_EQUAL_HEX8(0xAF, cmds[nc - 1]);
    IS(ST_ERR_ARG, oled_init(&o, NULL, NULL, 0));
}
static void test_pixel_page_layout(void) {
    reset(0); OK(oled_clear(&o)); OK(oled_pixel(&o, 5, 10, true)); TEST_ASSERT_EQUAL_HEX8(1u << 2, o.fb[128 + 5]);
    OK(oled_pixel(&o, 5, 10, false)); TEST_ASSERT_EQUAL_UINT(0, lit());
    IS(ST_ERR_RANGE, oled_pixel(&o, 128, 0, true)); IS(ST_ERR_RANGE, oled_pixel(&o, 0, 64, true));
}
static void test_bitmap_bit_order_and_clipping(void) {
    static const uint16_t r[2] = {0x8000, 0x0001};
    reset(0); OK(oled_clear(&o)); OK(oled_bitmap(&o, 0, 0, r, 16, 2));
    TEST_ASSERT_EQUAL_HEX8(1, o.fb[0]); TEST_ASSERT_EQUAL_HEX8(2, o.fb[15]); TEST_ASSERT_EQUAL_UINT(2, lit());
    OK(oled_clear(&o)); OK(oled_bitmap(&o, 120, 63, r, 16, 2)); TEST_ASSERT_EQUAL_UINT(1, lit());
}
static void test_text_advances_8px(void) {
    reset(0); OK(oled_clear(&o)); OK(oled_text(&o, 0, 0, "A")); unsigned a = lit(); TEST_ASSERT_TRUE(a > 0);
    OK(oled_text(&o, 8, 0, "A")); TEST_ASSERT_EQUAL_UINT(2 * a, lit());
    IS(ST_ERR_ARG, oled_text(&o, 0, 0, NULL)); IS(ST_ERR_RANGE, oled_text(&o, 0, 0, "\x01"));
}
static void test_flush_pages_and_offset(void) {
    reset(2); OK(oled_clear(&o)); o.fb[1023] = 0x5A; OK(oled_flush(&o));
    TEST_ASSERT_EQUAL_size_t(1024, nd); TEST_ASSERT_EQUAL_HEX8(0x5A, data[1023]);
    TEST_ASSERT_EQUAL_size_t(24, nc); TEST_ASSERT_EQUAL_HEX8(0xB7, cmds[21]);
    TEST_ASSERT_EQUAL_HEX8(0x02, cmds[22]); TEST_ASSERT_EQUAL_HEX8(0x10, cmds[23]);
}
static void test_show_result(void) {
    reset(0); OK(oled_show_result(&o, 0, "a 99%", true)); TEST_ASSERT_TRUE(lit() > 0); TEST_ASSERT_EQUAL_size_t(1024, nd);
    unsigned sure = lit(); OK(oled_show_result(&o, 0, "a 99%", false)); TEST_ASSERT_TRUE(lit() > sure);
    IS(ST_ERR_RANGE, oled_show_result(&o, 46, "", true));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_i2c_pins);
    RUN_TEST(test_i2c_timing);
    RUN_TEST(test_i2c_write_outcomes);
    RUN_TEST(test_init_sequence);
    RUN_TEST(test_pixel_page_layout);
    RUN_TEST(test_bitmap_bit_order_and_clipping);
    RUN_TEST(test_text_advances_8px);
    RUN_TEST(test_flush_pages_and_offset);
    RUN_TEST(test_show_result);
    return UNITY_END();
}
