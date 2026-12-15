"""What does each extra LED channel buy? Summarize select8.py runs over board sizes.

    uv run channel_count.py x          # reads out/x8 ... out/x15 (results.csv from select8.py --name xN)

For each LED count N: the best achievable gamut, white fidelity (worst-case Rf with the 60%-of-max
floor, and at absolute 500 and 800 lm floors, which are comparable between sizes), brightness (brightest white) and smoothness over all N-LED boards, and
the 'balanced' board. Writes out/<prefix>_channel_count.png and .md.
"""

from __future__ import annotations

import csv
import sys

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

from glowspec.leds import ROOT

JOINT_RF, JOINT_LM = 98.0, 800.0
INK, MUTED, GRID, LINE = "#222222", "#8a8a8a", "#d9d9d9", "#3b4a5e"


def load(prefix: str) -> dict[int, list[dict]]:
    runs = {}
    for d in sorted((ROOT / "out").glob(f"{prefix}[0-9]*")):
        f = d / "results.csv"
        n = d.name[len(prefix):]
        if f.exists() and n.isdigit():
            rows = list(csv.DictReader(f.open()))
            for r in rows:
                for k, v in r.items():
                    try:
                        r[k] = float(v)
                    except ValueError:
                        pass
            runs[int(n)] = rows
    return runs


def current_row(prefix: str) -> dict | None:
    """The current 7-LED board's line from any report (select8.py scores it in every run)."""
    for d in sorted((ROOT / "out").glob(f"{prefix}[0-9]*")):
        rep = d / "report.md"
        if rep.exists():
            for line in rep.read_text().splitlines():
                if line.startswith("| current 7 |"):
                    c = [x.strip() for x in line.strip("|").split("|")]
                    # board, LEDs, visible, rec2020, max lm, Rf min, R9 min, lm, Rf500, Rf800, smooth
                    return {"locus_uv": float(c[2]) / 100, "lmax_min": float(c[4]), "Rf_min": float(c[5]),
                            "Rf500_min": float(c[8]), "Rf800_min": float(c[9]), "smooth_mean": float(c[10])}
    return None


