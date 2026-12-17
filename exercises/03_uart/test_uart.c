#include <string.h>
#include "unity.h"
#include "uart.h"
#include "ring.h"
void setUp(void) {}
void tearDown(void) {}
#define OK(x) TEST_ASSERT_EQUAL_INT(ST_OK, (x))
#define IS(e, x) TEST_ASSERT_EQUAL_INT((e), (x))

static usart_regs_t u; static gpio_regs_t g; static rcc_regs_t rcc;
static void zero(void) { memset(&u, 0, sizeof u); memset(&g, 0, sizeof g); memset(&rcc, 0, sizeof rcc); }
static void test_gpio_sets_af7_without_touching_swd_pins(void) {
    zero(); g.MODER = 0xA8000000u; rcc.AHB1ENR = 1u << 1; OK(uart_gpio_init(&rcc, &g));
    TEST_ASSERT_EQUAL_HEX32(0xA8000000u | (2u << 18) | (2u << 20), g.MODER);
    TEST_ASSERT_EQUAL_HEX32(0x770u, g.AFR[1]);
    TEST_ASSERT_EQUAL_HEX32((1u << 0) | (1u << 1), rcc.AHB1ENR);
    TEST_ASSERT_BITS_HIGH(1u << 4, rcc.APB2ENR);
}
static void test_init_115200(void) {
    zero(); OK(uart_init(&u, 84000000u, 115200u));
    TEST_ASSERT_EQUAL_UINT32(729, u.BRR);
    TEST_ASSERT_BITS_HIGH((1u << 13) | (1u << 3) | (1u << 2), u.CR1);
    TEST_ASSERT_BITS_LOW(1u << 12, u.CR1);
}
static void test_init_rejects_bad_args(void) {
    IS(ST_ERR_ARG, uart_init(NULL, 1, 1)); IS(ST_ERR_ARG, uart_init(&u, 84000000u, 0));
}
static void test_write_when_ready(void) {
    zero(); u.SR = 1u << 7; OK(uart_write_byte(&u, 0x5A, 10)); TEST_ASSERT_EQUAL_HEX32(0x5A, u.DR);
}
static void test_write_times_out(void) {
    zero(); IS(ST_ERR_TIMEOUT, uart_write_byte(&u, 1, 100)); TEST_ASSERT_EQUAL_HEX32(0, u.DR);
}
static void test_write_buffer(void) {
    static const uint8_t d[] = {1, 2, 3}; zero(); u.SR = 1u << 7;
    OK(uart_write(&u, d, 3, 10)); TEST_ASSERT_EQUAL_HEX32(3, u.DR);
    OK(uart_write(&u, d, 0, 10)); IS(ST_ERR_ARG, uart_write(&u, NULL, 1, 10));
}
static void test_read_states(void) {
    uint8_t b = 0; zero(); IS(ST_PENDING, uart_read_byte(&u, &b));
    u.SR = 1u << 5; u.DR = 0x42; OK(uart_read_byte(&u, &b)); TEST_ASSERT_EQUAL_HEX8(0x42, b);
    for (unsigned bit = 1; bit <= 3; bit++) { u.SR = (1u << 5) | (1u << bit); IS(ST_ERR_BUS, uart_read_byte(&u, &b)); }
}
static ring_t r;
static void test_ring_fifo_and_empty(void) {
    uint8_t b; OK(ring_init(&r)); IS(ST_ERR_EMPTY, ring_pop(&r, &b));
    OK(ring_push(&r, 1)); OK(ring_push(&r, 2));
    OK(ring_pop(&r, &b)); TEST_ASSERT_EQUAL_UINT8(1, b);
    OK(ring_pop(&r, &b)); TEST_ASSERT_EQUAL_UINT8(2, b);
}
static void test_ring_full_keeps_old_data(void) {
    uint8_t b; OK(ring_init(&r));
    for (unsigned i = 0; i < RING_CAP; i++) OK(ring_push(&r, (uint8_t)i));
    IS(ST_ERR_OVERFLOW, ring_push(&r, 0xFF));
    for (unsigned i = 0; i < RING_CAP; i++) { OK(ring_pop(&r, &b)); TEST_ASSERT_EQUAL_UINT8(i, b); }
}
static void test_ring_survives_index_wrap(void) {
    uint8_t b; OK(ring_init(&r)); r.head = r.tail = 65530;
    for (int i = 0; i < 20; i++) OK(ring_push(&r, (uint8_t)i));
    for (int i = 0; i < 20; i++) { OK(ring_pop(&r, &b)); TEST_ASSERT_EQUAL_UINT8(i, b); }
    IS(ST_ERR_EMPTY, ring_pop(&r, &b));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_gpio_sets_af7_without_touching_swd_pins);
    RUN_TEST(test_init_115200);
    RUN_TEST(test_init_rejects_bad_args);
    RUN_TEST(test_write_when_ready);
    RUN_TEST(test_write_times_out);
    RUN_TEST(test_write_buffer);
    RUN_TEST(test_read_states);
    RUN_TEST(test_ring_fifo_and_empty);
    RUN_TEST(test_ring_full_keeps_old_data);
    RUN_TEST(test_ring_survives_index_wrap);
    return UNITY_END();
}
