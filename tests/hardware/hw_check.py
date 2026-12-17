#!/usr/bin/env python3
"""Talk to the flashed board without the GUI: python3 tests/hardware/hw_check.py /dev/ttyUSB0"""
import pathlib, sys
import serial

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2] / "python"))
from serial_client import Board, ProtocolError  # noqa: E402

board = Board(serial.Serial(sys.argv[1], 115200, timeout=2))
cross = [[(40, 128), (215, 128)], [(128, 40), (128, 215)]]
try:
    board.recognize([])
    sys.exit("FAIL: empty drawing was accepted")
except ProtocolError as e:
    print("empty drawing ->", e)
for n in range(20):                 # repeated round trips catch RX overruns
    result, scores = board.recognize(cross, diagnostics=True)
print("20 round trips ok:", result, "\nscore sum:", sum(scores), "(about 100)")
