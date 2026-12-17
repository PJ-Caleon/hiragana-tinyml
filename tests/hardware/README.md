# Hardware acceptance tests (none have been run for you)

| # | Test | How | Pass |
|---|---|---|---|
| 1 | Toolchain + board | `make flash` | OpenOCD reports verified |
| 2 | UART | temporary echo loop in main.c, then picocom at 115200 | typed characters come back |
| 3 | OLED | call `oled_show_result(&oled, 0, "test", true)` | あ and "test", no 2 px shift |
| 4 | Reconstruction | in GDB after a submit: `dump binary memory canvas.bin &app.canvas.px[0] &app.canvas.px[4095]+1` then `python3 -c "d=open('canvas.bin','rb').read();print('\n'.join(''.join('#' if v else '.' for v in d[i:i+64]) for i in range(0,4096,64)))"` | your drawing |
| 5 | Protocol | `python3 tests/hardware/hw_check.py /dev/ttyUSB0` | empty rejected, 20 round trips |
| 6 | Model | dump `app.logits`, compare with the NumPy result for the same `app.input` | identical |
| 7 | End to end | `python3 python/app.py`, draw all 46 five times each | record accuracy and latency here |

Item 2 goes before the parser exists; remove the echo afterwards.
