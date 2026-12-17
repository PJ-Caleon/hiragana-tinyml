# hiragana-tinyml: learn bare-metal C by building a handwriting recognizer

You draw a hiragana on the PC. An STM32F401CC Black Pill receives the strokes over UART,
preprocesses them, runs an INT8 network and shows kana + romaji on an OLED.
**You write the firmware logic. The PC trains. The STM32 recognizes.**

## Need
Black Pill (F401CC), 0.96" I2C OLED, USB-TTL (3.3 V), ST-Link. Wiring: `docs/hardware_setup.md`.

## Start
```sh
nix-shell                 # gcc, arm-none-eabi-gcc/gdb, openocd, stlink, python
make test-runtime         # provided code: should PASS
make test EX=01           # your first exercise: should FAIL until you write it
nvim exercises/01_image_buffer/README.md
```

## Your files
`exercises/NN_*/*.c` and `firmware/src/main.c`. Each folder has README.md (task), HINTS.md
(open one level at a time), a header (the contract) and a Unity test.
Stubs return `ST_TODO` (-100), so "Was -100" means "not written yet".

## Commands
| Command | Does |
|---|---|
| `make test`, `make test EX=04` | host tests with ASan/UBSan |
| `make test-unit`, `make test-integration` | exercises 01–09; exercise 10 + Python protocol |
| `make firmware`, `size`, `stack` | cross-compile and inspect |
| `make flash`, `debug`, `clean` | on the board |
| `make data ETL=…`, `train`, `evaluate`, `quantize`, `export`, `verify` | model pipeline |
| `python3 python/app.py` | drawing app |

## Docs
`docs/`: exercise_roadmap, architecture, serial_protocol, preprocessing, model_deployment,
memory_budget, hardware_setup. Dataset: `training/dataset/README.md`. Board tests: `tests/hardware/`.

## Acceptance
`make test` and `make test-integration` pass, `make firmware` links with no heap, `make verify`
reports 0 mismatches, and the hardware tests pass.

## What has and has not been checked
Checked on a PC: every exercise test fails on the stubs; all pass against a private reference solution
(not included); firmware cross-compiles; training → export → bit-exact verify runs on **synthetic font
data**; ETL record parser on fabricated records; GUI against a fake board.
**Not checked:** any real hardware, the real ETL8G data, accuracy on handwriting, latency, `shell.nix`,
flashing and GDB targets. The shipped model is an all-zero placeholder.
