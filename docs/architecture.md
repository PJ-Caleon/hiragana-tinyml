# Architecture

```
PC (python/)                         STM32F401CC (all recognition)
draw -> stroke points --UART--> parser(04) -> canvas 64x64(01,02) -> preprocess(05)
                                   -> model_check(06) -> nn runtime -> softmax(07)
show result <----------UART---- result packet(08)                -> OLED(09)
PC (training/): ETL8G -> YOUR preprocess() -> train -> int8 -> model_data.c -> flash
```

| Who writes it | Files |
|---|---|
| You | `exercises/*/*.c`, `firmware/src/main.c` |
| Provided | `firmware/runtime`, `startup`, `linker`, `system.c`, `font_data.c`, `training/`, `python/`, tests |
| Generated | `firmware/model/model_data.c` (ships as an all-zero placeholder) |

Exercise folders are the only copy of your code: host tests, firmware and training all compile them.

## Why a custom runtime instead of TensorFlow Lite Micro
TFLM is C++ (you asked for C), needs a large dependency tree and an arena sized by experiment.
This model needs only three layer types, so `nn.c` (about 90 lines) does it with a 3.1 KB ping-pong
buffer and no allocation. `make verify` proves it matches the NumPy reference bit for bit.
Cost: new layer types (for a bigger kanji model) must be added by hand, or move to CMSIS-NN.

## Adding more characters later
Extend `classes.json`, `NN_CLASSES`, the decoder tables, font, and the SCORES packet
(64-byte limit, so it must be split past 64 classes).
