"""Digitize the LUXEON Rebel spectral plots (DS68 Fig. 1a/1b) from the PDF's vector paths.

The plots on page 7 of the DS68 datasheet
(https://luxeonstar.com/wp-content/uploads/documentation/ds68.pdf) are vector curves, so this recovers the
real published spectra rather than tracing an image. Writes data/luxeon_rebel_spd.csv
(wavelength 400..800 nm in 1 nm steps, one peak-normalized column per colour).

    uv run extract_datasheet_spd.py ds68.pdf     # a downloaded copy of DS68
    uv run extract_datasheet_spd.py              # tries to download it (the site may refuse)

Needs `pdftocairo` (poppler).
"""

import re
import subprocess
import sys
import tempfile
import urllib.request
from pathlib import Path

import numpy as np

DS68_URL = "https://luxeonstar.com/wp-content/uploads/documentation/ds68.pdf"

# Both plots: x axis 400..800 nm from page-x 157.565 to 455.941 (ticks every 50 nm).
X0, X1 = 157.5652, 455.9414
PX_PER_NM = (X1 - X0) / 400.0

# Stroke colours as written by pdftocairo, in legend order.
COLOURS = {
    "75.720215%, 11.755371%, 14.355469%": "deep_red",
    "92.980957%, 11.483765%, 14.035034%": "red",
    "93.870544%, 22.05658%, 12.255859%": "red_orange",
    "97.764587%, 68.469238%, 11.930847%": "pc_amber",  # Fig 1a copy
    "93.800354%, 93.225098%, 5.363464%": "amber",
    "14.959717%, 50.434875%, 22.570801%": "green",
    "48.200989%, 82.855225%, 86.688232%": "cyan",
    "47.680664%, 75.874329%, 84.004211%": "blue",
    "23.199463%, 29.597473%, 65.634155%": "royal_blue",
    "100%, 71.798706%, 19.599915%": "pc_amber_1b",  # Fig 1b copy (same curve, other plot)
    "19.599915%, 80.39856%, 19.599915%": "lime",
}


def main(pdf: str, out: Path) -> None:
    with tempfile.TemporaryDirectory() as td:
        if pdf.startswith("http"):
            local = Path(td) / "ds68.pdf"
            try:
                urllib.request.urlretrieve(pdf, local)
            except OSError as e:  # luxeonstar.com refuses some scripted downloads (403)
                sys.exit(f"couldn't download {pdf} ({e}).\nDownload it in a browser and run: "
                         f"uv run extract_datasheet_spd.py path/to/ds68.pdf")
            pdf = str(local)
        svg = Path(td) / "p7.svg"
        subprocess.run(["pdftocairo", "-svg", "-f", "7", "-l", "7", pdf, str(svg)], check=True)
        text = svg.read_text()

    wl = np.arange(400, 801)
    cols: dict[str, np.ndarray] = {}
    for attrs in re.findall(r"<path([^>]*)/>", text):
        m = re.search(r'stroke="rgb\(([^)]+)\)"', attrs)
        if not m or m.group(1) not in COLOURS:
            continue
        name = COLOURS[m.group(1)]
        d = re.search(r'd="([^"]+)"', attrs).group(1)
        if len(d) < 1000 or name in cols:  # skip the short legend swatches
            continue
        tx = float(re.search(r"matrix\(1, 0, 0, -1, ([\d.]+),", attrs).group(1))
        pts = np.array([[float(a), float(b)] for a, b in re.findall(r"[ML] ([-\d.]+) ([-\d.]+)", d)])
        nm = 400 + (tx + pts[:, 0] - X0) / PX_PER_NM
        order = np.argsort(nm)
        nm, val = nm[order], pts[order, 1]
        v = np.interp(wl, nm, val, left=0.0, right=0.0)
        v = np.clip(v, 0, None)
        cols[name] = v / v.max()

    missing = set(COLOURS.values()) - set(cols)
    if missing:
        sys.exit(f"curves not found: {sorted(missing)}")
    # The two PC Amber traces are the same data; keep the Fig 1b one.
    cols["pc_amber"] = cols.pop("pc_amber_1b")

    names = ["royal_blue", "blue", "cyan", "green", "lime", "amber", "pc_amber", "red_orange", "red", "deep_red"]
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("w") as f:
        f.write("# Digitized from LUXEON Rebel Color Line datasheet DS68 (2025-04-23) Fig 1a/1b, peak-normalized.\n")
        f.write("wavelength_nm," + ",".join(names) + "\n")
        for i, w in enumerate(wl):
            f.write(f"{w}," + ",".join(f"{cols[n][i]:.4f}" for n in names) + "\n")
    for n in names:
        v = cols[n]
        half = wl[v >= 0.5]
        print(f"{n:11s} peak {wl[v.argmax()]} nm  FWHM {half[-1] - half[0]} nm")
    print(f"wrote {out}")


if __name__ == "__main__":
    pdf = sys.argv[1] if len(sys.argv) > 1 else DS68_URL
    main(pdf, Path(__file__).parent / "data" / "luxeon_rebel_spd.csv")
