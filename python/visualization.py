"""Optional bar chart of the 46 scores the board sends back."""
import json, pathlib
import tkinter as tk

ROMAJI = [c["romaji"] for c in json.loads(
    (pathlib.Path(__file__).parent.parent / "training/configs/classes.json").read_text())]


class ScoreChart(tk.Canvas):
    def __init__(self, master):
        super().__init__(master, width=46 * 18, height=140, bg="white", highlightthickness=0)

    def show(self, scores):
        self.delete("all")
        for i, pct in enumerate(scores or []):
            x = i * 18 + 2
            self.create_rectangle(x, 120 - pct, x + 14, 120, fill="#356", width=0)
            self.create_text(x + 7, 131, text=ROMAJI[i], font=("TkDefaultFont", 7))
