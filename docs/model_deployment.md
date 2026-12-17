# Train and deploy

Finish exercises 01, 02 and 05 first. See `training/dataset/README.md` for the data.

```sh
make data ETL=training/dataset/etl8g   # or SYNTHETIC=1 (smoke test only)
make train            # NumPy, CPU; minutes
make evaluate         # accuracy + models/confusion.csv
make quantize         # INT8, prints float vs int8 accuracy
make evaluate INT8=1
make export           # writes firmware/model/model_data.c + model_meta.json
make verify           # C runtime vs NumPy, must report 0 mismatching
make firmware size flash
```

## The model
28×28×1 → [conv3×3 8, ReLU, pool] → [16] → [32] → dense 128 → 46.
Small enough for flash and time, and convolutions tolerate small shifts in handwriting.
Change sizes in `training/configs/train.json`; then check `ARENA_SIZE` and `make size`.

## Quantization
Weights: symmetric INT8 per layer. Activations: 0..127, scale from the 99.9th percentile of training
data. Bias: INT32. Requantize: `(acc * mult + 2^23) >> 24`. Softmax uses the single `logit_scale`.
