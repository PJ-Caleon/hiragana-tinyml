#!/usr/bin/env python3
"""Accuracy and confusion matrix on the test split. --int8 for the quantized model."""
import sys
import numpy as np
import common as C

x, y = C.load_data(2)
if "--int8" in sys.argv:
    pred = C.predict_int8(np.load(C.INT8), x).argmax(1)
else:
    pred = C.predict_float(C.load_float(), x).argmax(1)
cm = np.zeros((C.N_CLASSES, C.N_CLASSES), int)
np.add.at(cm, (y, pred), 1)
names = [c["romaji"] for c in C.CLASSES]
out = C.TRAIN / "models" / "confusion.csv"
out.write_text("true\\pred," + ",".join(names) + "\n" +
               "".join(f"{n}," + ",".join(map(str, row)) + "\n" for n, row in zip(names, cm)))
print(f"accuracy {(pred == y).mean():.4f} on {len(y)} samples; matrix -> {out}")
off = cm * (1 - np.eye(C.N_CLASSES, dtype=int))
for k in off.ravel().argsort()[::-1][:8]:
    t, p = divmod(int(k), C.N_CLASSES)
    if off[t, p]:
        print(f"  {names[t]:>3} read as {names[p]:<3} x{off[t, p]}")
