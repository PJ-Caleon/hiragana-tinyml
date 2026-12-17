# Exercise 10: Integration

**Goal.** Connect every part: packet in, reply out. Then write `firmware/src/main.c`.

**Think of it like** a restaurant expeditor: takes each order, calls the right station, sends one plate back.

**Know first:** exercises 1–8.

**You edit:** `app.c`, then `firmware/src/main.c` (the contract is in the `.h` comments; do not change headers or tests)

**Watch out for:** wrong LEN per type; empty drawing; model rejected at start-up.

**Run:** `make test EX=10`

**Done when:** 7 tests pass, `make test-integration` passes, and `tests/hardware/README.md` is complete.

Stuck? Open `HINTS.md` and read one level at a time.
