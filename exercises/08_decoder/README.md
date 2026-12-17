# Exercise 8: Character decoder

**Goal.** Map class id → kana and romaji, and build the reply.

**Think of it like** a phone book: the model gives a line number, you read the name.

**Know first:** UTF-16 code points, little-endian packing.

**You edit:** `decoder.c` (the contract is in the `.h` comments; do not change headers or tests)

**Watch out for:** small kana (ぁ, っ) sit between the normal ones in Unicode; `snprintf` links `malloc` here, so format by hand.

**Run:** `make test EX=08`

**Done when:** 6 tests pass and `make firmware` still links.

Stuck? Open `HINTS.md` and read one level at a time.
