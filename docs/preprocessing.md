# Preprocessing specification

Input: 64×64 uint8 canvas, 0 paper, 255 ink. Output: 28×28 int8, 0..127, row-major.
Training compiles your C for the PC, so there is one implementation and nothing to mismatch.

1. **Strokes** (done while receiving): canvas = (v×63+127)/255; lines stamped with a 3×3 brush.
2. **Box**: smallest rectangle holding all pixels ≥ 64. None → error.
3. **Fit**: long side → 24. Short side = (short×24 + long/2)/long, at least 1.
4. **Place**: offsets (28−nw)/2 and (28−nh)/2; the rest is 0.
5. **Resize** by area average. Output (i,j) covers source x in [i·w/nw, ceil((i+1)·w/nw)), same for y,
   relative to the box. Value = integer sum / pixel count.
6. **Normalize**: v×127/max (truncate).

Training-only steps in `prepare_dataset.py`: ETL image 128×127 → 64×64, threshold to 0/255;
random rotate/shear/scale on the training split. Real mouse strokes still differ from 1970s pen
scans, so expect lower accuracy on your drawings than the test-set figure.
