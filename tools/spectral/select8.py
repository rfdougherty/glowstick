"""Search LED combinations for an N-LED board (default 8): colour gamut vs. white-light quality.

    uv run select8.py                     # every 8-of-12 combination from leds.toml
    uv run select8.py --n 8 --exclude far_red --jobs 8
    uv run select8.py --bins 40           # also run bin-spread Monte Carlo on the picks

For each combination: gamut (u'v' area, coverage of the visible gamut / Rec.2020) and, at
2700, 4000 and 6500 K, the white mix that maximizes TM-30 Rf on the Planckian locus. Writes
out/select<N>/results.csv, pareto.png and report.md, and evaluates the picks with evaluate.py.
"""

from __future__ import annotations

import argparse
import csv
import itertools
from dataclasses import replace
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

from evaluate import CCTS, evaluate
from glowspec import metrics as M
from glowspec.leds import ROOT, load_library

DRIVE = 700
LM_FRAC = 0.6   # every white keeps >= 60% of the brightest white the board can make at that colour
LM_ABS = (500.0, 800.0)  # absolute floors (lm) for the "bright" whites, comparable between boards
                         # of any size; 500 lm is about the current board's brightest 2700 K white


def led_for(lib, key: str):
    """'lime#2' is a second lime: the same LED type, as its own channel."""
    base = key.split("#")[0]
    l = lib[base]
    return l if base == key else replace(l, key=key)


def score(keys: tuple[str, ...], wl_override: dict | None = None, starts: int = 2) -> dict:
    lib, _ = load_library()
    leds = []
    for k in keys:
        l = led_for(lib, k).at(DRIVE)
        if wl_override and k in wl_override:
            l = l.with_wl(wl_override[k])
        leds.append(l)
    g = M.gamut(leds)
    r = {"leds": "+".join(keys), "area_uv": g.area_uv, "locus_uv": g.locus_uv, "rec2020_uv": g.rec2020_uv,
         "pointer_uv": g.pointer_uv, "hull": "+".join(g.hull_keys)}
    for cct in CCTS:
        r[f"lmax{cct}"], _ = M.max_lumens(leds, M.target_xy(cct))
        for floor in LM_ABS:  # NaN when the board can't make a white this bright
            ok = r[f"lmax{cct}"] >= floor
            r[f"Rf{floor:.0f}_{cct}"] = (M.white_best(leds, cct, "Rf", starts=starts, lm_min=floor).q["Rf"]
                                         if ok else np.nan)
        w = M.white_best(leds, cct, "Rf", starts=starts, lm_frac=LM_FRAC)
        r[f"smooth{cct}"] = (M.white_smooth(leds, cct, lm_min=LM_ABS[0]).q["smooth"]
                             if r[f"lmax{cct}"] >= LM_ABS[0] else np.nan)
        r[f"Rf{cct}"] = w.q["Rf"]
        r[f"Ra{cct}"] = w.q["Ra"]
        r[f"R9_{cct}"] = w.q["R9"]
        r[f"lm{cct}"] = w.lumens
    r["Rf_min"] = min(r[f"Rf{c}"] for c in CCTS)
    r["Rf_mean"] = float(np.mean([r[f"Rf{c}"] for c in CCTS]))
    r["R9_min"] = min(r[f"R9_{c}"] for c in CCTS)
    r["smooth_mean"] = float(np.mean([r[f"smooth{c}"] for c in CCTS]))
    r["lm_min"] = min(r[f"lm{c}"] for c in CCTS)
    r["lmax_min"] = min(r[f"lmax{c}"] for c in CCTS)
    for floor in LM_ABS:  # NaN if any CCT can't reach the floor
        r[f"Rf{floor:.0f}_min"] = float(np.min([r[f"Rf{floor:.0f}_{c}"] for c in CCTS]))
    return r


def nz(v: float, bad: float = -1e9) -> float:
    """NaN (floor not reachable) ranks last."""
    return bad if v != v else v


def pareto(rows, a="locus_uv", b="Rf_min"):
    rows = [r for r in rows if r[a] == r[a] and r[b] == r[b]]
    front = []
    for r in rows:
        if not any(o[a] >= r[a] and o[b] >= r[b] and (o[a] > r[a] or o[b] > r[b]) for o in rows):
            front.append(r)
    return sorted(front, key=lambda r: r[a])


