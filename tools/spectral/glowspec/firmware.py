"""Python port of the firmware v0.2 colour mixer (src/core/color.cpp at ac20fdb, before the
generated white table), kept as the baseline the optimized whites are compared against. That
mixer worked in chromaticity from a hand-typed primaries table; the light that comes out is set
by the real LED spectra, so the two disagreed. The firmware now takes its primaries and whites
from white_table.h (gen_white_table.py)."""

from __future__ import annotations

import math

import numpy as np

# src/core/color.cpp `prims` (logical order): name, x, y, relative lm at full duty.
PRIMS = [
    ("royal_blue", 0.155, 0.025, 21.0),
    ("blue", 0.130, 0.075, 70.0),
    ("cyan", 0.030, 0.500, 125.0),
    ("green", 0.180, 0.700, 165.0),
    ("lime", 0.410, 0.560, 310.0),
    ("amber", 0.570, 0.425, 150.0),
    ("deep_red", 0.715, 0.285, 35.0),
]
D65 = (0.3127, 0.3290)


class Mixer:
    def __init__(self, prims=PRIMS, w=D65):
        self.p = prims
        self.n = len(prims)
        self.w = w
        xy = lambda i: (prims[i][1], prims[i][2])
        ang = lambda i: math.atan2(xy(i)[1] - w[1], xy(i)[0] - w[0])
        hull = sorted(range(self.n), key=ang)
        cross = lambda o, a, b: (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0])
        changed = True
        while changed and len(hull) > 3:
            changed = False
            for k in range(len(hull)):
                p, c, nx = xy(hull[k - 1]), xy(hull[k]), xy(hull[(k + 1) % len(hull)])
                if cross(p, c, nx) <= 0:
                    hull.pop(k)
                    changed = True
                    break
        self.hull = hull
        self._xy = xy
        ws = np.zeros(self.n)
        for k in range(6):
            th = math.pi * k / 6 + 0.13
            s1, e1 = self.edge(math.cos(th), math.sin(th))
            s2, e2 = self.edge(-math.cos(th), -math.sin(th))
            d1 = math.hypot(e1[0] - w[0], e1[1] - w[1])
            d2 = math.hypot(e2[0] - w[0], e2[1] - w[1])
            f1 = d2 / (d1 + d2)
            ws += f1 * s1 + (1 - f1) * s2
        self.white_s = ws / ws.sum()

    def edge(self, dx, dy):
        w = self.w
        for k in range(len(self.hull)):
            ia, ib = self.hull[k], self.hull[(k + 1) % len(self.hull)]
            a, b = self._xy(ia), self._xy(ib)
            ex, ey = b[0] - a[0], b[1] - a[1]
            den = dx * ey - dy * ex
            if abs(den) < 1e-9:
                continue
            ax, ay = a[0] - w[0], a[1] - w[1]
            u = (ax * ey - ay * ex) / den
            t = (ax * dy - ay * dx) / den
            if u <= 0 or t < -1e-5 or t > 1 + 1e-5:
                continue
            t = min(max(t, 0.0), 1.0)
            s = np.zeros(self.n)
            s[ia] += 1 - t
            s[ib] += t
            return s, (a[0] + t * ex, a[1] + t * ey)
        return self.white_s, w

    def s_to_duty(self, s):
        d = np.array([s[i] * self.p[i][2] / self.p[i][3] for i in range(self.n)])
        return d / d.max()

    def white(self):
        return self.s_to_duty(self.white_s)

    def mix_xy(self, t):
        w = self.w
        dx, dy = t[0] - w[0], t[1] - w[1]
        ln = math.hypot(dx, dy)
        if ln < 1e-6:
            return self.white()
        _, e = self.edge(dx / ln, dy / ln)
        sat = min(max(ln / math.hypot(e[0] - w[0], e[1] - w[1]), 0.0), 1.0)
        es, _ = self.edge(dx / ln, dy / ln)
        return self.s_to_duty((1 - sat) * self.white_s + sat * es)

    def mix_kelvin(self, k):
        return self.mix_xy(planck_xy(k))


def planck_xy(k: float) -> tuple[float, float]:
    """Kim et al. (2002) cubic, as in color.cpp planckXy()."""
    k = min(max(k, 1667.0), 25000.0)
    k2, k3 = k * k, k * k * k
    if k <= 4000:
        x = -0.2661239e9 / k3 - 0.2343589e6 / k2 + 0.8776956e3 / k + 0.179910
    else:
        x = -3.0258469e9 / k3 + 2.1070379e6 / k2 + 0.2226347e3 / k + 0.240390
    x2, x3 = x * x, x * x * x
    if k <= 2222:
        y = -1.1063814 * x3 - 1.34811020 * x2 + 2.18555832 * x - 0.20219683
    elif k <= 4000:
        y = -0.9549476 * x3 - 1.37418593 * x2 + 2.09137015 * x - 0.16748867
    else:
        y = 3.0817580 * x3 - 5.87338670 * x2 + 3.75112997 * x - 0.37001483
    return (x, y)
