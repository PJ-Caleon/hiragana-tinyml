#!/usr/bin/env python3
"""Compile the firmware runtime + exported model for the PC; compare with NumPy."""
import ctypes, subprocess
import numpy as np
import common as C

so = C.ROOT / "build" / "libmodel.so"
so.parent.mkdir(exist_ok=True)
subprocess.check_call(["gcc", "-std=c11", "-O3", "-shared", "-fPIC", "-Ifirmware/inc",
                       "-Ifirmware/runtime", "-Ifirmware/model", "firmware/runtime/nn.c",
                       "firmware/model/model_data.c", "-o", str(so)], cwd=C.ROOT)
lib = ctypes.CDLL(str(so))
model = ctypes.c_char.in_dll(lib, "g_model")
lib.nn_run.argtypes = [ctypes.c_void_p, C.I8, C.I8, ctypes.c_size_t, ctypes.POINTER(ctypes.c_int32)]

x, y = C.load_data(2)
expect = C.predict_int8(np.load(C.INT8), x)
arena = np.zeros(4096, np.int8)
got = np.zeros_like(expect, dtype=np.int32)
for i in range(len(x)):
    inp = np.ascontiguousarray(x[i].ravel())
    status = lib.nn_run(ctypes.addressof(model), inp.ctypes.data_as(C.I8), arena.ctypes.data_as(C.I8),
                        2048, got[i].ctypes.data_as(ctypes.POINTER(ctypes.c_int32)))
    assert status == 0
bad = int((got != expect).any(1).sum())
print(f"{len(x)} samples, {bad} mismatching; C accuracy {(got.argmax(1) == y).mean():.4f}")
raise SystemExit(1 if bad else 0)
