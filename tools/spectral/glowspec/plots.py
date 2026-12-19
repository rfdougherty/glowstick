"""Figures: chromaticity diagrams (CIE 1931 xy, CIE 1976 u'v') and spectra."""

from __future__ import annotations

import colour
import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
from matplotlib.path import Path as MPath
from matplotlib.patches import PathPatch

from .leds import CMFS, WL, Led, xy
from .metrics import D65, POINTER_XY, REC2020, SRGB, WhiteMix, locus_xy, xy_to_uv

INK = "#222222"
MUTED = "#8a8a8a"
GRID = "#d9d9d9"
TICKS_NM = [380, 460, 470, 480, 490, 500, 510, 520, 540, 560, 580, 600, 620, 700]


def _uv_to_xy(uv):
    u, v = uv[..., 0], uv[..., 1]
    d = 6 * u - 16 * v + 12
    return np.stack([9 * u / d, 4 * v / d], axis=-1)


def srgb_of_xy(p: np.ndarray) -> np.ndarray:
    """Display colour for chromaticities: max-brightness sRGB, out-of-gamut desaturated."""
    p = np.atleast_2d(p)
    XYZ = np.stack([p[:, 0] / p[:, 1], np.ones(len(p)), (1 - p[:, 0] - p[:, 1]) / p[:, 1]], axis=1)
    rgb = colour.XYZ_to_RGB(XYZ, "sRGB", apply_cctf_encoding=False)
    rgb = rgb - np.minimum(rgb.min(axis=1, keepdims=True), 0)
    rgb = rgb / rgb.max(axis=1, keepdims=True)
    return np.clip(colour.cctf_encoding(rgb, "sRGB"), 0, 1)


def led_colour(led: Led) -> np.ndarray:
    return srgb_of_xy(xy(led.spd()))[0]


