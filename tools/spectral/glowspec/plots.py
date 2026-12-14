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
                 show_pointer: bool = True):
    """Filled horseshoe with Rec.2020 / sRGB / Pointer outlines and the LEDs' gamut polygon."""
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
    outline(hv, color=INK, lw=2.2, zorder=5, label=f"LED gamut ({len(leds)} LEDs)")
    q = T(pts)
    for l, pt in zip(leds, q):
        ax.scatter(*pt, s=46, color=led_colour(l), edgecolor="white", linewidth=1.5, zorder=6)
        off = pt - w
        off = 0.035 * off / (np.linalg.norm(off) + 1e-9)
        ax.annotate(l.label, pt, pt - off * 1.2, fontsize=7.5, color=INK, ha="center", va="center", zorder=7)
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
    for l in leds:
        s = l.spd()
        ax.plot(WL, s / s.max(), color=led_colour(l), lw=1.8)
        ax.text(WL[s.argmax()], 1.03, l.label, fontsize=7.5, ha="center", color=INK)
        if template_check and l.key in template_check:
            ax.plot(WL, template_check[l.key], color=MUTED, lw=0.8, ls="--")
    ax.set_ylim(0, 1.15)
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
        ax.set_title(f"{w.cct:.0f} K, {w.objective}:  Rf {q['Rf']:.0f}  Rg {q['Rg']:.0f}  Ra {q['Ra']:.0f}  "
                     f"R9 {q['R9']:.0f}  Duv {q['duv']:+.4f}  {w.lumens:.0f} lm",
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
