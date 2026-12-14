"""Gamut, colour rendering and white-mix optimization for a set of LEDs."""

from __future__ import annotations

import warnings
from dataclasses import dataclass

import colour
import numpy as np
from scipy.optimize import linprog, lsq_linear, minimize
from scipy.spatial import ConvexHull

from .leds import CMFS, SHAPE, WL, XBAR, YBAR, ZBAR, Led, lumens, xy, xyz

warnings.filterwarnings("ignore", category=colour.utilities.ColourUsageWarning)
warnings.filterwarnings("ignore", category=colour.utilities.ColourRuntimeWarning)

REC2020 = np.array([[0.708, 0.292], [0.170, 0.797], [0.131, 0.046]])
SRGB = np.array([[0.64, 0.33], [0.30, 0.60], [0.15, 0.06]])
D65 = np.array([0.3127, 0.3290])
POINTER_XY = np.asarray(colour.models.CCS_POINTER_GAMUT_BOUNDARY)  # xy (illuminant C)


def xy_to_uv(p: np.ndarray) -> np.ndarray:
    """CIE 1931 xy -> CIE 1976 u'v'."""
    p = np.atleast_2d(p)
    x, y = p[:, 0], p[:, 1]
    d = -2 * x + 12 * y + 3
    return np.stack([4 * x / d, 9 * y / d], axis=1)


def locus_xy() -> np.ndarray:
    """Spectral locus 380..700 nm (the purple line closes it)."""
    sl = CMFS.values[(WL >= 380) & (WL <= 700)]
    return sl[:, :2] / sl.sum(axis=1, keepdims=True)


# ----------------------------------------------------------------------------- polygons


def area(poly: np.ndarray) -> float:
    x, y = poly[:, 0], poly[:, 1]
    return 0.5 * abs(np.dot(x, np.roll(y, -1)) - np.dot(y, np.roll(x, -1)))


def hull(points: np.ndarray) -> np.ndarray:
    """Convex hull vertices, counter-clockwise."""
    h = ConvexHull(points)
    return points[h.vertices]


def clip(subject: np.ndarray, clipper: np.ndarray) -> np.ndarray:
    """Sutherland-Hodgman: subject polygon clipped by a convex clipper (either winding)."""
    x, y = clipper[:, 0], clipper[:, 1]
    if np.dot(x, np.roll(y, -1)) - np.dot(y, np.roll(x, -1)) < 0:
        clipper = clipper[::-1]
    out = list(subject)
    n = len(clipper)
    for i in range(n):
        a, b = clipper[i], clipper[(i + 1) % n]
        inside = lambda p: (b[0] - a[0]) * (p[1] - a[1]) - (b[1] - a[1]) * (p[0] - a[0]) >= 0
        inp, out = out, []
        for j in range(len(inp)):
            p, q = inp[j], inp[(j + 1) % len(inp)]
            if inside(q):
                if not inside(p):
                    out.append(_intersect(p, q, a, b))
                out.append(q)
            elif inside(p):
                out.append(_intersect(p, q, a, b))
        if not out:
            return np.zeros((0, 2))
    return np.array(out)


def _intersect(p, q, a, b):
    d1, d2 = q - p, b - a
    t = ((a[0] - p[0]) * d2[1] - (a[1] - p[1]) * d2[0]) / (d1[0] * d2[1] - d1[1] * d2[0])
    return p + t * d1


def coverage(target: np.ndarray, gamut_ccw: np.ndarray) -> float:
    c = clip(target, gamut_ccw)
    return area(c) / area(target) if len(c) >= 3 else 0.0


@dataclass
class Gamut:
    hull_keys: list[str]
    area_xy: float
    area_uv: float
    rec2020_xy: float  # fraction of Rec.2020 covered (xy)
    rec2020_uv: float  # same in u'v'
    pointer_uv: float  # fraction of Pointer's gamut of real surface colours covered (u'v')
    locus_uv: float    # fraction of all visible chromaticities (u'v')
    srgb_uv: float


def gamut(leds: list[Led]) -> Gamut:
    pts = np.array([xy(l.spd()) for l in leds])
    h = ConvexHull(pts)
    hv = pts[h.vertices]
    huv = xy_to_uv(hv)
    rec_uv = xy_to_uv(REC2020)
    loc = xy_to_uv(locus_xy())
    return Gamut(
        hull_keys=[leds[i].key for i in h.vertices],
        area_xy=area(hv),
        area_uv=area(huv),
        rec2020_xy=coverage(REC2020, hv),
        rec2020_uv=coverage(rec_uv, huv),
        pointer_uv=coverage(xy_to_uv(POINTER_XY), huv),
        locus_uv=coverage(loc, huv),
        srgb_uv=coverage(xy_to_uv(SRGB), huv),
    )


# ----------------------------------------------------------------------------- whites


