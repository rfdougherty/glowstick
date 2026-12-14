"""Digitize the Luminus SST-20-WH Gen 2 spectra (high-CRI whites) from the datasheet's raster plot.

The "Relative Spectral Power Distribution" plot on page 8 of PDS-003367
(https://download.luminus.com/datasheets/Luminus_SST-20-WH_Gen%202_Datasheet.pdf) is a bitmap,
not vector art, so this traces it by colour. Writes data/white_spd.csv (380..780 nm, 1 nm,
one peak-normalized column per CCT: sst20_2700, sst20_3000, sst20_3500, sst20_4000).

    uv run --with pymupdf extract_raster_spd.py path/to/Luminus_SST-20-WH_Gen_2_Datasheet.pdf

Accuracy: the plot is 900 x 595 px, ~1.84 px per nm and ~4.7 px per 1% of power, so ~0.5 nm
and ~0.3% per sample. Above ~600 nm the four curves lie on top of each other and only the
top-drawn one shows; there a curve that isn't visible takes the centre of all curve pixels
in that column (they agree to within a line width).
"""

import sys
from pathlib import Path

import numpy as np

PAGE = 8          # 1-based
IMAGE = 0         # first image in the page's list (the lower plot; the angular plot is the second)
# Axis calibration (pixel centres of the 380/780 nm and 0/100% gridlines in the 900 x 595 image).
X380, X780 = 124.5, 859.5
Y0, Y100 = 497.5, 23.5
LEGEND = (690, 40, 870, 160)  # x0, y0, x1, y1: masked out
CURVES = {  # legend swatch colours (Excel defaults)
    "sst20_2700": (74, 126, 187),
    "sst20_3000": (190, 75, 72),
    "sst20_3500": (152, 185, 84),
    "sst20_4000": (125, 96, 160),
}
TOL = 45.0  # RGB distance that still counts as the curve (anti-aliased edges are dropped)


def load_image(pdf: str) -> np.ndarray:
    import pymupdf

    doc = pymupdf.open(pdf)
    xref = doc[PAGE - 1].get_images(full=True)[IMAGE][0]
    pix = pymupdf.Pixmap(doc, xref)
    if pix.n - pix.alpha != 3:
        pix = pymupdf.Pixmap(pymupdf.csRGB, pix)
    a = np.frombuffer(pix.samples, np.uint8).reshape(pix.height, pix.width, pix.n)[:, :, :3]
    if a.shape[:2] != (595, 900):
        sys.exit(f"unexpected image size {a.shape[:2]}: the calibration is for 900 x 595")
    return a.astype(float)


def trace(a: np.ndarray) -> dict[str, np.ndarray]:
    h, w, _ = a.shape
    masks = {k: np.linalg.norm(a - np.array(c), axis=2) < TOL for k, c in CURVES.items()}
    x0, y0, x1, y1 = LEGEND
    for m in masks.values():
        m[y0:y1, x0:x1] = False
        m[: int(Y100) - 3] = False
        m[int(Y0) + 3:] = False
    anym = np.logical_or.reduce(list(masks.values()))
    cols = np.arange(int(np.ceil(X380)), int(X780) + 1)
    out = {}
    for k, m in masks.items():
        ys = np.full(len(cols), np.nan)
        for i, x in enumerate(cols):
            r = np.flatnonzero(m[:, x])
            if r.size == 0:
                r = np.flatnonzero(anym[:, x])
                if r.size == 0:
                    continue
            # The topmost run of pixels is the curve (a second run would be another crossing).
            runs = np.split(r, np.flatnonzero(np.diff(r) > 2) + 1)
            ys[i] = runs[0].mean() if len(runs) == 1 else min(runs, key=lambda q: q.mean()).mean()
        nm = 380 + (cols - X380) * 400 / (X780 - X380)
        val = (Y0 - ys) / (Y0 - Y100)
        ok = np.isfinite(val)
        out[k] = (nm[ok], val[ok], (~np.isfinite(val)).sum(), int((m[:, cols].any(0)).sum()), len(cols))
    return out


def main(pdf: str, out: Path) -> None:
    curves = trace(load_image(pdf))
    wl = np.arange(380, 781)
    cols = {}
    for k, (nm, val, missing, own, n) in curves.items():
        v = np.clip(np.interp(wl, nm, val), 0, None)
        # Light 3-point smoothing: the line is ~4 px thick, its centre jitters by a pixel.
        v = np.convolve(np.pad(v, 1, mode="edge"), np.ones(3) / 3, mode="valid")
        cols[k] = v / v.max()
        half = wl[cols[k] >= 0.5]
        print(f"{k}: own colour in {own}/{n} columns, {missing} unresolved; peak {wl[cols[k].argmax()]} nm, "
              f"50% span {half[0]}-{half[-1]} nm")
    with out.open("w") as f:
        f.write("# Digitized from Luminus SST-20-WH Gen 2 datasheet PDS-003367 Rev 06, p8 (raster plot) "
                "at If=350 mA and Tj=85 C; peak-normalized (extract_raster_spd.py)\n")
        f.write("wavelength_nm," + ",".join(cols) + "\n")
        for i, w in enumerate(wl):
            f.write(f"{w}," + ",".join(f"{cols[k][i]:.4f}" for k in cols) + "\n")
    print(f"wrote {out}")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(sys.argv[1], Path(__file__).parent / "data" / "white_spd.csv")
