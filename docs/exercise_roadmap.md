# Roadmap

| Phase | Exercise | Covers | Acceptance |
|---|---|---|---|
| A | 01 image, 02 drawing | buffers, indexing, strokes | tests pass |
| B | 03 UART, 04 parser | registers, ring, framing, CRC | tests pass; bytes echo on hardware |
| C | 05 preprocess | crop, centre, resize, normalize | tests pass |
| D | (PC, provided) | train, quantize, export | `make verify` = 0 mismatches |
| E | 06 validation, 07 inference | tensors, softmax, timing, stack | tests pass |
| F | 08 decoder | tables, formatting, packing | tests pass |
| G | 09 OLED | I2C, framebuffer, glyphs | kana on screen |
| H | 10 app + main.c | integration | all hardware tests pass |

Order: 01 → 02 → 05 (you can now train) → 03 → 04 → 06 → 07 → 08 → 09 → 10.

Later ideas: word recognition, translation on the PC side, kanji classes.

## Resources
- RM0368 (reference manual) and DS9716 (F401xB/C datasheet): https://www.st.com/en/microcontrollers-microprocessors/stm32F4-series/documentation.html
- STM32 bare-metal videos (Stm32World; see #5 for UART): https://stm32world.com/wiki/STM32_Bare_Metal_Video
- Unity assertions: https://github.com/ThrowTheSwitch/Unity
