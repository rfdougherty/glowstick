"""LED spectral models.

Every spectrum lives on one wavelength grid (WL, 360..830 nm, 1 nm). An LED's spectrum is
returned in absolute units (W/nm) at its datasheet test current, so mixing weights are duties.
"""

from __future__ import annotations

import tomllib
from dataclasses import dataclass, field, replace
from functools import lru_cache
from pathlib import Path

import colour
import numpy as np
from scipy.optimize import brentq

ROOT = Path(__file__).resolve().parent.parent
WL = np.arange(360, 831, dtype=float)
SHAPE = colour.SpectralShape(360, 830, 1)
CMFS = colour.MSDS_CMFS["CIE 1931 2 Degree Standard Observer"].copy().align(SHAPE)
XBAR, YBAR, ZBAR = (CMFS.values[:, i] for i in range(3))
KM = 683.0  # lm/W
# Output vs. current is sub-linear (droop). out ~ (I/I_test)^DROOP is a rough fit to the
# Rebel "relative flux vs. current" curves; good to ~10% between 350 and 700 mA.
DROOP = 0.85
XY_E = np.array([1 / 3, 1 / 3])  # equal-energy white, reference for dominant wavelength


@lru_cache
def templates() -> dict[str, np.ndarray]:
    """Digitized datasheet curves, peak-normalized, on WL (zero outside each file's range):
    luxeon_rebel_spd.csv (DS68 colours, 400..800 nm), white_spd.csv (Luminus high-CRI whites,
    380..780 nm) and nichia_519a_spd.csv (Nichia 5700 K, 350..800 nm). Each file is written by
    its own extractor, so they stay separate."""
    out = {}
    for fname in ("luxeon_rebel_spd.csv", "white_spd.csv", "nichia_519a_spd.csv"):
        lines = [l for l in (ROOT / "data" / fname).read_text().splitlines() if not l.startswith("#")]
        names = lines[0].split(",")[1:]
        data = np.array([[float(v) for v in l.split(",")] for l in lines[1:]])
        out |= {n: np.interp(WL, data[:, 0], data[:, i + 1], left=0, right=0) for i, n in enumerate(names)}
    return out


def ohno(peak: float, fwhm: float) -> np.ndarray:
    """Ohno (2005) single-colour LED model, peak-normalized, with the FWHM matched exactly."""
    # Half-power point of (g + 2 g^5)/3: g + 2 g^5 = 1.5.
    g0 = brentq(lambda g: g + 2 * g**5 - 1.5, 0.0, 1.0)
    w = (fwhm / 2) / np.sqrt(-np.log(g0))
    g = np.exp(-(((WL - peak) / w) ** 2))
    return (g + 2 * g**5) / 3


def xyz(spd: np.ndarray) -> np.ndarray:
    """CIE 1931 XYZ of a W/nm spectrum (Y in lumens / 683, i.e. luminous W)."""
    return np.array([spd @ XBAR, spd @ YBAR, spd @ ZBAR])


def xy(spd: np.ndarray) -> np.ndarray:
    X = xyz(spd)
    return X[:2] / X.sum()


def lumens(spd: np.ndarray) -> float:
    return KM * float(spd @ YBAR)


_LOC = CMFS.values[:, :2] / CMFS.values.sum(axis=1, keepdims=True)


def dominant_wl(spd: np.ndarray, white: np.ndarray = XY_E) -> float:
    """Dominant wavelength (nm), continuous: where the ray from `white` through the colour
    meets the spectral locus (linear between 1 nm samples). Negative = complementary
    (purple) colours, as in CIE practice."""
    p = xy(spd)
    d = p - white
    a, b = _LOC[:-1] - white, _LOC[1:] - white
    # Solve white + t*d = locus_i + s*(locus_{i+1}-locus_i) for each segment.
    e = b - a
    den = d[0] * e[:, 1] - d[1] * e[:, 0]
    with np.errstate(divide="ignore", invalid="ignore"):
        t = (a[:, 0] * e[:, 1] - a[:, 1] * e[:, 0]) / den
        u = (a[:, 0] * d[1] - a[:, 1] * d[0]) / den
    ok = (u >= 0) & (u <= 1) & np.isfinite(t)
    fwd = ok & (t > 0)
    sign = 1.0
    if not fwd.any():
        fwd, sign = ok & (t < 0), -1.0
    i = np.flatnonzero(fwd)[0]
    return sign * float(WL[i] + u[i])


