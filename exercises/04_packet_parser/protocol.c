/* EXERCISE 04_packet_parser — implementation.
 * Contract: protocol.h. Lessons and hints: README.md in this folder. */
#include "protocol.h"

enum { S_SYNC0, S_SYNC1, S_TYPE, S_SEQ, S_LEN, S_PAYLOAD, S_CRC_LO, S_CRC_HI };

static uint16_t crc_step(uint16_t crc, uint8_t b) {
    crc ^= (uint16_t)(b << 8);
    for (int i = 0; i < 8; i++)
        crc = (crc & 0x8000u) ? (uint16_t)((crc << 1) ^ 0x1021u) : (uint16_t)(crc << 1);
    return crc;
}

static uint16_t packet_crc(const packet_t *p) {
    uint16_t crc = 0xFFFFu;
    crc = crc_step(crc, p->type);
    crc = crc_step(crc, p->seq);
    crc = crc_step(crc, p->len);
    for (unsigned i = 0; i < p->len; i++) crc = crc_step(crc, p->payload[i]);
    return crc;
}

status_t proto_crc16(const uint8_t *data, size_t n, uint16_t *crc) {
    if (!crc || (!data && n)) return ST_ERR_ARG;
    uint16_t c = 0xFFFFu;
    for (size_t i = 0; i < n; i++) c = crc_step(c, data[i]);
    *crc = c;
    return ST_OK;
}

status_t parser_init(parser_t *p) {
    if (!p) return ST_ERR_ARG;
    *p = (parser_t){0};
    return ST_OK;
}

status_t parser_feed(parser_t *p, uint8_t byte, packet_t *out) {
    if (!p || !out) return ST_ERR_ARG;
    switch (p->state) {
    case S_SYNC0:
        if (byte == PROTO_SYNC0) p->state = S_SYNC1;
        break;
    case S_SYNC1:
        p->state = byte == PROTO_SYNC1 ? S_TYPE : byte == PROTO_SYNC0 ? S_SYNC1 : S_SYNC0;
        break;
    case S_TYPE:
        p->pkt.type = byte;
        p->state = S_SEQ;
        break;
    case S_SEQ:
        p->pkt.seq = byte;
        p->state = S_LEN;
        break;
    case S_LEN:
        if (byte > PROTO_MAX_PAYLOAD) {
            p->state = S_SYNC0;
            return ST_ERR_OVERFLOW;
        }
        p->pkt.len = byte;
        p->index = 0;
        p->state = byte ? S_PAYLOAD : S_CRC_LO;
        break;
    case S_PAYLOAD:
        p->pkt.payload[p->index++] = byte;
        if (p->index == p->pkt.len) p->state = S_CRC_LO;
        break;
    case S_CRC_LO:
        p->crc_rx = byte;
        p->state = S_CRC_HI;
        break;
    default:
        p->crc_rx |= (uint16_t)(byte << 8);
        p->state = S_SYNC0;
        if (p->crc_rx != packet_crc(&p->pkt)) return ST_ERR_CRC;
        *out = p->pkt;
        return ST_OK;
    }
    return ST_PENDING;
}

status_t proto_encode(const packet_t *pkt, uint8_t *buf, size_t cap, size_t *len) {
    if (!pkt || !buf || !len) return ST_ERR_ARG;
    if (pkt->len > PROTO_MAX_PAYLOAD || cap < (size_t)pkt->len + 7) return ST_ERR_OVERFLOW;
    size_t n = 0;
    buf[n++] = PROTO_SYNC0;
    buf[n++] = PROTO_SYNC1;
    buf[n++] = pkt->type;
    buf[n++] = pkt->seq;
    buf[n++] = pkt->len;
    for (unsigned i = 0; i < pkt->len; i++) buf[n++] = pkt->payload[i];
    uint16_t crc = packet_crc(pkt);
    buf[n++] = (uint8_t)crc;
    buf[n++] = (uint8_t)(crc >> 8);
    *len = n;
    return ST_OK;
}
