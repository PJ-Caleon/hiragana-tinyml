#!/usr/bin/env python3
"""Image folders, ETL8G or synthetic font images -> 64x64 canvases -> your C preprocessing -> npz."""
import argparse, pathlib, subprocess, unicodedata
import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont, ImageOps
import common as C

REC, IMG_OFF, IMG_LEN = 8199, 60, 8128          # see the official ETL8G format page


def binarize(im, thresh):
    return (np.asarray(im) > thresh).astype(np.uint8) * 255


ALIASES = {"si": "shi", "ti": "chi", "tu": "tsu", "hu": "fu", "o_": "wo", "nn": "n"}


def class_of(folder_name):
    """accepts a folder named by kana or by romaji"""
    name = unicodedata.normalize("NFKC", folder_name).strip().lower()
    name = ALIASES.get(name, name)
    return next((c["id"] for c in C.CLASSES if name in (c["kana"], c["romaji"])), None)


def to_canvas(path):
    """any photo or drawing -> 64x64, white ink on black, like the app's strokes"""
    im = ImageOps.exif_transpose(Image.open(path)).convert("RGBA")
    if max(im.size) > 600:                           # plenty for a 64x64 result
        im.thumbnail((600, 600), Image.BOX)
    gray = np.asarray(Image.alpha_composite(Image.new("RGBA", im.size, "white"), im).convert("L"), np.int16)
    # ink = whatever differs from the paper, so dark-on-light and light-on-dark both work
    ink = Image.fromarray((np.abs(gray - np.median(gray)) > 60).astype(np.uint8) * 255)
    box = ink.getbbox()
    if box is None:
        return None
    ink = ink.crop(box)
    if max(ink.size) > 168:                          # shrink first: MaxFilter crawls on big images
        ink.thumbnail((168, 168), Image.BOX)
        ink = ink.point(lambda v: 255 if v > 16 else 0)
    side = max(ink.size)
    k = (2 * side // 56) | 1                         # thicken so thin lines survive shrinking
    ink = ImageOps.expand(ink, k, 0)
    if k > 1:
        ink = ink.filter(ImageFilter.MaxFilter(k))
    if max(ink.size) > 56:
        ink.thumbnail((56, 56), Image.BOX)
    canvas = Image.new("L", (64, 64), 0)
    canvas.paste(ink, ((64 - ink.width) // 2, (64 - ink.height) // 2))
    return binarize(canvas, 60)


def read_folders(root):
    files = sorted(p for p in pathlib.Path(root).rglob("*") if p.suffix.lower() in (".jpg", ".jpeg", ".png"))
    if not files:
        raise SystemExit(f"no .jpg/.png files under {root}")
    unknown = sorted({p.parent.name for p in files if class_of(p.parent.name) is None})
    if unknown:
        raise SystemExit(f"folder names I cannot map to a kana: {unknown}")
    seen, skipped, preview = {}, 0, {}
    for done, p in enumerate(files):
        if done % 500 == 0:
            print(f"loading {done}/{len(files)}", flush=True)
        label, canvas = class_of(p.parent.name), to_canvas(p)
        if canvas is None:
            skipped += 1
            continue
        # writers are unknown: the n-th file of each folder is treated as "writer n"
        n = seen.get(p.parent, 0)
        seen[p.parent] = n + 1
        preview.setdefault(label, []).append(canvas)
        yield canvas, label, n
    sheet = Image.new("L", (8 * 65, C.N_CLASSES * 65), 128)
    for label, items in preview.items():
        for i, canvas in enumerate(items[:8]):
            sheet.paste(Image.fromarray(canvas), (i * 65, label * 65))
    C.DATA.parent.mkdir(exist_ok=True)
    sheet.save(C.DATA.parent / "preview.png")
    print(f"skipped {skipped} blank images; check {C.DATA.parent / 'preview.png'}")


def read_etl8g(folder):
    codes = {int.from_bytes(c["kana"].encode("iso2022_jp")[3:5], "big"): c["id"] for c in C.CLASSES}
    files = sorted(p for p in pathlib.Path(folder).rglob("ETL8G_*") if p.suffix.upper() != ".INFO")
    if not files:
        raise SystemExit(f"no ETL8G_* files under {folder}")
    for fno, path in enumerate(files):
        data = path.read_bytes()
        for n in range(len(data) // REC):
            rec = data[n * REC:(n + 1) * REC]
            label = codes.get(int.from_bytes(rec[2:4], "big"))
            if label is None:
                continue
            px = np.frombuffer(rec, np.uint8, IMG_LEN, IMG_OFF)
            img = np.stack([px >> 4, px & 15], 1).reshape(127, 128) * 17
            small = Image.fromarray(img.astype(np.uint8)).resize((64, 64), Image.BILINEAR)
            yield binarize(small, 40), label, fno * 5 + n // 956      # writer id


def synthetic(font_path, variants=40):
    """PIPELINE SMOKE TEST ONLY. A font is not handwriting."""
    font = ImageFont.truetype(font_path, 48)
    rng = np.random.default_rng(C.CFG["seed"])
    for c in C.CLASSES:
        im = Image.new("L", (64, 64), 0)
        ImageDraw.Draw(im).text((32, 32), c["kana"], 255, font, anchor="mm")
        for w in range(variants):
            yield binarize(jitter(im, rng), 100), c["id"], w


def jitter(im, rng):
    """random rotation, shear and independent x/y scale about the centre"""
    t = rng.uniform(-0.2, 0.2)
    rot = np.array([[np.cos(t), -np.sin(t)], [np.sin(t), np.cos(t)]])
    m = rot @ np.array([[1, rng.uniform(-0.15, 0.15)], [0, 1]]) @ np.diag(rng.uniform(0.85, 1.15, 2))
    inv = np.linalg.inv(m)
    off = 32 - inv @ [32, 32]
    return im.transform((64, 64), Image.AFFINE,
                        (inv[0, 0], inv[0, 1], off[0], inv[1, 0], inv[1, 1], off[1]), Image.BILINEAR)


def main():
    ap = argparse.ArgumentParser()
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--etl", help="folder with the unzipped ETL8G files")
    g.add_argument("--synthetic", action="store_true")
    g.add_argument("--images", help="folder containing one sub-folder per character")
    ap.add_argument("--font", help="Japanese font file for --synthetic")
    a = ap.parse_args()
    if a.images:
        samples = list(read_folders(a.images))
    elif a.etl:
        samples = list(read_etl8g(a.etl))
    else:
        font = a.font or subprocess.check_output(["fc-match", "-f", "%{file}", ":lang=ja"], text=True)
        samples = list(synthetic(font))
    canvases, y, writer = map(np.array, zip(*samples))
    missing = set(range(C.N_CLASSES)) - set(y.tolist())
    assert not missing, f"classes with no samples: {missing}"

    # split by WRITER so nobody appears in both training and test
    rng = np.random.default_rng(C.CFG["seed"])
    ids = rng.permutation(np.unique(writer))
    n_val = max(1, round(len(ids) * 0.15))
    split = np.zeros(len(y), np.int8)
    split[np.isin(writer, ids[:n_val])] = 1
    split[np.isin(writer, ids[n_val:2 * n_val])] = 2

    extra = [(np.asarray(jitter(Image.fromarray(canvases[i]), rng)), y[i])
             for i in np.flatnonzero(split == 0) for _ in range(C.CFG["augment"])]
    if extra:
        ex, ey = zip(*extra)
        canvases = np.concatenate([canvases, binarize(np.stack(ex), 100)])
        y = np.concatenate([y, ey])
        split = np.concatenate([split, np.zeros(len(ey), np.int8)])

    x, keep = C.preprocess_all(canvases)
    C.DATA.parent.mkdir(exist_ok=True)
    np.savez_compressed(C.DATA, x=x[keep], y=y[keep], split=split[keep])
    print("train/val/test:", [int((split[keep] == s).sum()) for s in range(3)])


if __name__ == "__main__":
    main()
