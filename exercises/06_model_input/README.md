# Exercise 6: Model and input validation

**Goal.** Prove the model fits your buffers before running it (the runtime does not check).

**Think of it like** measuring a sofa against the doorway before carrying it.

**Know first:** tensors as H×W×C arrays; read `firmware/runtime/nn.h`.

**You edit:** `model_check.c` (the contract is in the `.h` comments; do not change headers or tests)

**Watch out for:** conv output is pooled and halves H and W (7→3); the logits go in a separate array.

**Run:** `make test EX=06`

**Done when:** 9 tests pass and you can explain where 1568 comes from.

Stuck? Open `HINTS.md` and read one level at a time.
