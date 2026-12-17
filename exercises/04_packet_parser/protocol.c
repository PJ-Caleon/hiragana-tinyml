/* EXERCISE 04_packet_parser — write your code here.
 * Contract: protocol.h. Lessons and hints: README.md in this folder. */
#include "protocol.h"

status_t proto_crc16(const uint8_t *data, size_t n, uint16_t *crc) {
    /* TODO: implement proto_crc16 (see protocol.h) */
    (void)data; (void)n; (void)crc;
    return ST_TODO;
}

status_t parser_init(parser_t *p) {
    /* TODO: implement parser_init (see protocol.h) */
    (void)p;
    return ST_TODO;
}

status_t parser_feed(parser_t *p, uint8_t byte, packet_t *out) {
    /* TODO: implement parser_feed (see protocol.h) */
    (void)p; (void)byte; (void)out;
    return ST_TODO;
}

status_t proto_encode(const packet_t *pkt, uint8_t *buf, size_t cap, size_t *len) {
    /* TODO: implement proto_encode (see protocol.h) */
    (void)pkt; (void)buf; (void)cap; (void)len;
    return ST_TODO;
}
