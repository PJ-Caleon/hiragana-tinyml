# Exercise 4: Packet parser

**Goal.** Turn a byte stream into validated packets.

**Think of it like** a doorman who only lets in people who know the two-word password, then counts their luggage.

**Know first:** state machines, CRC-16.

**You edit:** `protocol.c` (the contract is in the `.h` comments; do not change headers or tests)

**Watch out for:** `AA AA 55`; LEN = 0; LEN > 64 (check BEFORE storing); recovering after errors.

**Run:** `make test EX=04`

**Done when:** 10 tests pass, including the golden frame.

Stuck? Open `HINTS.md` and read one level at a time.
