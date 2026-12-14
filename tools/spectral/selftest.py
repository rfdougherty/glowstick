"""Sanity checks for the spectral tools. `uv run selftest.py` exits non-zero on failure."""

import sys

import colour
import numpy as np

from glowspec import metrics as M
from glowspec.leds import CMFS, SHAPE, WL, dominant_wl, load_library, ohno, templates, xy

fails = 0


def check(name, ok, detail=""):
    global fails
    fails += not ok
    print(f"{'PASS' if ok else 'FAIL'}  {name}  {detail}")


d65 = colour.SDS_ILLUMINANTS["D65"].copy().align(SHAPE).values
p = xy(d65)
check("D65 chromaticity", np.allclose(p, [0.3127, 0.3290], atol=2e-4), f"{p.round(4)}")
for s, n in ((d65, "D65"), (colour.sd_blackbody(3000, SHAPE).values, "3000 K blackbody")):
    q = M.quality(s)
    check(f"{n} Ra = Rf = 100", q["Ra"] > 99.9 and q["Rf"] > 99.9, f"Ra {q['Ra']:.2f} Rf {q['Rf']:.2f}")
    check(f"{n} spectral error = 0", q["smooth"] < 0.005, f"{q['smooth']:.3f}")

for nm in (450, 530, 620):
    s = np.exp(-0.5 * ((WL - nm) / 0.3) ** 2)
    c = CMFS.values[WL == nm][0]
    check(f"narrow line at {nm} nm lies on the locus", np.allclose(xy(s), c[:2] / c.sum(), atol=1e-3))

def fwhm(s):
    fine = np.arange(WL[0], WL[-1], 0.01)
    v = np.interp(fine, WL, s / s.max())
    h = fine[v >= 0.5]
    return h[-1] - h[0]


check("Ohno model FWHM", abs(fwhm(ohno(500.3, 30)) - 30) < 0.05, f"{fwhm(ohno(500.3, 30)):.2f} nm")

lib, _ = load_library()
for k, l in lib.items():
    if l.model == "ohno" and l.wl_type == "dominant":
        d = dominant_wl(l.spd())
        check(f"{k}: dominant wavelength hits the bin centre", abs(d - l.wl) < 0.1, f"{d:.2f} vs {l.wl}")
    if l.xy_bin:
        p = xy(l.spd())
        dist = np.hypot(*(p - l.xy_bin))
        check(f"{k}: datasheet curve lands in its Table 8 colour bin", dist < 0.02, f"xy {p.round(4)} vs {l.xy_bin}, d={dist:.4f}")
    if k.startswith("white_"):  # traced high-CRI whites: datasheet CRI > 95 (±2), R9 > 50, nominal CCT
        q = M.quality(l.spd())
        nominal = float(k.split("_")[1])
        ok = q["Ra"] > 93 and q["R9"] > 50 and abs(q["cct"] - nominal) < 250 and abs(q["duv"]) < 0.006
        check(f"{k}: traced curve meets its datasheet spec", ok,
              f"CCT {q['cct']:.0f} K, Duv {q['duv']:+.4f}, Ra {q['Ra']:.1f}, R9 {q['R9']:.0f}, Rf {q['Rf']:.1f}")

tri = M.REC2020[::-1]  # clockwise on purpose: clip() must handle either winding
check("coverage of a gamut by itself = 1", abs(M.coverage(M.REC2020, tri) - 1) < 1e-9)
check("sRGB inside Rec.2020", abs(M.coverage(M.SRGB, tri) - 1) < 1e-9)

print("\nOhno model (bin centre, Table 2 FWHM) vs the datasheet's plotted curve:")
print(f"{'LED':11s} {'model xy':>16s} {'curve xy':>16s} {'Δu′v′':>7s}  curve peak/FWHM")
for k, l in lib.items():
    if l.model != "ohno" or not l.template:
        continue
    t = templates()[l.template]
    a, b = xy(l.spd()), xy(t)
    duv = np.linalg.norm(M.xy_to_uv(a) - M.xy_to_uv(b))
    print(f"{k:11s} {str(a.round(4)):>16s} {str(b.round(4)):>16s} {duv:7.4f}  {WL[t.argmax()]:.0f} nm / {fwhm(t):.0f} nm  (dominant {dominant_wl(t):.1f})")

sys.exit(1 if fails else 0)
