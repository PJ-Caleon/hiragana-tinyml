# Exercise 7: Inference, confidence, measurement

**Goal.** Run the model, pick a winner, say how sure you are, and measure cost.

**Think of it like** a talent show: scores → winner → how far ahead they were.

**Know first:** softmax; DWT cycle counter; stack painting.

**You edit:** `inference.c`, `perf.c` (the contract is in the `.h` comments; do not change headers or tests)

**Watch out for:** `exp()` of a large number is infinity; the 32-bit cycle counter wraps; painting the live stack.

**Run:** `make test EX=07`

**Done when:** 10 tests pass.

Stuck? Open `HINTS.md` and read one level at a time.
