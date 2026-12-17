# Exercise 3: UART driver and ring buffer

**Goal.** Configure USART1 by registers and buffer received bytes.

**Think of it like** a mailbox: the interrupt drops letters in, main picks them up in order.

**Know first:** GPIO MODER/AFR, RCC clock enables (RM0368 ch. 6, 8, 19).

**You edit:** `uart.c`, `ring.c` (the contract is in the `.h` comments; do not change headers or tests)

**Watch out for:** clobbering PA13/PA14 (your ST-Link pins); unbounded `while` loops; index wrap-around.

**Run:** `make test EX=03`

**Done when:** 10 tests pass, then a terminal shows your bytes.

Stuck? Open `HINTS.md` and read one level at a time.
