"""Evaluate an LED board: colour gamut, white-light colour rendering, figures and a report.

    uv run evaluate.py                          # the current 7-LED board
    uv run evaluate.py --board current7 --firmware
    uv run evaluate.py --leds royal_blue,blue,cyan,green,lime,amber,red_orange,deep_red --name my8

Writes out/<name>/: gamut.png (xy + u'v'), gamut_xy.png (single panel, like the Rec.2020
reference image), spectra.png, report.md.
"""

from __future__ import annotations

import argparse
from pathlib import Path

import numpy as np

from glowspec import metrics as M
from glowspec import plots
from glowspec.firmware import Mixer
from glowspec.leds import ROOT, dominant_wl, load_library, templates, xy

CCTS = (2700, 4000, 6500)


def fmt_q(w: M.WhiteMix) -> str:
    q = w.q
    return (f"| {w.cct:.0f} K | {w.objective} | {q['x']:.4f}, {q['y']:.4f} | {q['duv']:+.4f} | {q['Rf']:.0f} | "
            f"{q['Rg']:.0f} | {q['Ra']:.0f} | {q['R9']:.0f} | {q['smooth']:.2f} | {q['LER']:.0f} | {w.lumens:.0f} | "
            + " ".join(f"{d:.2f}" for d in w.duty) + " |")


def evaluate(leds, name, title, drive_mA, firmware=False, best_metric="Rf", out_root=None, lm_frac=None):
    out = (out_root or ROOT / "out") / name
    out.mkdir(parents=True, exist_ok=True)
    leds = [l.at(drive_mA) for l in leds]
    g = M.gamut(leds)

    whites = []
    for cct in CCTS:
        whites.append(M.white_best(leds, cct, best_metric, lm_frac=lm_frac))
    smooth = [M.white_smooth(leds, cct, lm_frac=lm_frac) for cct in CCTS]
    fw = []
    if firmware:
        mx = Mixer()
        order = [p[0] for p in mx.p]
        assert order == [l.key for l in leds], "firmware port expects the current7 order"
        fw.append(M.white_from_duty(leds, mx.white(), "firmware white()"))
        for cct in CCTS:
            fw.append(M.white_from_duty(leds, mx.mix_kelvin(cct), f"fw v0.2 mixKelvin({cct})"))

    extra = {f"fw {w.objective.split('(')[-1].rstrip(')') if 'Kelvin' in w.objective else 'white'}": np.array([w.q['x'], w.q['y']]) for w in fw}
    plots.gamut_figure(leds, out / "gamut.png", title, extra_xy=extra or None)
    plots.single_xy_figure(leds, out / "gamut_xy.png", title)
    tc = {l.key: templates()[l.template] for l in leds if l.template and l.model == "ohno"}
    plots.spectra_figure(leds, whites, out / "spectra.png", title + ": LED spectra and best white mixes", tc)
    if fw:
        plots.spectra_figure(leds, fw, out / "spectra_firmware.png", title + ": what firmware v0.2 mixed (before the white table)")

    L = [f"# {title}", "", f"Drive current {drive_mA} mA per LED (datasheet output scaled with droop).", "",
         "## LEDs", "",
         "| LED | part | model | peak nm | dominant nm | FWHM nm | x | y | lm | mW |",
         "|---|---|---|---|---|---|---|---|---|---|"]
    for l in leds:
        p = xy(l.spd())
        L.append(f"| {l.label}{'' if l.verified else ' (unverified)'} | {l.part} | {l.model} | {l.peak_wl():.0f} | "
                 f"{dominant_wl(l.spd()):.1f} | {l.fwhm:.0f} | {p[0]:.4f} | {p[1]:.4f} | {l.lumens():.0f} | {1000 * l.watts():.0f} |")
    L += ["", "## Gamut", "",
          f"- Hull (counter-clockwise): {', '.join(g.hull_keys)}; inside the hull: "
          f"{', '.join(l.key for l in leds if l.key not in g.hull_keys) or 'none'}",
          f"- Area: {g.area_xy:.4f} in xy, {g.area_uv:.4f} in u′v′",
          f"- Coverage of Rec.2020: {100 * g.rec2020_xy:.1f}% (xy), {100 * g.rec2020_uv:.1f}% (u′v′)",
          f"- Coverage of Pointer's gamut of real surface colours: {100 * g.pointer_uv:.1f}% (u′v′)",
          f"- Coverage of sRGB: {100 * g.srgb_uv:.1f}%; of all visible chromaticities: {100 * g.locus_uv:.1f}% (u′v′)",
          "", "## White light", "",
          "Rf/Rg: ANSI/IES TM-30-18 fidelity and gamut index. Ra/R9: CIE 13.3. *smooth*: relative RMS "
          "difference from the reference illuminant, 400-700 nm (0 = identical). LER: lm per optical W. "
          "lm: brightest this white can be, with every LED at most 100% duty. Duties in LED order.", "",
          "| CCT | mix | x, y | Duv | Rf | Rg | Ra | R9 | smooth | LER | lm | duty |",
          "|---|---|---|---|---|---|---|---|---|---|---|---|"]
    for w in whites + smooth + fw:
        L.append(fmt_q(w))
    (out / "report.md").write_text("\n".join(L) + "\n")
    print("\n".join(L))
    return g, whites, smooth, fw


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--board", default="current7")
    ap.add_argument("--leds", help="comma-separated LED keys (overrides --board)")
    ap.add_argument("--name")
    ap.add_argument("--drive-mA", type=float)
    ap.add_argument("--firmware", action="store_true", help="also simulate firmware v0.2's mixes (current7 only)")
    ap.add_argument("--metric", default="Rf", choices=["Rf", "Ra"])
    ap.add_argument("--lm-frac", type=float, default=None,
                    help="keep whites at least this fraction of the brightest possible (e.g. 0.6)")
    a = ap.parse_args()
    lib, boards = load_library()
    if a.leds:
        keys = a.leds.split(",")
        name = a.name or "custom"
        title = f"{len(keys)}-LED board: {name}"
        drive = a.drive_mA or 700
    else:
        b = boards[a.board]
        keys, name, title = b["leds"], a.name or a.board, b["description"]
        drive = a.drive_mA or b.get("drive_mA", 700)
    evaluate([lib[k] for k in keys], name, title, drive, a.firmware, a.metric, lm_frac=a.lm_frac)


if __name__ == "__main__":
    main()
