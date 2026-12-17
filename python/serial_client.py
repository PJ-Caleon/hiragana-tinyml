"""Wire protocol + stop-and-wait client. No recognition happens here."""
import binascii
import struct

CLEAR, STROKE, SUBMIT = 0x01, 0x02, 0x03
ACK, RESULT, ERROR, SCORES = 0x80, 0x81, 0x82, 0x83
ERRORS = {1: "bad CRC", 2: "bad length", 3: "unknown type", 4: "empty drawing",
          5: "model problem", 6: "frame too long"}
MAX_POINTS = 31                                   # (64 - 1 flag byte) // 2


class ProtocolError(Exception):
    pass


def encode(ptype, seq, payload=b""):
    if len(payload) > 64:
        raise ProtocolError("payload too long")
    body = bytes([ptype, seq & 0xFF, len(payload)]) + payload
    return b"\xAA\x55" + body + struct.pack("<H", binascii.crc_hqx(body, 0xFFFF))


def read_packet(port):
    """port.read(n) must return b'' on timeout (pyserial does)."""
    def take(n):
        data = port.read(n)
        if len(data) != n:
            raise ProtocolError("timeout: no reply from board")
        return data

    previous, skipped = b"", 0
    while True:                                   # hunt for AA 55, bounded
        current = take(1)
        if previous == b"\xAA" and current == b"\x55":
            break
        previous, skipped = current, skipped + 1
        if skipped > 512:
            raise ProtocolError("no frame header (wrong baud rate?)")
    head = take(3)
    if head[2] > 64:
        raise ProtocolError("bad length from board")
    payload = take(head[2])
    (crc,) = struct.unpack("<H", take(2))
    if crc != binascii.crc_hqx(head + payload, 0xFFFF):
        raise ProtocolError("corrupt reply (CRC)")
    return head[0], head[1], payload


def parse_result(p):
    if len(p) != 13:
        raise ProtocolError("bad RESULT length")
    cls, pct, sure, cp, romaji, us = struct.unpack("<BBBH4sI", p)
    return {"class": cls, "percent": pct, "confident": bool(sure), "kana": chr(cp),
            "romaji": romaji.rstrip(b"\0").decode("ascii", "replace"), "us": us}


class Board:
    def __init__(self, port):
        self.port, self.seq = port, 0

    def _ask(self, ptype, payload, expect):
        self.seq = (self.seq + 1) & 0xFF
        self.port.write(encode(ptype, self.seq, payload))
        rtype, seq, data = read_packet(self.port)
        if rtype == ERROR:
            raise ProtocolError("board says: " + ERRORS.get(data[0] if data else 0, "error"))
        if rtype != expect or seq != self.seq:
            raise ProtocolError("unexpected reply")
        return data

    def recognize(self, strokes, diagnostics=False):
        """strokes: list of lists of (x, y), each 0..255. Returns (result, scores|None)."""
        self.port.reset_input_buffer()
        self._ask(CLEAR, b"", ACK)
        for stroke in strokes:
            for i in range(0, len(stroke), MAX_POINTS):
                part = bytes(v for point in stroke[i:i + MAX_POINTS] for v in point)
                self._ask(STROKE, bytes([i == 0]) + part, ACK)
        result = parse_result(self._ask(SUBMIT, bytes([diagnostics]), RESULT))
        scores = None
        if diagnostics:
            rtype, _, data = read_packet(self.port)
            if rtype != SCORES:
                raise ProtocolError("expected scores")
            scores = list(data)
        return result, scores
