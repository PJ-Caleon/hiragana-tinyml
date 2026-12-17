# Exercise 9: I2C and OLED

**Goal.** Drive the display from registers, with a framebuffer.

**Think of it like** a flip-board: compose the whole picture in RAM, then flip it all at once.

**Know first:** RM0368 ch. 18 (I2C); your display controller datasheet.

**You edit:** `i2c.c`, `oled.c` (the contract is in the `.h` comments; do not change headers or tests)

**Watch out for:** NACK leaves the bus busy without STOP; page layout (1 byte = 8 vertical pixels); SH1106 column offset.

**Run:** `make test EX=09`

**Done when:** 9 tests pass, then kana appears on the real screen.

Stuck? Open `HINTS.md` and read one level at a time.
