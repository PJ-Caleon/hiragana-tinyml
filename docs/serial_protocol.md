# Serial protocol (115200 8N1)

`AA 55 | TYPE | SEQ | LEN | PAYLOAD (0..64) | CRC_LO CRC_HI`

CRC-16/CCITT-FALSE (poly 0x1021, init 0xFFFF) over TYPE..PAYLOAD. "123456789" -> 0x29B1.

| TYPE | Dir | Payload | Reply |
|---|---|---|---|
| 01 CLEAR | PC→MCU | none | ACK |
| 02 STROKE | PC→MCU | flags (bit0 new stroke), x0 y0 x1 y1 … (0..255) | ACK |
| 03 SUBMIT | PC→MCU | flags (bit0 want scores) | RESULT, then SCORES if asked |
| 80 ACK | MCU→PC | none | |
| 81 RESULT | MCU→PC | class, percent, confident, codepoint LE16, romaji[4], microseconds LE32 | |
| 82 ERROR | MCU→PC | 1 CRC, 2 length, 3 type, 4 empty, 5 model, 6 overflow | |
| 83 SCORES | MCU→PC | 46 percentages | |

Flow control is stop-and-wait: the PC sends the next frame only after a reply, so at most one
71-byte frame is in flight (ring buffer: 128). Replies echo SEQ. Parser errors are answered with SEQ 0.
Golden frame (SUBMIT, seq 7, flags 1): `AA 55 03 07 01 01 9C B9`.
