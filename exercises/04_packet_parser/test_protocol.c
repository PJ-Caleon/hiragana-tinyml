#include <string.h>
#include "unity.h"
#include "protocol.h"
void setUp(void) {}
void tearDown(void) {}
#define OK(x) TEST_ASSERT_EQUAL_INT(ST_OK, (x))
#define IS(e, x) TEST_ASSERT_EQUAL_INT((e), (x))

/* golden frame, also checked by the Python tests: SUBMIT seq=7 flags=1 */
static const uint8_t GOLD[] = {0xAA, 0x55, 0x03, 0x07, 0x01, 0x01, 0x9C, 0xB9};
static parser_t p; static packet_t out;
static status_t feed(const uint8_t *d, size_t n) {
    status_t s = ST_PENDING;
    for (size_t i = 0; i < n; i++) { s = parser_feed(&p, d[i], &out); if (i + 1 < n) IS(ST_PENDING, s); }
    return s;
}
static void test_crc_known_vector(void) {
    uint16_t crc = 0; OK(proto_crc16((const uint8_t *)"123456789", 9, &crc));
    TEST_ASSERT_EQUAL_HEX16(0x29B1, crc);
    OK(proto_crc16((const uint8_t *)"", 0, &crc)); TEST_ASSERT_EQUAL_HEX16(0xFFFF, crc);
}
static void test_parse_golden(void) {
    OK(parser_init(&p)); OK(feed(GOLD, sizeof GOLD));
    TEST_ASSERT_EQUAL_HEX8(PKT_SUBMIT, out.type); IS(7, out.seq); IS(1, out.len); IS(1, out.payload[0]);
}
static void test_encode_golden(void) {
    packet_t k = {.type = PKT_SUBMIT, .seq = 7, .len = 1, .payload = {1}};
    uint8_t buf[PROTO_MAX_FRAME]; size_t n = 0;
    OK(proto_encode(&k, buf, sizeof buf, &n));
    TEST_ASSERT_EQUAL_size_t(sizeof GOLD, n); TEST_ASSERT_EQUAL_HEX8_ARRAY(GOLD, buf, n);
}
static void test_max_payload_round_trip(void) {
    packet_t k = {.type = PKT_STROKE, .seq = 1, .len = 64};
    for (int i = 0; i < 64; i++) k.payload[i] = (uint8_t)(i * 3);
    uint8_t buf[PROTO_MAX_FRAME]; size_t n = 0;
    OK(proto_encode(&k, buf, sizeof buf, &n)); TEST_ASSERT_EQUAL_size_t(PROTO_MAX_FRAME, n);
    OK(parser_init(&p)); OK(feed(buf, n)); TEST_ASSERT_EQUAL_HEX8_ARRAY(k.payload, out.payload, 64);
}
static void test_encode_limits(void) {
    packet_t k = {.type = 1, .len = 65}; uint8_t buf[PROTO_MAX_FRAME]; size_t n;
    IS(ST_ERR_OVERFLOW, proto_encode(&k, buf, sizeof buf, &n));
    k.len = 4; IS(ST_ERR_OVERFLOW, proto_encode(&k, buf, 10, &n));
    IS(ST_ERR_ARG, proto_encode(NULL, buf, sizeof buf, &n));
}
static void test_resync_after_noise_and_repeated_sync0(void) {
    static const uint8_t junk[] = {0x00, 0x55, 0xAA, 0x13, 0xAA};
    OK(parser_init(&p)); IS(ST_PENDING, feed(junk, sizeof junk)); OK(feed(GOLD, sizeof GOLD));
}
static void test_corrupt_crc_then_recover(void) {
    uint8_t bad[sizeof GOLD]; memcpy(bad, GOLD, sizeof GOLD); bad[5] ^= 1;
    OK(parser_init(&p)); IS(ST_ERR_CRC, feed(bad, sizeof bad)); OK(feed(GOLD, sizeof GOLD));
}
static void test_oversize_length_rejected(void) {
    static const uint8_t h[] = {0xAA, 0x55, 0x02, 0x00, 65};
    OK(parser_init(&p)); IS(ST_ERR_OVERFLOW, feed(h, sizeof h)); OK(feed(GOLD, sizeof GOLD));
}
static void test_zero_length_frame(void) {
    packet_t k = {.type = PKT_CLEAR, .seq = 2, .len = 0}; uint8_t buf[PROTO_MAX_FRAME]; size_t n = 0;
    OK(proto_encode(&k, buf, sizeof buf, &n)); TEST_ASSERT_EQUAL_size_t(7, n);
    OK(parser_init(&p)); OK(feed(buf, n)); IS(0, out.len);
}
static void test_parser_null(void) { IS(ST_ERR_ARG, parser_init(NULL)); IS(ST_ERR_ARG, parser_feed(NULL, 0, &out)); }

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_crc_known_vector);
    RUN_TEST(test_parse_golden);
    RUN_TEST(test_encode_golden);
    RUN_TEST(test_max_payload_round_trip);
    RUN_TEST(test_encode_limits);
    RUN_TEST(test_resync_after_noise_and_repeated_sync0);
    RUN_TEST(test_corrupt_crc_then_recover);
    RUN_TEST(test_oversize_length_rejected);
    RUN_TEST(test_zero_length_frame);
    RUN_TEST(test_parser_null);
    return UNITY_END();
}
