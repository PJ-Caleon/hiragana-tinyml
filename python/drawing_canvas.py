"""Tk canvas that records strokes as 0..255 coordinates."""
import tkinter as tk

SIZE = 384


class DrawingCanvas(tk.Canvas):
    def __init__(self, master):
        super().__init__(master, width=SIZE, height=SIZE, bg="white", highlightthickness=1)
        self.strokes = []
        self.bind("<ButtonPress-1>", self._start)
        self.bind("<B1-Motion>", self._move)

    def _point(self, e):
        scale = lambda v: round(min(max(v, 0), SIZE - 1) * 255 / (SIZE - 1))
        return scale(e.x), scale(e.y)

    def _start(self, e):
        self.strokes.append([self._point(e)])
        self._last = (e.x, e.y)
        self.create_oval(e.x - 7, e.y - 7, e.x + 7, e.y + 7, fill="black")

    def _move(self, e):
        p = self._point(e)
        old = self.strokes[-1][-1]
        if abs(p[0] - old[0]) + abs(p[1] - old[1]) < 3:      # skip near-duplicates
            return
        self.strokes[-1].append(p)
        self.create_line(*self._last, e.x, e.y, width=15, capstyle=tk.ROUND)
        self._last = (e.x, e.y)

    def clear(self):
        self.delete("all")
        self.strokes = []