def target_xy(cct: float) -> np.ndarray:
    """Planckian-locus chromaticity at `cct` (Duv = 0)."""
    return xy(colour.sd_blackbody(cct, SHAPE).values)


def reference_spd(cct: float) -> np.ndarray:
    """CIE 13.3 / TM-30 reference: blackbody below 5000 K, CIE daylight above."""
    if cct < 5000:
        s = colour.sd_blackbody(cct, SHAPE).values
    else:
        s = colour.sd_CIE_illuminant_D_series(colour.temperature.CCT_to_xy_CIE_D(cct * 1.4388 / 1.4380)).copy().align(SHAPE).values
    return s / (s @ YBAR)


def quality(spd: np.ndarray) -> dict:
    """Colour quality of one spectrum (any scale)."""
    sd = colour.SpectralDistribution(dict(zip(WL, spd)))
    spec = colour.colour_rendering_index(sd, additional_data=True)
    ra = spec.Q_a
    rf = colour.colour_fidelity_index(sd, additional_data=True, method="ANSI/IES TM-30-18")
    p = xy(spd)
    uv = colour.xy_to_UCS_uv(p)
    cct, duv = colour.temperature.uv_to_CCT_Ohno2013(uv)
    return {
        "x": p[0], "y": p[1], "cct": cct, "duv": duv,
        "Ra": ra, "R9": spec.Q_as[9].Q_a, "Rf": rf.R_f, "Rg": rf.R_g,
        "LER": lumens(spd) / spd.sum(),  # luminous efficacy of radiation, lm/W(optical)
        "smooth": spectral_error(spd, cct if 1000 < cct < 25000 else 6500),
    }


def spectral_error(spd: np.ndarray, cct: float) -> float:
    """Relative RMS difference from the matching reference illuminant over 400-700 nm, with
    both scaled to equal luminance. 0 = identical to daylight/blackbody; ~1 = line spectrum."""
    m = (WL >= 400) & (WL <= 700)
    ref = reference_spd(cct)
    s = spd / (spd @ YBAR)
    return float(np.sqrt(np.mean((s[m] - ref[m]) ** 2)) / np.sqrt(np.mean(ref[m] ** 2)))


@dataclass
class WhiteMix:
    cct: float
    objective: str
    duty: np.ndarray  # per LED, max = 1 (the brightest this white can be)
    spd: np.ndarray
    q: dict

    @property
    def lumens(self) -> float:
        return lumens(self.spd)


def _basis(leds: list[Led]) -> np.ndarray:
    return np.stack([l.spd() for l in leds], axis=1)  # (wl, n) W/nm at full duty


def _finish(leds, B, w, cct, objective) -> WhiteMix:
    w = np.clip(w, 0, None)
    duty = w / w.max()
    spd = B @ duty
    return WhiteMix(cct, objective, duty, spd, quality(spd))


def white_smooth(leds: list[Led], cct: float, B: np.ndarray | None = None,
                 lm_frac: float | None = None, lm_min: float | None = None) -> WhiteMix:
    """The mix closest in spectral shape to the reference illuminant (400-700 nm), constrained
    to land exactly on the Planckian locus at `cct`. A bounded linear least-squares problem.
    `lm_frac`, `lm_min`: brightness floors, as in white_best."""
    B = _basis(leds) if B is None else B
    m = (WL >= 400) & (WL <= 700)
    ref = reference_spd(cct)
    tx, ty = target_xy(cct)
    # Chromaticity as linear equalities on the weights: X - x(X+Y+Z) = 0, Y - y(...) = 0,
    # and luminance Y = 1 to fix the scale.
    X, Y, Z = (B.T @ c for c in (XBAR, YBAR, ZBAR))
    S = X + Y + Z
    eq = np.stack([X - tx * S, Y - ty * S, Y])
    beq = np.array([0, 0, 1.0])
    scale = 1 / np.sqrt(np.mean(ref[m] ** 2))
    k = 300.0  # penalty weight that makes the equalities effectively exact
    # A tiny ridge term keeps LEDs that barely touch 400-700 nm (far-red, deep violet) at zero
    # instead of leaving their weight undetermined.
    ridge = 1e-3 * np.eye(B.shape[1]) * np.sqrt(np.mean((B[m] * scale) ** 2))
    A = np.vstack([B[m] * scale, k * eq / np.abs(eq).max(axis=1, keepdims=True), ridge])
    b = np.concatenate([ref[m] * scale, k * beq / np.abs(eq).max(axis=1), np.zeros(B.shape[1])])
    ub = np.inf
    if lm_frac or lm_min:
        lmax, _ = max_lumens(leds, (tx, ty), B)
        floor = _floor(lmax, lm_frac, lm_min)
        if floor:
            ub = 683.0 / floor  # Y = 1 here, so brightness = 683 / max(w)
    w = lsq_linear(A, b, bounds=(0, ub), method="bvls").x
    return _finish(leds, B, w, cct, "smooth")


