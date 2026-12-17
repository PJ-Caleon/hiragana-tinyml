# Memory budget (256 KB flash, 64 KB SRAM)

Measured with arm-none-eabi-gcc 13 and a private reference solution plus a wired main.c.
**Your numbers will differ: run `make size` and `make stack`.**

| Flash | bytes |
|---|---|
| Model weights + biases | 49,504 |
| Fonts (kana 1,472 + ASCII 1,520) | 2,992 |
| Code, libm, vectors, other constants | about 8,600 |
| **Total** | **about 61,100 (23 %)** |

| SRAM | bytes |
|---|---|
| `app_t` (canvas 4096, arena 4096, input 784, logits 184) | about 9,180 |
| OLED framebuffer | 1,024 |
| Preprocess scratch | 784 |
| RX ring, parser, small statics | under 450 |
| Stack reserve (linker) | 4,096 |
| **Total** | **about 15,500 (24 %)** |

- UART TX buffer (71 B) and the softmax percentages (46 B) live on the stack.
- Arena actually needed: 2 × 1,568 = 3,136 B (`ARENA_SIZE` is 4,096).
- Runtime heap: none. The linker fails if `malloc`/`_sbrk` is referenced.
- Stack use: `make stack` gives per-function sizes; `perf_stack_paint/unused` gives the real high-water mark.
- Latency: **not measured** (no hardware). The model is about 0.5 M multiply-accumulates; read the real
  time from the RESULT packet. `nn.c` is built with -O3.