def chromaticity(ax, leds: list[Led], space: str = "xy", title: str = "", extra_xy: dict | None = None,
                 show_pointer: bool = True, compare: list[Led] | None = None, compare_label: str = "",
                 label: str = ""):
    """Filled horseshoe with Rec.2020 / sRGB / Pointer outlines and the LEDs' gamut polygon.
    `compare`: a second LED set (e.g. the v1 board) whose hull is drawn dashed for comparison."""
    uvmode = space == "uv"
    T = (lambda p: xy_to_uv(np.asarray(p))) if uvmode else (lambda p: np.atleast_2d(np.asarray(p)))
    loc = T(locus_xy())
    lim = (0, 0.65, 0, 0.62) if uvmode else (0, 0.8, 0, 0.9)

    # Filled locus: render a colour image, clip it to the horseshoe.
    n = 500
    gx, gy = np.meshgrid(np.linspace(lim[0], lim[1], n), np.linspace(lim[2], lim[3], n))
    g = np.stack([gx.ravel(), gy.ravel()], axis=1)
    gxy = _uv_to_xy(g) if uvmode else g
    gxy[:, 1] = np.maximum(gxy[:, 1], 1e-4)
    img = srgb_of_xy(gxy).reshape(n, n, 3)
    img = 0.82 * img + 0.18  # lighten a touch so overlays read
    im = ax.imshow(img, origin="lower", extent=lim, interpolation="bilinear", zorder=0)
    patch = PathPatch(MPath(np.vstack([loc, loc[:1]])), facecolor="none", edgecolor=INK, lw=0.8, zorder=2)
    ax.add_patch(patch)
    im.set_clip_path(patch)

    # Wavelength ticks, pointing outward from the white point.
    w = T(D65)[0]
    for nm in TICKS_NM:
        c = CMFS.values[WL == nm][0]
        p = T(c[:2] / c.sum())[0]
        d = p - w
        d = d / np.linalg.norm(d)
        ax.plot(*np.stack([p, p + 0.012 * d]).T, color=INK, lw=0.8, zorder=3)
        ax.text(*(p + 0.03 * d), f"{nm}", fontsize=7.5, color="#1f5fbf", ha="center", va="center", zorder=3)

    def outline(poly, **kw):
        q = T(poly)
        ax.plot(*np.vstack([q, q[:1]]).T, **kw)

    outline(REC2020, color=INK, lw=1.0, ls=(0, (5, 3)), zorder=4, label="Rec.2020")
    outline(SRGB, color=MUTED, lw=0.9, ls=(0, (1, 2)), zorder=4, label="sRGB")
    if show_pointer:
        outline(POINTER_XY, color="#6b4fa0", lw=0.9, ls=(0, (3, 1, 1, 1)), zorder=4, label="Pointer (real surfaces)")

    pts = np.array([xy(l.spd()) for l in leds])
    from scipy.spatial import ConvexHull
    hv = pts[ConvexHull(pts).vertices]
    if compare:
        cp = np.array([xy(l.spd()) for l in compare])
        cq = T(cp[ConvexHull(cp).vertices])
        ax.fill(*cq.T, color="white", alpha=0.45, lw=0, zorder=4.5)
        ax.plot(*np.vstack([cq, cq[:1]]).T, color="#5a5a5a", lw=1.8, ls=(0, (1.5, 1.5)), zorder=5,
                label=(compare_label or f"comparison ({len(compare)} LEDs)") + " (lightened)")
    outline(hv, color=INK, lw=2.2, zorder=5, label=label or f"LED gamut ({len(leds)} LEDs)")
    q = T(pts)
    placed = []
    for l, pt in zip(leds, q):
        ax.scatter(*pt, s=46, color=led_colour(l), edgecolor="white", linewidth=1.5, zorder=6)
        off = pt - w
        off = 0.035 * off / (np.linalg.norm(off) + 1e-9)
        pos = pt - off * 1.2
        # Nudge labels of near-coincident LEDs (amber / PC amber, the violets) further inward.
        while any(np.linalg.norm(pos - p) < 0.03 for p in placed):
            pos = pos - off * 0.75
        placed.append(pos)
        ax.annotate(l.label, pt, pos, fontsize=7.5, color=INK, ha="center", va="center", zorder=7,
                    arrowprops=None if np.linalg.norm(pos - pt) < 0.05 else
                    dict(arrowstyle="-", color=MUTED, lw=0.5))
    ax.scatter(*w, s=36, color=INK, zorder=6)
    ax.annotate("D65", w, w + np.array([0.012, -0.022]), fontsize=8, color=INK, zorder=7)
    for i, (name, p) in enumerate((extra_xy or {}).items()):
        qq = T(p)[0]
        ax.scatter(*qq, s=26, marker="x", color=INK, zorder=7, linewidth=1.2)
        # Labels to the left, fanned out vertically, so close points (white vs 6500 K) stay legible.
        txt = qq + np.array([-0.06, 0.03 - 0.022 * i])
        ax.annotate(name, qq, txt, fontsize=7, color=INK, ha="right", va="center", zorder=7,
                    arrowprops=dict(arrowstyle="-", color=MUTED, lw=0.6))

    ax.set_xlim(lim[0], lim[1])
    ax.set_ylim(lim[2], lim[3])
    ax.set_aspect("equal")
    ax.set_xlabel("u′" if uvmode else "x", color=INK)
    ax.set_ylabel("v′" if uvmode else "y", color=INK)
    ax.grid(color=GRID, lw=0.5, zorder=1)
    ax.set_axisbelow(True)
    for s in ax.spines.values():
        s.set_color(MUTED)
    ax.tick_params(colors=MUTED, labelsize=8)
    if title:
        ax.set_title(title, fontsize=10, color=INK, loc="left")
    ax.legend(loc="upper right", fontsize=7.5, frameon=True, framealpha=0.9, edgecolor=GRID)


def gamut_figure(leds, path, title, extra_xy=None):
    fig, axes = plt.subplots(1, 2, figsize=(14, 7.2), dpi=130)
    chromaticity(axes[0], leds, "xy", "CIE 1931 xy", extra_xy)
    chromaticity(axes[1], leds, "uv", "CIE 1976 u′v′ (closer to perceptually uniform)", extra_xy)
    fig.suptitle(title, fontsize=12, color=INK, x=0.06, ha="left")
    fig.tight_layout()
    fig.savefig(path)
    plt.close(fig)


def single_xy_figure(leds, path, title):
    """One panel in the style of the Rec.2020 reference image."""
    fig, ax = plt.subplots(figsize=(7.5, 8.2), dpi=150)
    chromaticity(ax, leds, "xy", title)
    fig.tight_layout()
    fig.savefig(path)
    plt.close(fig)


