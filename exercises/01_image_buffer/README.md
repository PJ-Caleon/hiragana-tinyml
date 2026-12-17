# Exercise 1: Image buffer

**Goal.** Store a 64×64 grayscale canvas and access it safely.

**Think of it like** a cinema with 64 rows of 64 seats, numbered in one long line.

**Know first:** pointers, `memset`, `size_t`.

**You edit:** `image.c` (the contract is in the `.h` comments; do not change headers or tests)

**Watch out for:** negative coordinates; x = 64 silently landing on the next row.

**Run:** `make test EX=01`

**Done when:** 8 tests pass and no function touches memory before checking.

Stuck? Open `HINTS.md` and read one level at a time.