def main(prefix: str = "x"):
    runs = load(prefix)
    if not runs:
        sys.exit(f"no out/{prefix}N/results.csv found")
    ns = sorted(runs)
    cur = current_row(prefix)
    metrics = [
        ("locus_uv", max, 100, "gamut: % of visible chromaticities (u′v′)"),
        ("Rf_min", max, 1, "worst-case TM-30 Rf (whites ≥ 60% of max brightness)"),
        ("Rf500_min", max, 1, "worst-case TM-30 Rf, whites ≥ 500 lm"),
        ("Rf800_min", max, 1, "worst-case TM-30 Rf, whites ≥ 800 lm"),
        ("lmax_min", max, 1, "brightest white, lm (worst of 2700/4000/6500 K)"),
        ("smooth_mean", min, 1, "spectral roughness, whites ≥ 500 lm (lower = smoother)"),
    ]
    def agg(f, vals):
        vals = [v for v in vals if v == v]  # NaN: that board can't reach the floor
        return f(vals) if vals else float("nan")

    best = {m: [agg(f, (r[m] for r in runs[n])) * s for n in ns] for m, f, s, _ in metrics}

    # One board that does everything: the largest gamut among boards with Rf >= 98 at >= 500 lm
    # and a brightest white of >= 800 lm (ties: the brighter one).
    def joint(rows):
        ok = [r for r in rows if r["Rf500_min"] == r["Rf500_min"] and r["Rf500_min"] >= JOINT_RF
              and r["lmax_min"] >= JOINT_LM]
        return max(ok, key=lambda r: (round(r["locus_uv"], 3), r["lmax_min"])) if ok else None

    one = {n: joint(runs[n]) for n in ns}
    panels = [("locus_uv", 100, "gamut: % of visible chromaticities (u′v′)", "{:.1f}"),
              ("Rf800_min", 1, "worst-case TM-30 Rf of whites ≥ 800 lm", "{:.1f}"),
              ("lmax_min", 1, "brightest white, lm (worst of 2700/4000/6500 K)", "{:.0f}"),
              ("smooth_mean", 1, "spectral roughness, whites ≥ 500 lm (lower = smoother)", "{:.2f}")]
    rows_ = [("best of any board (each value may be a different board)",
              {m: best[m] for m, *_ in panels}),
             (f"one board: largest gamut with Rf ≥ {JOINT_RF:.0f} at ≥ 500 lm and ≥ {JOINT_LM:.0f} lm max",
              {m: [one[n][m] * s_ if one[n] else float("nan") for n in ns] for m, s_, *_ in panels})]
    fig, axes = plt.subplots(2, len(panels), figsize=(3.9 * len(panels), 7.2), dpi=130, sharey="col")
    for row, (rtitle, vals) in enumerate(rows_):
        for col, (m, sc, title, fmt) in enumerate(panels):
            ax = axes[row, col]
            ax.plot(ns, vals[m], color=LINE, lw=2, marker="o", ms=5)
            for n, v in zip(ns, vals[m]):
                if v == v:
                    ax.annotate(fmt.format(v), (n, v), (0, 7), textcoords="offset points", ha="center",
                                fontsize=7.5, color=INK)
            if cur and cur[m] == cur[m]:
                ax.axhline(cur[m] * sc, color=MUTED, lw=1, ls="--")
                ax.annotate("current 7-LED board", (ns[0], cur[m] * sc), (2, 4), textcoords="offset points",
                            fontsize=7.5, color=MUTED)
            ax.set_title((rtitle + "\n" if col == 0 else "\n") + title, fontsize=9, color=INK, loc="left")
            if row == 1:
                ax.set_xlabel("LEDs on the board", color=INK)
            ax.set_xticks(ns)
            ax.grid(color=GRID, lw=0.5)
            ax.tick_params(colors=MUTED, labelsize=8)
            for sp in ax.spines.values():
                sp.set_color(MUTED)
    fig.tight_layout()
    out = ROOT / "out" / f"{prefix}_channel_count.png"
    fig.savefig(out)
    plt.close(fig)

    L = ["| LEDs | boards searched | best gamut % | best Rf (60%) | best Rf ≥500 lm | best Rf ≥800 lm | "
         "brightest lm | smoothest |", "|---|---|---|---|---|---|---|---|"]
    if cur:
        L.append(f"| current 7 | 1 | {100 * cur['locus_uv']:.1f} | {cur['Rf_min']:.1f} | {cur['Rf500_min']:.1f} | "
                 f"{cur['Rf800_min']:.1f} | {cur['lmax_min']:.0f} | {cur['smooth_mean']:.2f} |")
    for i, n in enumerate(ns):
        L.append(f"| {n} | {len(runs[n])} | {best['locus_uv'][i]:.1f} | {best['Rf_min'][i]:.1f} | "
                 f"{best['Rf500_min'][i]:.1f} | {best['Rf800_min'][i]:.1f} | {best['lmax_min'][i]:.0f} | "
                 f"{best['smooth_mean'][i]:.2f} |")
    L += ["", f"One board per size: largest gamut with Rf ≥ {JOINT_RF:.0f} (whites ≥ 500 lm) and a brightest "
          f"white ≥ {JOINT_LM:.0f} lm.", "",
          "| LEDs | gamut % | brightest lm | Rf ≥500 lm | Rf ≥800 lm | smooth | LEDs |", "|---|---|---|---|---|---|---|"]
    for n in ns:
        r = one[n]
        if r:
            L.append(f"| {n} | {100 * r['locus_uv']:.1f} | {r['lmax_min']:.0f} | {r['Rf500_min']:.1f} | "
                     f"{r['Rf800_min']:.1f} | {r['smooth_mean']:.2f} | {r['leds'].replace('+', ', ')} |")
    (ROOT / "out" / f"{prefix}_channel_count.md").write_text("\n".join(L) + "\n")
    print("\n".join(L))
    print(f"wrote {out}")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "x")
