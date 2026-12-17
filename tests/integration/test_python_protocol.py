import io, pathlib, struct, sys, unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2] / "python"))
import serial_client as sc  # noqa: E402

GOLD = bytes([0xAA, 0x55, 0x03, 0x07, 0x01, 0x01, 0x9C, 0xB9])   # same as the C test


class FakeBoard:
    """Answers like the firmware should, so the client can be tested alone."""
    def __init__(self):
        self.rx, self.seen = io.BytesIO(), []

    def reset_input_buffer(self):
        self.rx = io.BytesIO()

    def read(self, n):
        return self.rx.read(n)

    def write(self, frame):
        ptype, seq, data = sc.read_packet(io.BytesIO(frame))
        self.seen.append((ptype, data))
        if ptype == sc.SUBMIT:
            out = sc.encode(sc.RESULT, seq, struct.pack("<BBBH4sI", 5, 93, 1, 0x304B, b"ka", 1234))
        else:
            out = sc.encode(sc.ACK, seq)
        self.rx = io.BytesIO(out)


class Protocol(unittest.TestCase):
    def test_golden_frame(self):
        self.assertEqual(sc.encode(sc.SUBMIT, 7, b"\x01"), GOLD)

    def test_skips_noise_and_detects_corruption(self):
        self.assertEqual(sc.read_packet(io.BytesIO(b"\x00\xAA" + GOLD)), (3, 7, b"\x01"))
        with self.assertRaises(sc.ProtocolError):
            sc.read_packet(io.BytesIO(GOLD[:5] + b"\x00" + GOLD[6:]))
        with self.assertRaises(sc.ProtocolError):
            sc.read_packet(io.BytesIO(GOLD[:4]))

    def test_long_stroke_is_chunked(self):
        board = FakeBoard()
        result, scores = sc.Board(board).recognize([[(i, i) for i in range(40)]])
        strokes = [d for t, d in board.seen if t == sc.STROKE]
        self.assertEqual([(d[0], (len(d) - 1) // 2) for d in strokes], [(1, 31), (0, 9)])
        self.assertEqual((result["kana"], result["romaji"], result["us"]), ("か", "ka", 1234))
        self.assertIsNone(scores)


if __name__ == "__main__":
    unittest.main()