def _floor(lmax: float, lm_frac: float | None, lm_min: float | None) -> float:
    """The brightness floor in lumens: the larger of lm_frac x the brightest possible white and
    lm_min. Raises if the LEDs can't reach it."""
    floor = max(lm_frac * lmax if lm_frac else 0.0, lm_min or 0.0)
    if floor > lmax * (1 + 1e-9):
        raise ValueError(f"brightness floor {floor:.0f} lm above the maximum {lmax:.0f} lm")
    return floor


def max_lumens(leds: list[Led], xy_target: np.ndarray, B: np.ndarray | None = None) -> tuple[float, np.ndarray]:
    """The brightest white at a chromaticity with every duty in [0, 1]: a linear program."""
    B = _basis(leds) if B is None else B
    tx, ty = xy_target
    X, Y, Z = (B.T @ c for c in (XBAR, YBAR, ZBAR))
    S = X + Y + Z
    r = linprog(-Y, A_eq=np.stack([X - tx * S, Y - ty * S]), b_eq=[0, 0], bounds=[(0, 1)] * len(leds),
                method="highs")
    if not r.success:
        return 0.0, np.zeros(len(leds))
    return 683.0 * float(Y @ r.x), r.x


def white_best(leds: list[Led], cct: float, metric: str = "Rf", starts: int = 4,
               seed: int = 0, target: np.ndarray | None = None, w0: np.ndarray | None = None,
               lm_frac: float | None = None, lm_min: float | None = None) -> WhiteMix:
    """Maximize a colour-rendering metric (Rf or Ra) with the chromaticity pinned to the
    Planckian locus at `cct`, or to `target` (xy) if given. `w0` (duties) warm-starts the
    search; otherwise it starts from the smoothest mix.

    `lm_frac`: keep the white at least this fraction as bright as the brightest white the LEDs
    can make at that chromaticity. Without it the optimizer may run a nearly invisible LED
    (far-red, violet) at full duty and dim everything else, since Rf barely cares.
    `lm_min`: an absolute floor in lumens (at full duty), comparable between boards. Raises
    ValueError if the LEDs can't reach it at this chromaticity."""
    B = _basis(leds)
    tx, ty = target_xy(cct) if target is None else target
    X, Y, Z = (B.T @ c for c in (XBAR, YBAR, ZBAR))
    S = X + Y + Z
    cons = [
        {"type": "eq", "fun": lambda w: np.array([(X - tx * S) @ w, (Y - ty * S) @ w]) / (S @ w)},
        {"type": "eq", "fun": lambda w: Y @ w - 1.0},
    ]

    def score(w):
        w = np.clip(w, 0, None)
        sd = colour.SpectralDistribution(dict(zip(WL, B @ w)))
        if metric == "Ra":
            return -colour.colour_rendering_index(sd)
        return -colour.colour_fidelity_index(sd, method="ANSI/IES TM-30-18")

    # With Y @ w = 1 the white's full-duty brightness is 683 / max(w) lm, so a brightness
    # floor is an upper bound on every weight.
    ub = None
    starts_w = []
    if lm_frac or lm_min:
        lmax, wmax = max_lumens(leds, (tx, ty), B)
        floor = _floor(lmax, lm_frac, lm_min)
        if floor:
            ub = 683.0 / floor
            starts_w.append(wmax / (Y @ wmax))
    if w0 is None:
        w0 = white_smooth(leds, cct, B).duty
    w0 = np.clip(np.asarray(w0, float), 1e-6, None)
    w0 = w0 / (Y @ w0)
    if ub is not None and w0.max() > ub:
        w0 = starts_w[0]  # the brightest white is always feasible
    rng = np.random.default_rng(seed)
    best = None
    for i in range(starts):
        start = w0 if i == 0 else np.clip(w0 * rng.lognormal(0, 0.6, len(w0)), 1e-6, None)
        start = start / (Y @ start)
        if ub is not None:
            start = np.minimum(start, ub)
            start = start / (Y @ start)
        r = minimize(score, start, method="SLSQP", constraints=cons,
                     bounds=[(0, ub)] * len(leds), options={"maxiter": 200, "eps": 1e-4, "ftol": 1e-6})
        ok = abs(cons[0]["fun"](r.x)).max() < 1e-3 and (ub is None or r.x.max() <= ub * 1.001)
        if (best is None or r.fun < best.fun) and ok:
            best = r
    w = best.x if best is not None else w0
    return _finish(leds, B, w, cct, f"max {metric}")


def white_from_duty(leds: list[Led], duty: np.ndarray, label: str = "firmware") -> WhiteMix:
    B = _basis(leds)
    spd = B @ duty
    q = quality(spd)
    return WhiteMix(q["cct"], label, duty / duty.max(), spd, q)
