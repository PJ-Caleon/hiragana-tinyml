# Exercise 2: Coordinates and strokes

**Goal.** Turn 0..255 pen points into connected lines on the canvas.

**Think of it like** connect-the-dots with a thick marker: lifting the marker starts a new stroke.

**Know first:** integer division, rounding without floats.

**You edit:** `drawing.c` (the contract is in the `.h` comments; do not change headers or tests)

**Watch out for:** steep lines with gaps; strokes split across two packets; lines joining separate strokes.

**Run:** `make test EX=02`

**Done when:** 10 tests pass.

Stuck? Open `HINTS.md` and read one level at a time.
