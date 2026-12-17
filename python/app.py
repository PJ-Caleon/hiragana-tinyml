#!/usr/bin/env python3
"""Draw a hiragana, press Submit, the STM32 recognizes it."""
import threading
import tkinter as tk
from tkinter import ttk

import serial
from serial.tools import list_ports

from drawing_canvas import DrawingCanvas
from serial_client import Board, ProtocolError
from visualization import ScoreChart


class App:
    def __init__(self, root):
        root.title("Hiragana → STM32")
        bar = ttk.Frame(root, padding=6)
        bar.pack(fill="x")
        ports = [p.device for p in list_ports.comports()]
        self.port = ttk.Combobox(bar, values=ports, width=16)
        self.port.set(next((p for p in ports if "USB" in p), "/dev/ttyUSB0"))
        self.baud = ttk.Combobox(bar, values=[9600, 57600, 115200, 230400], width=8)
        self.baud.set(115200)
        self.diag = tk.BooleanVar()
        self.button = ttk.Button(bar, text="Submit", command=self.submit)
        for w in (self.port, self.baud, self.button,
                  ttk.Button(bar, text="Clear", command=self.clear),
                  ttk.Checkbutton(bar, text="scores", variable=self.diag)):
            w.pack(side="left", padx=3)
        self.canvas = DrawingCanvas(root)
        self.canvas.pack(padx=6)
        self.result = ttk.Label(root, font=("TkDefaultFont", 28))
        self.result.pack()
        self.info = ttk.Label(root)
        self.info.pack(pady=(0, 6))
        self.chart = ScoreChart(root)
        self.chart.pack()
        self.root, self.board, self.opened = root, None, None

    def clear(self):
        self.canvas.clear()
        self.chart.show(None)
        self.result["text"] = self.info["text"] = ""

    def submit(self):
        if not self.canvas.strokes:
            self.info["text"] = "draw something first"
            return
        self.button["state"] = "disabled"
        self.info["text"] = "waiting for the board…"
        args = (self.port.get(), self.baud.get(), [list(s) for s in self.canvas.strokes], self.diag.get())
        threading.Thread(target=self.work, args=args, daemon=True).start()

    def work(self, port, baud, strokes, diag):          # never touches widgets directly
        try:
            if self.opened != (port, baud):
                if self.board:
                    self.board.port.close()
                self.board = Board(serial.Serial(port, int(baud), timeout=2))
                self.opened = (port, baud)
            done = lambda out=self.board.recognize(strokes, diag): self.show(*out)
        except (serial.SerialException, ProtocolError, ValueError) as err:
            done = lambda message=str(err): self.fail(message)
        self.root.after(0, done)

    def show(self, r, scores):
        self.button["state"] = "normal"
        self.result["text"] = f"{r['kana']}  {r['romaji']}"
        unsure = "" if r["confident"] else "  (unsure)"
        self.info["text"] = f"{r['percent']}%{unsure} · inference {r['us'] / 1000:.1f} ms"
        self.chart.show(scores)

    def fail(self, message):
        self.button["state"] = "normal"
        self.info["text"] = "error: " + message


if __name__ == "__main__":
    root = tk.Tk()
    App(root)
    root.mainloop()
