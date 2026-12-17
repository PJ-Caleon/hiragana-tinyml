/* Wire format: AA 55 | TYPE | SEQ | LEN | PAYLOAD[LEN] | CRC_LO | CRC_HI
 * CRC-16/CCITT-FALSE over TYPE..PAYLOAD. See docs/serial_protocol.md */
#ifndef PROTOCOL_H
#define PROTOCOL_H
#include <stddef.h>
#include <stdint.h>
#include "status.h"
#define PROTO_SYNC0 0xAAu
#define PROTO_SYNC1 0x55u
#define PROTO_MAX_PAYLOAD 64u
#define PROTO_MAX_FRAME (PROTO_MAX_PAYLOAD + 7u)

enum { PKT_CLEAR = 0x01, PKT_STROKE = 0x02, PKT_SUBMIT = 0x03,
       PKT_ACK = 0x80, PKT_RESULT = 0x81, PKT_ERROR = 0x82, PKT_SCORES = 0x83 };
enum { PROTO_E_CRC = 1, PROTO_E_LEN, PROTO_E_TYPE, PROTO_E_EMPTY,
       PROTO_E_MODEL, PROTO_E_OVERFLOW };

typedef struct { uint8_t type, seq, len; uint8_t payload[PROTO_MAX_PAYLOAD]; } packet_t;
typedef struct { uint8_t state, index; uint16_t crc_rx; packet_t pkt; } parser_t;

status_t proto_crc16(const uint8_t *data, size_t n, uint16_t *crc);
status_t parser_init(parser_t *p);
/* Feed one byte. ST_PENDING: need more. ST_OK: *out filled.
 * ST_ERR_OVERFLOW: LEN > 64. ST_ERR_CRC: bad checksum.
 * After ANY result the parser is ready to find the next frame. */
status_t parser_feed(parser_t *p, uint8_t byte, packet_t *out);
status_t proto_encode(const packet_t *pkt, uint8_t *buf, size_t cap, size_t *len);
#endif