def spectra_figure(leds: list[Led], whites: list[WhiteMix], path, title, template_check: dict | None = None):
    rows = 1 + len(whites)
    fig, axes = plt.subplots(rows, 1, figsize=(10, 2.6 * rows + 0.6), dpi=130, sharex=True)
    ax = axes[0]
    placed = []
    for l in sorted(leds, key=lambda l: l.peak_wl()):
        s = l.spd()
        c = led_colour(l)
        ax.plot(WL, s / s.max(), color=c * 0.55 + 0.06 if c.min() > 0.55 else c, lw=1.8)
        x, y = WL[s.argmax()], 1.03
        while any(abs(x - px) < 22 and py == y for px, py in placed):
            y = round(y + 0.11, 2)
        placed.append((x, y))
        ax.text(x, y, l.label, fontsize=7.5, ha="center", color=INK)
        if template_check and l.key in template_check:
            ax.plot(WL, template_check[l.key], color=MUTED, lw=0.8, ls="--")
    ax.set_ylim(0, max(1.15, max(py for _, py in placed) + 0.14))
    ax.set_ylabel("relative power", color=INK)
    ax.set_title(title + (" (dashed: datasheet curve)" if template_check else ""), fontsize=10, color=INK, loc="left")
    from .metrics import reference_spd
    for ax, w in zip(axes[1:], whites):
        s = w.spd / (w.spd @ CMFS.values[:, 1])
        ref = reference_spd(w.cct)
        top = max(s.max(), ref.max())
        ax.fill_between(WL, s / top, color="#9aa7b8", alpha=0.55, lw=0)
        ax.plot(WL, s / top, color="#3b4a5e", lw=1.2, label="LED mix")
        ax.plot(WL, ref / top, color=INK, lw=1.0, ls="--", label="reference illuminant")
        q = w.q
        _metric_band(ax)
        ax.set_title(f"{w.cct:.0f} K, {w.objective}:  Rf {q['Rf']:.0f}  Rg {q['Rg']:.0f}  Ra {q['Ra']:.0f}  "
                     f"R9 {q['R9']:.0f}  Duv {q['duv']:+.4f}  smooth {q['smooth']:.2f}  {w.lumens:.0f} lm",
                     fontsize=9, color=INK, loc="left")
        ax.set_ylim(0, 1.08)
        ax.set_ylabel("rel. power", color=INK)
        ax.legend(loc="upper right", fontsize=7.5, frameon=False)
    for ax in axes:
        ax.grid(color=GRID, lw=0.5)
        ax.tick_params(colors=MUTED, labelsize=8)
        for sp in ax.spines.values():
            sp.set_color(MUTED)
    axes[-1].set_xlim(380, 780)
    axes[-1].set_xlabel("wavelength (nm)", color=INK)
    fig.tight_layout()
    fig.savefig(path)
    plt.close(fig)


def _metric_band(ax):
    """Grey out the wavelengths outside 400-700 nm, which the smoothness metric ignores."""
    for a, b in ((360, 400), (700, 830)):
        ax.axvspan(a, b, color="#f0f0f0", lw=0, zorder=0)


def _style(ax):
    ax.grid(color=GRID, lw=0.5)
    ax.set_axisbelow(True)
    ax.tick_params(colors=MUTED, labelsize=8)
    for sp in ax.spines.values():
        sp.set_color(MUTED)


