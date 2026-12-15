"""Digitize the Nichia NVSW519A-V1 5700 K R9080 spectrum from its specification's vector plot.

The "Spectrum" plot on PDF page 26 (printed p. 25) of STS-DA1-6597E
(https://led-ld.nichia.co.jp/api/data/spec/led/NVSW519AT-V1-E(6597E)R70%20R8000%20R9080.pdf)
is vector art: one ~275-segment path. This reads that path and writes
data/nichia_519a_spd.csv (350..800 nm, 1 nm, peak-normalized, column nichia519a_5700).

    uv run --with pymupdf extract_nichia_spd.py path/to/nichia_spec.pdf
"""

import sys
from pathlib import Path

import numpy as np

PAGE = 26  # 1-based PDF page
# Plot frame (PDF points, from the frame rectangle): x 350..800 nm, y 0..1.0.
FX0, FX1 = 151.1543, 501.6898
FY0, FY1 = 349.8695, 171.3100


def main(pdf: str, out: Path) -> None:
    import pymupdf

    page = pymupdf.open(pdf)[PAGE - 1]
    curve = max(page.get_drawings(), key=lambda d: len(d["items"]))
    if len(curve["items"]) < 200:
        sys.exit("spectrum path not found (expected the longest path on the page)")
    pts = np.array([(p.x, p.y) for it in curve["items"] if it[0] == "l" for p in it[1:3]])
    nm = 350 + (pts[:, 0] - FX0) * 450 / (FX1 - FX0)
    val = (FY0 - pts[:, 1]) / (FY0 - FY1)
    order = np.argsort(nm, kind="stable")
    nm, val = nm[order], val[order]
    wl = np.arange(350, 801)
    v = np.clip(np.interp(wl, nm, val, left=0.0, right=0.0), 0, None)
    v /= v.max()
    half = wl[v >= 0.5]
    print(f"path: {len(pts)} points, {nm.min():.0f}-{nm.max():.0f} nm; peak {wl[v.argmax()]} nm, "
          f"50% span {half[0]}-{half[-1]} nm")
    with out.open("w") as f:
        f.write("# Digitized from Nichia NVSW519A-V1 specification STS-DA1-6597E p25 (vector path): "
                "5700 K R9080 at IFP=1400 mA and Tj=25 C; peak-normalized (extract_nichia_spd.py)\n")
        f.write("wavelength_nm,nichia519a_5700\n")
        for w, x in zip(wl, v):
            f.write(f"{w},{x:.4f}\n")
    print(f"wrote {out}")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(sys.argv[1], Path(__file__).parent / "data" / "nichia_519a_spd.csv")
