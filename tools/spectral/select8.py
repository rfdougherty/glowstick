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


def score(keys: tuple[str, ...], wl_override: dict | None = None, starts: int = 2) -> dict:
    lib, _ = load_library()
    leds = []
    for k in keys:
        l = lib[k].at(DRIVE)
        if wl_override and k in wl_override:
            l = l.with_wl(wl_override[k])
        leds.append(l)
    g = M.gamut(leds)
    r = {"leds": "+".join(keys), "area_uv": g.area_uv, "locus_uv": g.locus_uv, "rec2020_uv": g.rec2020_uv,
         "pointer_uv": g.pointer_uv, "hull": "+".join(g.hull_keys)}
    for cct in CCTS:
        w = M.white_best(leds, cct, "Rf", starts=starts)
        r[f"Rf{cct}"] = w.q["Rf"]
        r[f"Ra{cct}"] = w.q["Ra"]
        r[f"R9_{cct}"] = w.q["R9"]
        r[f"lm{cct}"] = w.lumens
    r["Rf_min"] = min(r[f"Rf{c}"] for c in CCTS)
    r["Rf_mean"] = float(np.mean([r[f"Rf{c}"] for c in CCTS]))
    r["R9_min"] = min(r[f"R9_{c}"] for c in CCTS)
    return r


def pareto(rows, a="locus_uv", b="Rf_min"):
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
    a = ap.parse_args()

    lib, boards = load_library()
    pool_keys = [k for k in lib if k not in set(filter(None, a.exclude.split(",")))]
    req = set(filter(None, a.require.split(",")))
    combos = [c for c in itertools.combinations(pool_keys, a.n) if req <= set(c)]
    out = ROOT / "out" / f"select{a.n}"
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

    picks = {
        "best_fidelity": max(rows, key=lambda r: (round(r["Rf_min"], 1), r["locus_uv"])),
        "best_gamut": max(rows, key=lambda r: (round(r["locus_uv"], 4), r["Rf_min"])),
        # Balanced: the largest gamut among boards within 1 Rf point of the best worst-case Rf.
        "balanced": max((r for r in rows if r["Rf_min"] >= max(x["Rf_min"] for x in rows) - 1.0),
                        key=lambda r: r["locus_uv"]),
        "current7_plus_one": plus1[0] if plus1 else None,
    }

    # Figure: gamut vs fidelity for every combination.
    fig, ax = plt.subplots(figsize=(9, 6), dpi=130)
    x = np.array([r["locus_uv"] for r in rows]) * 100
    y = np.array([r["Rf_min"] for r in rows])
    ax.scatter(x, y, s=12, color="#9aa7b8", lw=0, label=f"all {len(rows)} combinations")
    ax.plot([r["locus_uv"] * 100 for r in front], [r["Rf_min"] for r in front], color="#3b4a5e", lw=1.5,
            marker="o", ms=4, label="Pareto front")
    ax.scatter([current["locus_uv"] * 100], [current["Rf_min"]], s=70, marker="s", color="#222222",
               edgecolor="white", lw=1.5, zorder=5, label="current 7-LED board")
    for name, r in picks.items():
        if r:
            ax.annotate(name.replace("_", " "), (r["locus_uv"] * 100, r["Rf_min"]),
                        (8, -12 if name == "current7_plus_one" else 6), textcoords="offset points", fontsize=8, color="#222222")
            ax.scatter([r["locus_uv"] * 100], [r["Rf_min"]], s=40, facecolor="none", edgecolor="#222222", lw=1.2, zorder=5)
    ax.set_xlabel("gamut: % of all visible chromaticities covered (CIE 1976 u′v′)")
    ax.set_ylabel("worst-case TM-30 Rf over 2700 / 4000 / 6500 K")
    ax.set_title(f"{a.n}-LED boards: colour gamut vs. white-light fidelity", loc="left", fontsize=10)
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
                            for m in ("locus_uv", "Rf_min", "R9_min")}

    cols = ["locus_uv", "rec2020_uv", "Rf_min", "Rf_mean", "R9_min", "lm4000"]
    hdr = "| board | LEDs | visible % | Rec.2020 % | Rf min | Rf mean | R9 min | lm @4000 K |\n|---|---|---|---|---|---|---|---|"
    line = lambda n, r: (f"| {n} | {r['leds']} | {100 * r['locus_uv']:.1f} | {100 * r['rec2020_uv']:.1f} | {r['Rf_min']:.1f} | "
                         f"{r['Rf_mean']:.1f} | {r['R9_min']:.0f} | {r['lm4000']:.0f} |")
    L = [f"# {a.n}-LED selection", "",
         f"{len(combos)} combinations of {a.n} from: {', '.join(pool_keys)}. Drive {DRIVE} mA each. "
         "White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K.", "",
         "![pareto](pareto.png)", "", "## Picks", "", hdr, line("current 7", current)]
    L += [line(n.replace("_", " "), r) for n, r in picks.items() if r]
    L += ["", "## Pareto front (gamut vs worst-case Rf)", "", hdr] + [line("", r) for r in front]
    L += ["", "## Current 7 + one more LED", "", hdr] + [line("", r) for r in plus1]
    if spread:
        L += ["", f"## Bin spread ({a.bins} random draws within each LED's wavelength bins, 5th-95th percentile)", "",
              "| board | visible % | Rf min | R9 min |", "|---|---|---|---|"]
        for n, s in spread.items():
            L.append(f"| {n.replace('_', ' ')} | {100 * s['locus_uv'][0]:.1f}–{100 * s['locus_uv'][1]:.1f} | "
                     f"{s['Rf_min'][0]:.1f}–{s['Rf_min'][1]:.1f} | {s['R9_min'][0]:.0f}–{s['R9_min'][1]:.0f} |")
    (out / "report.md").write_text("\n".join(L) + "\n")
    print("\n".join(L))

    for name, r in picks.items():
        if r:
            keys = r["leds"].split("+")
            evaluate([lib[k] for k in keys], f"select{a.n}_{name}", f"{a.n}-LED candidate: {name.replace('_', ' ')}",
                     DRIVE)


if __name__ == "__main__":
    main()
