#!/usr/bin/env python3
"""Post-training INT8 quantization (symmetric weights, unsigned-range activations)."""
import numpy as np
import common as C

params = C.load_float()
calib = C.load_data(0)[0][:1000].astype(np.float32) / 127
q, s_in = {"kinds": np.array([k for k, _, _ in params])}, 1 / 127
for i, (kind, W, b) in enumerate(params):
    s_w = float(np.abs(W).max()) / 127 or 1.0
    q[f"W{i}"] = np.clip(np.round(W / s_w), -127, 127).astype(np.int8)
    q[f"b{i}"] = np.round(b / (s_in * s_w)).astype(np.int32)
    if kind == "logits":
        q["logit_scale"] = np.float64(s_in * s_w)
        break
    act = C.forward(params[: i + 1], calib)[0]          # float activations after layer i
    if kind == "dense":
        act = np.maximum(act, 0)                        # (already, unless it is last in slice)
    s_out = float(np.percentile(act, 99.9)) / 127 or 1.0
    q[f"m{i}"] = np.int32(round(s_in * s_w / s_out * (1 << 24)))
    s_in = s_out
np.savez(C.INT8, **q)

x, y = C.load_data(2)
fa = (C.predict_float(params, x).argmax(1) == y).mean()
ia = (C.predict_int8(q, x).argmax(1) == y).mean()
print(f"test accuracy  float {fa:.4f}   int8 {ia:.4f}   drop {fa - ia:+.4f}")