def smoothness_compare_figure(boards: dict[str, list[WhiteMix]], path, title: str, note: str = ""):
    """Rows = CCTs, columns = boards. Each panel: one white mix against its reference illuminant
    (blackbody below 5000 K, daylight above), both at equal luminance, the difference shaded.
    All panels share one y scale, so spikes compare across boards."""
    from .metrics import reference_spd
    names = list(boards)
    ccts = [w.cct for w in boards[names[0]]]
    fig, axes = plt.subplots(len(ccts), len(names), figsize=(6.2 * len(names), 2.5 * len(ccts) + 1.0),
                             dpi=130, sharex=True, sharey=True, squeeze=False)
    norm = lambda s: s / (s @ CMFS.values[:, 1])
    top = max(max(norm(w.spd).max(), reference_spd(w.cct).max()) for ws in boards.values() for w in ws)
    for j, name in enumerate(names):
        for i, w in enumerate(boards[name]):
            ax = axes[i, j]
            s, ref = norm(w.spd) / top, reference_spd(w.cct) / top
            _metric_band(ax)
            ax.fill_between(WL, s, ref, color="#c9a227", alpha=0.35, lw=0, label="difference")
            ax.plot(WL, ref, color=INK, lw=1.0, ls="--", label="reference illuminant")
            ax.plot(WL, s, color="#3b4a5e", lw=1.4, label="LED mix")
            q = w.q
            ax.set_title(f"{name}, {w.cct:.0f} K:  smooth {q['smooth']:.2f}   Rf {q['Rf']:.0f}   "
                         f"R9 {q['R9']:.0f}   {w.lumens:.0f} lm", fontsize=9, color=INK, loc="left")
            _style(ax)
            if j == 0:
                ax.set_ylabel("rel. power", color=INK)
    axes[0, -1].legend(loc="upper right", fontsize=7.5, frameon=True, framealpha=0.9, edgecolor=GRID)
    for ax in axes[-1]:
        ax.set_xlim(380, 780)
        ax.set_ylim(0, 1.05)
        ax.set_xlabel("wavelength (nm)", color=INK)
    fig.suptitle(title, fontsize=12, color=INK, x=0.02, ha="left")
    if note:
        fig.text(0.02, 0.005, note, fontsize=8, color=MUTED, ha="left", va="bottom")
    fig.tight_layout(rect=(0, 0.03 if note else 0, 1, 1))
    fig.savefig(path)
    plt.close(fig)


def led_spectra_figure(leds: list[Led], path, title: str, note: str = ""):
    """Every LED's absolute spectrum at its drive current (mW/nm), so dim parts look dim, with
    the eye's sensitivity V(lambda) for scale. Narrow-band LEDs on top; phosphor-converted LEDs
    (lime, PC amber, whites: datasheet-curve templates) below, on their own scale."""
    groups = [("narrow-band", [l for l in leds if l.model != "template"]),
              ("phosphor-converted", [l for l in leds if l.model == "template"])]
    groups = [g for g in groups if g[1]]
    fig, axes = plt.subplots(len(groups), 1, figsize=(11, 3.9 * len(groups) + 0.5), dpi=130,
                             sharex=True, squeeze=False)
    for ax, (gname, group) in zip(axes[:, 0], groups):
        top = max(l.spd().max() for l in group) * 1000
        placed = []  # (x, y) of labels already drawn, for a simple collision nudge
        for l in sorted(group, key=lambda l: l.peak_wl()):
            s = l.spd() * 1000
            c = led_colour(l)
            ax.fill_between(WL, s, color=c, alpha=0.18, lw=0)
            # Near-white LEDs vanish on a white page: darken the line, keep the hue.
            line = c * 0.55 + 0.45 * np.array([0.13, 0.13, 0.13]) if c.min() > 0.55 else c
            ax.plot(WL, s, color=line, lw=1.8)
            k = s.argmax()
            x, y = WL[k], s[k] + 0.02 * top
            while any(abs(x - px) < 16 and abs(y - py) < 0.1 * top for px, py in placed):
                y += 0.1 * top
            placed.append((x, y))
            ax.text(x, y, f"{l.label}\n{l.lumens():.0f} lm", fontsize=7, ha="center", va="bottom", color=INK)
        ax.plot(WL, CMFS.values[:, 1] * top, color=MUTED, lw=1.0, ls="--", label="eye sensitivity V(λ), scaled")
        ax.set_ylim(0, max(top * 1.22, max(py for _, py in placed) + 0.12 * top))
        ax.set_ylabel("spectral power (mW/nm)", color=INK)
        ax.set_title(gname, fontsize=9, color=INK, loc="left")
        ax.legend(loc="upper right", fontsize=8, frameon=False)
        _style(ax)
    axes[-1, 0].set_xlim(380, 780)
    axes[-1, 0].set_xlabel("wavelength (nm)", color=INK)
    fig.suptitle(title, fontsize=11, color=INK, x=0.01, ha="left")
    if note:
        fig.text(0.01, 0.005, note, fontsize=8, color=MUTED, ha="left", va="bottom")
    fig.tight_layout(rect=(0, 0.03 if note else 0, 1, 1))
    fig.savefig(path)
    plt.close(fig)
