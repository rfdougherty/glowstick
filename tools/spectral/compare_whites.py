"""What do high-CRI white LEDs add? Score the recommended boards with and without them.

    uv run compare_whites.py --jobs 12

A white sits inside the gamut hull, so it adds no gamut; the question is whether it buys
fidelity, smoothness or lumens. Compares, with select8.score (same metrics as the search):

- the 14-LED balanced board, plus each white, plus both, plus a non-white 15th LED (control),
  and with a white in far-red's place (still 14 channels: the ESP32's pin limit);
- the 8-LED balanced board (S3 alone), plus a white, and with a white in place of each LED.

Writes out/whites/report.md.
"""

from __future__ import annotations

import argparse
from concurrent.futures import ProcessPoolExecutor

import numpy as np

from glowspec.leds import ROOT
from select8 import LM_ABS, score

B14 = ("royal_blue", "blue", "cyan", "green", "lime", "amber", "pc_amber", "red_orange", "red", "deep_red",
       "violet_405", "violet_425", "sky_blue", "far_red")
B8 = ("royal_blue", "cyan", "lime", "pc_amber", "red_orange", "violet_405", "sky_blue", "deep_red_670")
CURRENT7 = ("royal_blue", "blue", "cyan", "green", "lime", "amber", "deep_red")
WHITES = ("white_2700", "white_4000", "white_5700")
# The recommended 14 (proposal §6.3): amber and 660 nm deep red out, 670 nm deep red and a white in.
NEW14 = ("royal_blue", "blue", "cyan", "green", "lime", "pc_amber", "red_orange", "red", "violet_405",
         "violet_425", "sky_blue", "deep_red_670", "far_red", "white_4000")


def boards() -> list[tuple[str, tuple[str, ...]]]:
    out = [("current 7", CURRENT7)]
    for w in WHITES:
        out.append((f"current 7 + {w}", CURRENT7 + (w,)))
    out.append(("current 7 + all three whites", CURRENT7 + WHITES))
    out.append(("14 balanced", B14))
    for w in WHITES:
        out.append((f"14 + {w} (15)", B14 + (w,)))
    out.append(("14 + 2700 and 4000 (16)", B14 + ("white_2700", "white_4000")))
    # Controls: any 15th LED adds lumens. Is a white better than another colour channel?
    for k in ("lime#2", "pc_amber#2", "deep_red_670"):
        out.append((f"14 + {k} (15, control)", B14 + (k,)))
    for w in WHITES:
        out.append((f"14 − far_red + {w}", tuple(k for k in B14 if k != "far_red") + (w,)))
    out.append(("14 − far_red − violet_405 + 2700 and 4000",
                tuple(k for k in B14 if k not in ("far_red", "violet_405")) + ("white_2700", "white_4000")))
    # The recommended 14 with a white: which CCT, and what a second (cool) white adds.
    out.append(("new 14 (4000 K white)", NEW14))
    for w in ("white_2700", "white_5700"):
        out.append((f"new 14 with {w} for white_4000", tuple(k for k in NEW14 if k != "white_4000") + (w,)))
    out.append(("new 14 + white_5700 (15)", NEW14 + ("white_5700",)))
    out.append(("new 14 + white_2700 (15)", NEW14 + ("white_2700",)))
    out.append(("new 14 − far_red + white_5700", tuple(k for k in NEW14 if k != "far_red") + ("white_5700",)))
    out.append(("new 14 + 2700 and 5700 (16, three whites)", NEW14 + ("white_2700", "white_5700")))
    out.append(("8 balanced", B8))
    for w in WHITES:
        out.append((f"8 + {w} (9)", B8 + (w,)))
        for k in B8:
            out.append((f"8 − {k} + {w}", tuple(x for x in B8 if x != k) + (w,)))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--jobs", type=int, default=None)
    a = ap.parse_args()
    bs = boards()
    with ProcessPoolExecutor(a.jobs) as ex:
        rows = list(ex.map(score, [k for _, k in bs], [None] * len(bs), [4] * len(bs)))

    f = lambda v, p=1: "nan" if v != v else f"{v:.{p}f}"
    hdr = ["| board | n | visible % | max lm (2700/4000/6500) | Rf ≥500 lm (2700/4000/6500) | Rf ≥800 lm min | "
           "Rf (≥60% max) min | R9 min | smooth (2700/4000/6500) |", "|---|---|---|---|---|---|---|---|---|"]

    def line(name, keys, r):
        cc = (2700, 4000, 6500)
        return (f"| {name} | {len(keys)} | {100 * r['locus_uv']:.1f} | "
                f"{' / '.join(f(r[f'lmax{c}'], 0) for c in cc)} | {' / '.join(f(r[f'Rf500_{c}']) for c in cc)} | "
                f"{f(r['Rf800_min'])} | {f(r['Rf_min'])} | {f(r['R9_min'], 0)} | "
                f"{' / '.join(f(r[f'smooth{c}'], 2) for c in cc)} |")

    L = ["# High-CRI whites: what they add", "",
         "Luminus SST-20-WH Gen 2 (2700 K and 4000 K, CRI > 95), spectra traced from the datasheet "
         "(`extract_raster_spd.py`), and Nichia NVSW519A-V1 5700 K R9080 (Ra 93 typ, R9 ≥ 80; "
         "`extract_nichia_spd.py`). Every LED at 700 mA. Metrics as in `select8.py`: *max lm* is the brightest "
         "white on the Planckian locus at each CCT; *Rf ≥500 lm* is the best TM-30 Rf with the white at least "
         "that bright; *smooth* is the relative RMS difference from the reference illuminant of the smoothest "
         "white ≥ 500 lm (lower is better).", ""]
    groups = [("Current 7-LED board", lambda n: n.startswith("current")),
              ("14-LED board", lambda n: n.startswith("14")),
              ("Recommended 14-LED board (§6.3) and the 5700 K white", lambda n: n.startswith("new")),
              ("8-LED board (S3 alone)", lambda n: n.startswith("8"))]
    for title, pred in groups:
        sel = [(n, k, r) for (n, k), r in zip(bs, rows) if pred(n)]
        if title.startswith("8"):  # keep the base, the +white rows, and the best swap per white
            keep = [s for s in sel if "−" not in s[0]]
            for w in WHITES:
                sw = [s for s in sel if "−" in s[0] and s[0].endswith(w)]
                sw.sort(key=lambda s: (-(s[2]["Rf500_min"] if s[2]["Rf500_min"] == s[2]["Rf500_min"] else -1e9),
                                       -s[2]["locus_uv"]))
                keep += sw[:3]
            sel = keep
        L += [f"## {title}", ""] + hdr + [line(n, k, r) for n, k, r in sel] + [""]
    (ROOT / "out" / "whites").mkdir(parents=True, exist_ok=True)
    (ROOT / "out" / "whites" / "report.md").write_text("\n".join(L) + "\n")
    print("\n".join(L))


if __name__ == "__main__":
    main()