def bin_spread(keys, n, seed=0):
    """Monte Carlo over each LED's wavelength bin range (uniform)."""
    lib, _ = load_library()
    rng = np.random.default_rng(seed)
    jobs = []
    for _ in range(n):
        ov = {k: rng.uniform(*lib[k].wl_range) for k in keys if lib[k].wl_range[1] > lib[k].wl_range[0]}
        jobs.append(ov)
    return jobs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--n", type=int, default=8)
    ap.add_argument("--exclude", default="", help="comma-separated LED keys to leave out")
    ap.add_argument("--require", default="", help="comma-separated LED keys every board must have")
    ap.add_argument("--jobs", type=int, default=None)
    ap.add_argument("--bins", type=int, default=0, help="Monte Carlo samples per pick for bin spread")
    ap.add_argument("--name", help="output folder name (default select<N>)")
    ap.add_argument("--dup", default="", help="comma-separated LED keys that may appear twice (e.g. lime,pc_amber)")
    a = ap.parse_args()

    lib, boards = load_library()
    pool_keys = [k for k in lib if k not in set(filter(None, a.exclude.split(",")))]
    req = set(filter(None, a.require.split(",")))
    pool_keys += [f"{k}#2" for k in filter(None, a.dup.split(","))]
    # A second copy only alongside the first (otherwise it's the same board as the first alone).
    combos = [c for c in itertools.combinations(pool_keys, a.n)
              if req <= set(c) and all(k.split("#")[0] in c for k in c if "#" in k)]
    tag = a.name or f"select{a.n}"
    out = ROOT / "out" / tag
    out.mkdir(parents=True, exist_ok=True)
    print(f"{len(combos)} combinations of {a.n} from {len(pool_keys)} candidates")

    with ProcessPoolExecutor(a.jobs) as ex:
        rows = list(ex.map(score, combos, chunksize=4))
        current = score(tuple(boards["current7"]["leds"]))
    current["leds"] = "current7: " + current["leds"]

    with (out / "results.csv").open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]))
        w.writeheader()
        w.writerows(sorted(rows, key=lambda r: -r["Rf_min"]))

    front = pareto(rows)
    cur7 = set(boards["current7"]["leds"])
    plus1 = sorted((r for r in rows if cur7 <= set(r["leds"].split("+"))), key=lambda r: -r["Rf_min"])

    # Balanced: at least as bright as the current board, within 1 Rf (whites ≥ 500 lm)
    # of the best such board, then the largest gamut.
    bright = [r for r in rows if r["lmax_min"] >= current["lmax_min"]] or rows
    best85 = max(nz(r["Rf500_min"]) for r in bright)
    picks = {
        "best_fidelity": max(rows, key=lambda r: (round(r["Rf_min"], 1), r["locus_uv"])),
        "brightest": max(rows, key=lambda r: (round(r["lmax_min"]), nz(r["Rf500_min"]))),
        "best_gamut": max(rows, key=lambda r: (round(r["locus_uv"], 4), r["Rf_min"])),
        "balanced": max((r for r in bright if nz(r["Rf500_min"]) >= best85 - 1.0), key=lambda r: r["locus_uv"]),
        "best_smooth": min(rows, key=lambda r: nz(r["smooth_mean"], 1e9)),
        "current7_plus_one": plus1[0] if plus1 else None,
    }

    # Figure: fidelity vs gamut, and fidelity vs brightness (two panels, one y-axis each).
    fig, axes = plt.subplots(1, 2, figsize=(14, 6), dpi=130)
    panels = [("locus_uv", 100, "Rf_min", "gamut: % of all visible chromaticities (CIE 1976 u′v′)",
               f"worst-case TM-30 Rf, whites ≥ {100 * LM_FRAC:.0f}% of max brightness", "gamut vs. fidelity"),
              ("lmax_min", 1, "Rf500_min", "brightest white the board can make (lm, worst of 2700/4000/6500 K)",
               f"worst-case TM-30 Rf, whites ≥ {LM_ABS[0]:.0f} lm", "brightness vs. fidelity")]
    for ax, (xk, xs, yk, xl, yl, title) in zip(axes, panels):
        ax.scatter([r[xk] * xs for r in rows], [r[yk] for r in rows], s=12, color="#9aa7b8", lw=0,
                   label=f"all {len(rows)} combinations")
        fr = pareto(rows, xk, yk)
        ax.plot([r[xk] * xs for r in fr], [r[yk] for r in fr], color="#3b4a5e", lw=1.5, marker="o", ms=4,
                label="Pareto front")
        ax.scatter([current[xk] * xs], [current[yk]], s=70, marker="s", color="#222222", edgecolor="white",
                   lw=1.5, zorder=5, label="current 7-LED board")
        for i, (name, r) in enumerate(picks.items()):
            if r:
                ax.scatter([r[xk] * xs], [r[yk]], s=40, facecolor="none", edgecolor="#222222", lw=1.2, zorder=5)
                ax.annotate(name.replace("_", " "), (r[xk] * xs, r[yk]), (8, 10 - 9 * (i % 3)),
                            textcoords="offset points", fontsize=8, color="#222222")
        ax.set_xlabel(xl)
        ax.set_ylabel(yl)
        ax.set_title(f"{a.n}-LED boards: {title}", loc="left", fontsize=10)
        ax.grid(color="#d9d9d9", lw=0.5)
        ax.legend(fontsize=8, frameon=False, loc="lower left")
    fig.tight_layout()
    fig.savefig(out / "pareto.png")
    plt.close(fig)

    spread = {}
    if a.bins:
        for name, r in picks.items():
            if not r:
                continue
            keys = tuple(r["leds"].split("+"))
            with ProcessPoolExecutor(a.jobs) as ex:
                res = list(ex.map(score, [keys] * a.bins, bin_spread(keys, a.bins), [1] * a.bins))
            spread[name] = {m: (np.percentile([q[m] for q in res], 5), np.percentile([q[m] for q in res], 95))
                            for m in ("locus_uv", "Rf_min", "R9_min", "lmax_min")}

    hdr = ("| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |\n"
           "|---|---|---|---|---|---|---|---|---|---|---|")
    line = lambda n, r: (f"| {n} | {r['leds']} | {100 * r['locus_uv']:.1f} | {100 * r['rec2020_uv']:.1f} | "
                         f"{r['lmax_min']:.0f} | {r['Rf_min']:.1f} | {r['R9_min']:.0f} | {r['lm_min']:.0f} | "
                         f"{r['Rf500_min']:.1f} | {r['Rf800_min']:.1f} | {r['smooth_mean']:.2f} |")
    led_tab = ["| LED | part | lm | mW | source |", "|---|---|---|---|---|"]
    for k in pool_keys:
        l = led_for(lib, k).at(DRIVE)
        led_tab.append(f"| {k} | {l.part} | {l.lumens():.0f} | {1000 * l.watts():.0f} | {l.source} |")
    L = [f"# {a.n}-LED selection", "",
         f"{len(combos)} combinations of {a.n} from: {', '.join(pool_keys)}. Drive {DRIVE} mA each. "
         f"White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least "
         f"{100 * LM_FRAC:.0f}% of the brightest white the board can make at each; the *≥500/800 lm* "
         "columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, "
         "*lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference "
         "illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like "
         "daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of "
         "the best such board, then the largest gamut.", "",
         "![pareto](pareto.png)", "", "## Candidate LEDs at the drive current", ""] + led_tab + [
         "", "Gamut corners made by LEDs with almost no lumens (violet, far-red) are real but dim colours.",
         "", "## Picks", "", hdr, line("current 7", current)]
    L += [line(n.replace("_", " "), r) for n, r in picks.items() if r]
    L += ["", "## Pareto front: gamut vs Rf", "", hdr] + [line("", r) for r in front]
    L += ["", "## Pareto front: brightness vs Rf (≥500 lm)", "", hdr] + [line("", r) for r in pareto(rows, "lmax_min", "Rf500_min")]
    L += ["", "## Current 7 + one more LED", "", hdr] + [line("", r) for r in plus1]
    if spread:
        L += ["", f"## Bin spread ({a.bins} random draws within each LED's wavelength bins, 5th-95th percentile)", "",
              "| board | visible % | max lm | Rf min | R9 min |", "|---|---|---|---|---|"]
        for n, s in spread.items():
            L.append(f"| {n.replace('_', ' ')} | {100 * s['locus_uv'][0]:.1f}–{100 * s['locus_uv'][1]:.1f} | "
                     f"{s['lmax_min'][0]:.0f}–{s['lmax_min'][1]:.0f} | "
                     f"{s['Rf_min'][0]:.1f}–{s['Rf_min'][1]:.1f} | {s['R9_min'][0]:.0f}–{s['R9_min'][1]:.0f} |")
    (out / "report.md").write_text("\n".join(L) + "\n")
    print("\n".join(L))

    for name, r in picks.items():
        if r:
            keys = r["leds"].split("+")
            evaluate([led_for(lib, k) for k in keys], f"{tag}_{name}", f"{a.n}-LED candidate: {name.replace('_', ' ')}",
                     DRIVE, lm_frac=LM_FRAC)


if __name__ == "__main__":
    main()
