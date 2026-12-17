# Exercise 5: Preprocessing

**Goal.** Make every drawing look the same to the model: cropped, centred, 28×28, 0..127.

**Think of it like** a passport photo booth: whatever your height, the face ends up the same size in the middle.

**Know first:** read `docs/preprocessing.md` fully.

**You edit:** `preprocess.c` (the contract is in the `.h` comments; do not change headers or tests)

**Watch out for:** empty canvas; a 1-pixel-thin line; small drawings being scaled UP; integer rounding.

**Run:** `make test EX=05`

**Done when:** 9 tests pass. **Training needs this**, so finish it before `make data`.

Stuck? Open `HINTS.md` and read one level at a time.
