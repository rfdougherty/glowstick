"""Figures for the design proposal (docs/design/controller-v2.md): what a board's gamut and white
spectra look like next to the v1 board.

    uv run design_figures.py --leds royal_blue,blue,...           # against the current 7
    uv run design_figures.py --leds ... --compare current7 --name design

Writes out/<name>/:
  gamut_v1_v2.png        u'v' gamut of the board, with the comparison board's hull dashed
  smoothness_v1_v2.png   the same, side by side with the comparison board, on one scale
  led_spectra.png        every LED's absolute spectrum at the drive current
  white_spd.png          the board's fidelity whites (max TM-30 Rf, >= 60% of the brightest white)
"""

from __future__ import annotations

import argparse

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

from glowspec import metrics as M
from glowspec import plots
from glowspec.leds import ROOT, load_library
from select8 import DRIVE, LM_ABS, led_for

CCTS = (2700, 4000, 6500)


def smooth_whites(leds, floor=LM_ABS[0]):
    """The smoothest white at each CCT with at least `floor` lm (the mix the search tables quote).
    A board that can't reach the floor gets its brightest smooth white instead, flagged with '*'."""
    out, short = [], []
    for cct in CCTS:
        try:
            out.append(M.white_smooth(leds, cct, lm_min=floor))
        except ValueError:
            out.append(M.white_smooth(leds, cct, lm_frac=1.0))
            short.append(cct)
    return out, short


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--leds", required=True, help="comma-separated LED keys of the board")
    ap.add_argument("--label", default="v2", help="the board's name in the figures")
    ap.add_argument("--compare", default="current7",
                    help="board name in leds.toml to compare against, or comma-separated LED keys")
    ap.add_argument("--compare-label", default="v1")
    ap.add_argument("--name", default="design")
    a = ap.parse_args()

    lib, boards = load_library()
    leds = [led_for(lib, k).at(DRIVE) for k in a.leds.split(",")]
    ref_keys = a.compare.split(",") if "," in a.compare else boards[a.compare]["leds"]
    ref = [led_for(lib, k).at(DRIVE) for k in ref_keys]
    out = ROOT / "out" / a.name
    out.mkdir(parents=True, exist_ok=True)
    g, gr = M.gamut(leds), M.gamut(ref)
    lab = f"{a.label}: {len(leds)} LEDs, {100 * g.locus_uv:.1f}% of visible"
    rlab = f"{a.compare_label}: {len(ref)} LEDs, {100 * gr.locus_uv:.1f}% of visible"

    fig, ax = plt.subplots(figsize=(8, 8.2), dpi=140)
    plots.chromaticity(ax, leds, "uv", f"Gamut, CIE 1976 u′v′: {a.label} against {a.compare_label}",
                       compare=ref, compare_label=rlab, label=lab)
    fig.tight_layout()
    fig.savefig(out / "gamut_v1_v2.png")
    plt.close(fig)

    w2, s2 = smooth_whites(leds)
    w1, s1 = smooth_whites(ref)
    floor = f"Smoothest white with at least {LM_ABS[0]:.0f} lm on the Planckian locus; grey: outside 400–700 nm, " \
            "which the smoothness metric ignores (0 = identical to the reference)."
    short = [f"{a.compare_label} {c} K" for c in s1] + [f"{a.label} {c} K" for c in s2]
    note = floor + (f"  Can't reach {LM_ABS[0]:.0f} lm, shown at its maximum: {', '.join(short)}." if short else "")
    plots.smoothness_compare_figure({rlab.split(':')[0] + f" ({len(ref)} LEDs)": w1,
                                     lab.split(':')[0] + f" ({len(leds)} LEDs)": w2},
                                    out / "smoothness_v1_v2.png",
                                    f"White spectra against daylight/blackbody: {a.compare_label} and {a.label}", note)
    plots.led_spectra_figure(leds, out / "led_spectra.png",
                             f"{a.label}: the {len(leds)} LEDs at {DRIVE} mA (datasheet models), absolute scale",
                             "Labels give each LED's luminous flux at full duty. Near-UV violet and deep red carry "
                             "power but almost no lumens. The two panels have different scales.")
    fid = [M.white_best(leds, cct, "Rf", lm_frac=0.6) for cct in CCTS]
    plots.spectra_figure(leds, fid, out / "white_spd.png",
                         f"{a.label}: LED spectra and fidelity whites (max TM-30 Rf, ≥ 60% of the brightest white)")
    for name, ws in ((a.compare_label, w1), (a.label, w2), (a.label + " fidelity", fid)):
        print(name, " ".join(f"{w.cct:.0f}K smooth {w.q['smooth']:.2f} Rf {w.q['Rf']:.0f} {w.lumens:.0f} lm" for w in ws))
    print(f"gamut {a.label} {100 * g.locus_uv:.1f}%  {a.compare_label} {100 * gr.locus_uv:.1f}%  -> {out}")


if __name__ == "__main__":
    main()