@dataclass(frozen=True)
class Led:
    key: str
    part: str
    model: str
    wl_type: str
    wl: float
    wl_range: tuple[float, float]
    fwhm: float
    flux: float
    unit: str
    test_mA: float
    vf: float
    source: str
    template: str | None = None
    xy_bin: tuple[float, float] | None = None
    verified: bool = field(default=True)
    wl_nominal: float = 0.0  # library wl; template LEDs shift by (wl - wl_nominal)
    drive_mA: float | None = None  # operating current; None = datasheet test current

    @property
    def label(self) -> str:
        return self.key.replace("_", " ")

    def with_wl(self, wl: float) -> "Led":
        return replace(self, wl=wl)

    def shape(self) -> np.ndarray:
        """Peak-normalized relative spectrum."""
        if self.model == "template":
            return _template(self.template, round(self.wl - self.wl_nominal, 3))
        return _shape(self.wl_type, self.wl, self.fwhm)

    def peak_wl(self) -> float:
        return float(WL[self.shape().argmax()])

    def at(self, drive_mA: float | None) -> "Led":
        return replace(self, drive_mA=drive_mA)

    def spd(self) -> np.ndarray:
        """Absolute spectrum (W/nm) at full duty: datasheet output at the test current, scaled
        to `drive_mA` if set (wavelength shift with current is ignored)."""
        s = self.shape()
        k = 1.0 if self.drive_mA is None else (self.drive_mA / self.test_mA) ** DROOP
        if self.unit == "mW":
            return k * s * (self.flux / 1000.0) / s.sum()
        return k * s * self.flux / lumens(s)

    def watts(self) -> float:
        return float(self.spd().sum())

    def lumens(self) -> float:
        return lumens(self.spd())


@lru_cache(maxsize=4096)
def _template(name: str, shift: float) -> np.ndarray:
    """A digitized curve (phosphor LEDs), optionally shifted for bin-spread runs."""
    base = templates()[name]
    return base if shift == 0 else np.interp(WL - shift, WL, base, left=0, right=0)


@lru_cache(maxsize=4096)
def _shape(wl_type: str, wl: float, fwhm: float) -> np.ndarray:
    if wl_type == "peak":
        return ohno(wl, fwhm)
    # Dominant wavelength: find the peak whose spectrum has that dominant wavelength.
    pk = brentq(lambda p: dominant_wl(ohno(p, fwhm)) - wl, wl - 40, wl + 40, xtol=0.01)
    return ohno(pk, fwhm)


def load_library(path: Path | None = None) -> tuple[dict[str, Led], dict[str, dict]]:
    raw = tomllib.loads((path or ROOT / "leds.toml").read_text())
    boards = raw.pop("boards", {})
    leds = {}
    for k, v in raw.items():
        leds[k] = Led(
            key=k,
            part=v["part"],
            model=v["model"],
            wl_type=v["wl_type"],
            wl=float(v["wl"]),
            wl_range=tuple(v["wl_range"]),
            fwhm=float(v["fwhm"]),
            flux=float(v["flux"]),
            unit=v["unit"],
            test_mA=float(v["test_mA"]),
            vf=float(v["vf"]),
            source=v["source"],
            template=v.get("template"),
            xy_bin=tuple(v["xy_bin"]) if "xy_bin" in v else None,
            verified="UNVERIFIED" not in v["source"],
            wl_nominal=float(v["wl"]),
        )
    return leds, boards


def from_measured_csv(key: str, path: Path, flux_mw: float, **kw) -> Led:
    """Hook for spectrometer data: put a measured curve in the template table and use it."""
    data = np.loadtxt(path, delimiter=",", comments="#")
    curve = np.interp(WL, data[:, 0], data[:, 1], left=0, right=0)
    templates()[key] = curve / curve.max()
    pk = float(WL[curve.argmax()])
    return Led(key=key, part=kw.get("part", key), model="template", template=key, wl_type="peak",
               wl=pk, wl_nominal=pk, wl_range=(0, 0), fwhm=0, flux=flux_mw, unit="mW",
               test_mA=kw.get("test_mA", 0), vf=kw.get("vf", 0), source=str(path))
