#!/usr/bin/env python3
import numpy as np
import common as C

xtr, ytr = C.load_data(0)
xva, yva = C.load_data(1)
rng = np.random.default_rng(C.CFG["seed"])
params = C.init_params(rng)
mom = [[np.zeros_like(W), np.zeros_like(b)] for _, W, b in params]
var = [[np.zeros_like(W), np.zeros_like(b)] for _, W, b in params]
best, step, B = 0.0, 0, C.CFG["batch"]
for epoch in range(C.CFG["epochs"]):
    lr = C.CFG["lr"] * 0.5 * (1 + np.cos(np.pi * epoch / C.CFG["epochs"]))
    order, total = rng.permutation(len(xtr)), 0.0
    for s in range(0, len(order), B):
        idx = order[s:s + B]
        logits, cache = C.forward(params, xtr[idx].astype(np.float32) / 127)
        p = np.exp(logits - logits.max(1, keepdims=True))
        p /= p.sum(1, keepdims=True)
        rows = np.arange(len(idx))
        total -= np.log(p[rows, ytr[idx]] + 1e-9).sum()
        p[rows, ytr[idx]] -= 1
        grads = C.backward(params, cache, p / len(idx))
        step += 1
        for i, g in enumerate(grads):              # Adam
            for j in range(2):
                mom[i][j] = 0.9 * mom[i][j] + 0.1 * g[j]
                var[i][j] = 0.999 * var[i][j] + 0.001 * g[j] ** 2
                params[i][j + 1] -= lr * (mom[i][j] / (1 - 0.9 ** step)) / (
                    np.sqrt(var[i][j] / (1 - 0.999 ** step)) + 1e-8)
    acc = (C.predict_float(params, xva).argmax(1) == yva).mean()
    print(f"epoch {epoch + 1:2d}  loss {total / len(xtr):.3f}  val {acc:.4f}", flush=True)
    if acc >= best:
        best = acc
        C.save_float(params)
print(f"best val accuracy {best:.4f} -> {C.FLOAT}")
