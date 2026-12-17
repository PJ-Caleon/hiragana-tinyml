"""Shared paths, config, the learner's C preprocessing, and the NumPy model."""
import ctypes, json, pathlib, sys
import numpy as np
from numpy.lib.stride_tricks import sliding_window_view

ROOT = pathlib.Path(__file__).resolve().parents[2]
TRAIN = ROOT / "training"
DATA = TRAIN / "dataset" / "hiragana.npz"
FLOAT = TRAIN / "models" / "float.npz"
INT8 = TRAIN / "models" / "int8.npz"
CFG = json.loads((TRAIN / "configs" / "train.json").read_text())
CLASSES = json.loads((TRAIN / "configs" / "classes.json").read_text())
N_CLASSES = len(CLASSES)
I8 = ctypes.POINTER(ctypes.c_int8)
U8 = ctypes.POINTER(ctypes.c_uint8)


def preprocess_all(canvases):
    """Run YOUR exercise 05 code (compiled for the PC) over every canvas."""
    lib_path = ROOT / "build" / "libpreprocess.so"
    if not lib_path.exists():
        sys.exit("run `make preprocess-lib` first")
    lib = ctypes.CDLL(str(lib_path))
    lib.preprocess.argtypes = [U8, I8]
    out = np.zeros((len(canvases), 784), np.int8)
    keep = np.zeros(len(canvases), bool)
    for i, c in enumerate(canvases):
        c = np.ascontiguousarray(c, np.uint8)
        status = lib.preprocess(c.ctypes.data_as(U8), out[i].ctypes.data_as(I8))
        if status == -100:
            sys.exit("preprocess() still returns ST_TODO: finish exercises 01, 02 and 05 first")
        keep[i] = status == 0
    return out, keep


def load_data(split):
    d = np.load(DATA)
    m = d["split"] == split
    return d["x"][m].reshape(-1, 28, 28, 1), d["y"][m].astype(np.int64)


# ---------------- network: (conv3x3+relu+pool2) x N, dense+relu, dense ----------------
def init_params(rng):
    params, c, side = [], 1, 28
    for out in CFG["channels"]:
        params.append(["conv", rng.standard_normal((9 * c, out)) * np.sqrt(2 / (9 * c)), np.zeros(out)])
        c, side = out, side // 2
    n = side * side * c
    for kind, out in (("dense", CFG["hidden"]), ("logits", N_CLASSES)):
        params.append([kind, rng.standard_normal((n, out)) * np.sqrt(2 / n), np.zeros(out)])
        n = out
    return params


def columns(x):
    """3x3 same-padded patches, shape (N,H,W,9*C), order (ky, kx, c)."""
    pad = np.pad(x, ((0, 0), (1, 1), (1, 1), (0, 0)))
    win = sliding_window_view(pad, (3, 3), axis=(1, 2)).transpose(0, 1, 2, 4, 5, 3)
    return win.reshape(*x.shape[:3], -1)


def pool_blocks(z):
    n, h, w, c = z.shape
    return z[:, : h // 2 * 2, : w // 2 * 2].reshape(n, h // 2, 2, w // 2, 2, c)


def forward(params, x):
    """Float forward pass. Returns logits and the cache needed by backward()."""
    cache = []
    for kind, W, b in params:
        if kind == "conv":
            cols = columns(x).astype(np.float32)
            z = cols @ W.astype(np.float32) + b.astype(np.float32)
            blocks = pool_blocks(z)
            top = blocks.max((2, 4))
            cache.append((x.shape, cols, blocks, top))
            x = np.maximum(top, 0)
        else:
            flat = x.reshape(len(x), -1)
            z = flat @ W + b
            cache.append((x.shape, flat, z))
            x = np.maximum(z, 0) if kind == "dense" else z
    return x, cache


def backward(params, cache, grad):
    grads = [None] * len(params)
    for i in reversed(range(len(params))):
        kind, W, b = params[i]
        if kind == "conv":
            shape, cols, blocks, top = cache[i]
            n, h, w, c = shape
            g = (grad * (top > 0))[:, :, None, :, None, :]
            g = (g * (blocks == top[:, :, None, :, None, :])).reshape(n, h // 2 * 2, w // 2 * 2, -1)
            full = np.zeros((n, h, w, g.shape[-1]), np.float32)
            full[:, : g.shape[1], : g.shape[2]] = g
            flat = full.reshape(-1, g.shape[-1])
            grads[i] = (cols.reshape(-1, cols.shape[-1]).T @ flat, flat.sum(0))
            dcols = (flat @ W.T.astype(np.float32)).reshape(n, h, w, 3, 3, c)
            dx = np.zeros((n, h + 2, w + 2, c), np.float32)
            for ky in range(3):
                for kx in range(3):
                    dx[:, ky : ky + h, kx : kx + w] += dcols[:, :, :, ky, kx]
            grad = dx[:, 1:-1, 1:-1]
        else:
            shape, flat, z = cache[i]
            if kind == "dense":
                grad = grad * (z > 0)
            grads[i] = (flat.T @ grad, grad.sum(0))
            grad = (grad @ W.T).reshape(shape)
    return grads


def save_float(params):
    FLOAT.parent.mkdir(exist_ok=True)
    np.savez(FLOAT, **{f"{k}{i}": p[j] for i, p in enumerate(params) for j, k in ((1, "W"), (2, "b"))})


def load_float():
    d = np.load(FLOAT)
    n = len(d.files) // 2
    kinds = ["conv"] * (n - 2) + ["dense", "logits"]
    return [[k, d[f"W{i}"], d[f"b{i}"]] for i, k in enumerate(kinds)]


def predict_float(params, x_int8, batch=256):
    return np.concatenate([forward(params, x_int8[i:i + batch].astype(np.float32) / 127)[0]
                           for i in range(0, len(x_int8), batch)])


# ---------------- integer reference: must match firmware/runtime/nn.c bit for bit ----------------
def predict_int8(q, x_int8, batch=256):
    out = []
    for s in range(0, len(x_int8), batch):
        a = x_int8[s:s + batch].astype(np.int64)
        for i in range(len(q["kinds"])):
            kind, W, b = str(q["kinds"][i]), q[f"W{i}"].astype(np.int64), q[f"b{i}"].astype(np.int64)
            if kind == "conv":
                z = pool_blocks(columns(a) @ W + b).max((2, 4))
            else:
                z = a.reshape(len(a), -1) @ W + b
            if kind == "logits":
                a = z
            else:
                a = np.minimum((np.maximum(z, 0) * int(q[f"m{i}"]) + (1 << 23)) >> 24, 127)
        out.append(a)
    return np.concatenate(out)
