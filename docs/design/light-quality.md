# Glowstick v2: light quality

**Status:** 2026-12-15. Simulated with [`tools/spectral`](../../tools/spectral/) from datasheet
spectra, until the spectrometer (`../micros/spectrometer`) measures the real LEDs. The hardware
that drives this board is in [hardware.md](hardware.md).

**Goal:** the best full-spectrum, widest-gamut lamp we can build. It is deliberately
over-engineered: we accept complexity that improves the light (gamut, spectral fidelity,
brightness, flicker precision), and nothing that leaves the light unchanged.

## 1. Conclusion

**16 LEDs**, with one open choice: **far-red**. Both candidates use 16 channels, the hardware
ceiling ([hardware.md](hardware.md)).

- **A, no far-red:** the current 7 minus the 660 nm deep red, plus PC amber, red-orange, red,
  violets at 405 and 425 nm, sky blue, a 670 nm deep red, and three high-CRI whites (2700,
  4000 and 5700 K).
- **B, with far-red:** the current 7 (keeping the 660 nm deep red) plus PC amber, red-orange,
  red, both violets, sky blue, far-red (730 nm), and the 4000 and 5700 K whites.

| | v1 (7 LEDs) | A: no far-red | B: with far-red |
|---|---|---|---|
| Gamut, share of all visible chromaticities (u′v′) | 77.7% | 90.6% | **93.1%** |
| Brightest white (worst of 2700/4000/6500 K) | 503 lm | **1,968 lm** | 1,806 lm |
| TM-30 Rf, whites ≥ 800 lm (worst CCT) | can't reach 800 lm | **99.0** | 98.7 |
| R9 (saturated red), fidelity whites | 86 | **98** | 96 |
| Fidelity whites' brightness (max Rf, 2700/4000/6500 K) | ~300 lm | **1,188–1,236 lm** | 1,087–1,124 lm |
| Smoothness, mean of three CCTs (0 = identical to daylight/blackbody) | 0.54 | **0.19** | 0.22 |

**The far-red trade** (section 2.2): B gains 2.5 points of gamut, but only at very low
luminance. A loses ~8% of its peak brightness and a little smoothness. Both render white
equally well.

The figures below show board A, and the first two compare it with v1. They are made by
[`design_figures.py`](../../tools/spectral/design_figures.py).

![Gamut, A against v1](../../tools/spectral/out/design/gamut_v1_v2.png)

*The v2 gamut (solid) against v1 (dotted, lightened) in CIE 1976 u′v′, the more nearly
perceptually uniform chromaticity space. v2 adds the violet corner, the sky-blue and cyan edge,
and red-orange and red along the red edge. Both cover all of sRGB and of Pointer's gamut of
real surface colours.*

![White spectra, v1 and v2](../../tools/spectral/out/design/smoothness_v1_v2.png)

*The smoothest white each board can make at ≥ 500 lm, against its reference illuminant
(blackbody below 5000 K, CIE daylight above) at the same luminance. Shaded: the difference.
The grey bands lie outside the 400–700 nm range the smoothness number measures. v1's whites
are three to five narrow peaks with deep gaps at 480–500 and 600–640 nm. v2's follow the
reference closely from 420 to 660 nm, apart from the 670 nm deep red's bump.*

![Fidelity whites](../../tools/spectral/out/design/white_spd.png)

*Top: every LED's spectrum, each normalized to its peak. Below: the fidelity whites behind the
Rf and R9 numbers in this document (maximum TM-30 Rf, at least 60% of the brightest white at
that CCT), against their reference illuminant. They are a little spikier than the smoothest
mixes above, because TM-30 rewards the 670 nm deep red's saturated-red rendering.*

![The 16 LEDs](../../tools/spectral/out/design/led_spectra.png)

*Each LED's spectrum at 700 mA on an absolute scale: narrow-band LEDs on top,
phosphor-converted ones below (on a different scale). The 405 nm violet emits the most power of
any LED but almost no lumens. No narrow-band LED exists at 550–575 or 600–610 nm, so lime, PC
amber and the whites fill that range.*

## 2. The boards

### 2.1 Board A (no far-red)

| # | LED | Part | lm at 700 mA (model) | Datasheet |
|---|---|---|---|---|
| 1 | lime | Lumileds LXML-PX02-0000 (Rebel) | 332 | DS68 |
| 2 | white 5700 K, R9 ≥ 80 | Nichia NVSW519A-V1 (R9080) | 276 | STS-DA1-6597E |
| 3 | white 4000 K, CRI > 95 | Luminus SST-20-WH40-A2-B7402 | 243 | PDS-003367 |
| 4 | white 2700 K, CRI > 95 | Luminus SST-20-WH27-A2-B4272 | 205 | PDS-003367 |
| 5 | PC amber | Lumileds LXM2-PL01-0000 (Rebel) | 198 | DS68 |
| 6 | green | Lumileds LXML-PM01-0100 (Rebel) | 184 | DS68 |
| 7 | amber | Lumileds LXM5-PL01 (Rebel) | 171 | DS68 |
| 8 | red-orange | Lumileds LXM5-PH01 (Rebel) | 162 | DS68 |
| 9 | cyan | Lumileds LXML-PE01-0070 (Rebel) | 137 | DS68 |
| 10 | red | Lumileds LXM5-PD01 (Rebel) | 115 | DS68 |
| 11 | sky blue | Lumileds L1C1-BLU1000000000, CAT bin 50 (480–485 nm) (LUXEON C) | 87 | DS144 |
| 12 | blue | Lumileds LXML-PB01-0040 (Rebel) | 74 | DS68 |
| 13 | royal blue | Lumileds LXML-PR02-A900 (Rebel) | 30 | DS68 |
| 14 | deep red 670 nm | Lumileds L1C2-DRD1000000000, bin 20 (665–675 nm) (LUXEON C ES) | 24 | DS565 |
| 15 | violet 425 nm | Lumileds L1C1-VLT1000000000 (LUXEON C) | 8 | DS144 |
| 16 | violet 405 nm | Luminus SST-10-UV-A130-G405-00 | 0.7 | PDS-002674 |

Board B replaces the 670 nm deep red (LUXEON C ES) with the 660 nm Rebel deep red
(LXM3-PD01, 33 lm) and the 2700 K white with far-red (Cree XPEBFR-L1-0000-00C01, 730 nm,
0.5 lm; Cree CLD-DS56). Every part has an electrically neutral or isolated thermal pad, which a shared MCPCB needs.
The datasheet links are in [the archived handoff](archive/HANDOFF-2026-12-15.md#led-datasheets-found-by-the-research-2026-12-13).
Full results: [`out/f16_brightest/report.md`](../../tools/spectral/out/f16_brightest/report.md).

**White light** (each CCT exactly on the Planckian locus, Duv = 0):

| CCT | mix | Rf | Rg | Ra | R9 | smooth | lm |
|---|---|---|---|---|---|---|---|
| 2700 K | max Rf | 99 | 100 | 99 | 98 | 0.33 | 1,201 |
| 4000 K | max Rf | 100 | 100 | 100 | 99 | 0.20 | 1,236 |
| 6500 K | max Rf | 99 | 100 | 98 | 97 | 0.15 | 1,188 |
| 2700 K | smoothest | 95 | 101 | 96 | 90 | 0.32 | 1,201 |
| 4000 K | smoothest | 99 | 100 | 98 | 93 | 0.18 | 1,236 |
| 6500 K | smoothest | 98 | 102 | 97 | 85 | 0.11 | 1,181 |

The *lm* column is the brightest each mix can be with no LED above 100% duty, holding at least
60% of the brightest white possible at that CCT. The brightest white of all, 1,968 lm, trades a
little Rf for lumens.

**Robust to bin spread.** Across 20 random draws within every coloured LED's wavelength bins
(5th–95th percentile), gamut stays at 89.6–90.9%, the brightest white at 1,862–1,974 lm, and Rf
at 97.6–98.8. The result doesn't depend on lucky bins.

**Conservative flux.** The SST-20 whites are modelled at their 85 °C minimum flux bin. The
Rebels and the Nichia are modelled at 25 °C typical.

### 2.2 Far-red: open decision

![Gamut, B against A](../../tools/spectral/out/design_farred/gamut_v1_v2.png)

*Board B (solid) against board A (dotted), in u′v′. The two hulls coincide except for a thin
wedge along the line of purples, from the 405 nm violet to the red end, and the tip beyond
the 670 nm deep red.*

What the 2.5 points are:

- **Hue.** Far-red sits at a dominant wavelength of 691 nm, against 653 nm for the 670 nm deep
  red. In xy they're only 0.01 apart, because the spectrum locus bunches up past 650 nm. Most
  of the extra u′v′ area is the purple wedge, not a new red.
- **Brightness.** Far-red emits 766 mW but only 0.5 lm at 700 mA; the eye barely sees 730 nm.
  Sampling 400 chromaticities inside the wedge, the brightest mix B can make there is **1 lm
  (median), 5 lm (90th percentile), 25 lm at most**. Just inside A's hull, the same purples
  reach ~25 lm. So the wedge holds real colours, but they are about 20× dimmer than their
  neighbours.
- **What it costs.** At 16 channels, far-red takes the place of a white: B is 162 lm dimmer
  at peak, its fidelity whites are ~100 lm dimmer and spikier, and R9 drops from 98 to 96.
- **Beyond colour.** Far-red has uses the colour metrics don't see: photobiology and plant
  experiments, or 730 nm in the sunset effects. If any of these matter, B is the board.

Without a non-colour reason, A gives more light. With one, B costs little. Figures for B
(white spectra, LED spectra) are in `tools/spectral/out/design_farred/`.

## 3. How it was modelled

### 3.1 LED spectra

Each LED is a whole spectrum, not a single wavelength
([tools README](../../tools/spectral/README.md#how-the-leds-are-modelled)):

- **Narrow-band LEDs** (InGaN blue to green, AlInGaP amber and red) use the
  [Ohno (2005)](https://doi.org/10.1117/1.1854432) model, with the width set to the datasheet's
  FWHM. Dominant-binned LEDs are solved for the peak that gives the bin's dominant wavelength.
- **Phosphor-converted LEDs** (lime, PC amber, the whites) use the datasheet's own curves. The
  Rebel and Nichia curves are vector art, read exactly from the PDFs; the SST-20 curves are
  traced from a raster plot.
- **Output:** datasheet flux at the test current, scaled to 700 mA as `(I/I_test)^0.85`.
- Measured spectra replace the models once the spectrometer has them
  (`glowspec.leds.from_measured_csv`).

### 3.2 Metrics

- **Gamut:** the convex hull of the LED chromaticities, as a share of all visible
  chromaticities in u′v′. (xy area over-weights green.)
- **White light:** a mix of LEDs has no single CRI; it depends on the duties. For each CCT, the
  optimizer finds the duties that maximize **TM-30 Rf** with the chromaticity held exactly on
  the Planckian locus. It reports Rf, Rg, CIE Ra and R9.
- **Brightness floors:** without one, the optimizer runs near-invisible LEDs (violet, deep red)
  at full duty and dims everything else, for a "perfect" 10 lm white. Every white is therefore
  scored at an absolute floor: **≥ 500 lm** (about v1's best) and **≥ 800 lm**. Absolute floors
  also compare boards of different sizes fairly.
- **Smoothness:** the relative RMS difference between a mix and its reference illuminant over
  400–700 nm, at equal luminance. 0 means identical to daylight or a blackbody. It measures
  how full-spectrum the light is, separately from how well it renders colour: a spiky mix can
  still score a high Rf.

### 3.3 The search

`select8.py` scored every board of 13 to 16 LEDs drawn from 17 candidates: the 10 Rebel
colours of DS68 plus the two violets, sky blue, the 670 nm deep red and the three whites.
The search was run both with far-red (18 candidates, `out/vN`) and without it (17 candidates,
`select8.py --exclude far_red`, `out/fN`). Without far-red the gamut ceiling falls from 93.1%
to 90.6%, and the 670 nm deep red holds the red corner.

Best board at each size without far-red, by one rule: the widest gamut, then worst-case Rf ≥ 98.5 for whites
of at least 800 lm, then the brightest white:

| LEDs | gamut (visible, u′v′) | brightest white | Rf, whites ≥ 800 lm | smoothness |
|---|---|---|---|---|
| v1 (7) | 77.7% | 503 lm | can't reach 800 lm | 0.54 |
| 13 | *search running* | | | |
| 14 | *search running* | | | |
| 15 | 90.6% | 1,793 lm | 98.9 | 0.21 |
| **16** | **90.6%** | **1,968 lm** | **99.0** | **0.19** |

- Earlier searches (8–15 LEDs) found that 8–12 LEDs can reach the full gamut, but not with
  ≥ 800 lm whites at Rf 98. The extra channels buy brightness and smoothness.
- **Past 14, only whites help**, and each white adds ~200–300 lm and smoother whites at the same
  gamut and Rf. With all three, 16 LEDs reach ~2,000 lm.
- With far-red, the same rule picks board B at 16 (93.1%, 1,806 lm, Rf 98.7, smoothness 0.22)
  and, at 15, B minus amber with the 2700 K white in place of the 4000 K (93.1%, 1,597 lm,
  Rf 98.9).
- **16 is where every measure peaks together.** It's also the hardware ceiling
  ([hardware.md](hardware.md#2-microcontroller-raspberry-pi-pico-2-w)).
- The best 15 is the 16 without the 2700 K white: the same gamut, Rf 98.9 and R9 97, 1,793 lm,
  smoothness 0.21 (`out/f15/results.csv`). It would leave one spare PWM channel. The 16 is
  ~175 lm brighter and a little smoother at 2700 K.

Reports: `tools/spectral/out/fN/report.md` for each size. The earlier searches are in
[archive/controller-v2-options-2026-12-15.md](archive/controller-v2-options-2026-12-15.md#6-led-selection).

## 4. The v1 board

([full report](../../tools/spectral/out/current7/report.md))

- **Gamut:** 77.7% of visible chromaticities (u′v′), and all of sRGB and of Pointer's gamut.
  Lime lies inside the hull, so it adds brightness and spectral fill but no gamut.
- **White light can be good:** mixed for fidelity, the 7 LEDs reach TM-30 Rf ≈ 94, Ra ≈ 95,
  R9 85–95, but only at ~300 lm, and spiky (smoothness 0.45–0.66).
- **Firmware v0.2's whites were not good:** they landed below the Planckian locus (magenta)
  with Ra 45–53. The firmware now uses a generated table (`src/core/white_table.h`, from
  `gen_white_table.py`) with TM-30 Rf 92–94 from 1500 to 10000 K, simulated.

## 5. Next steps

1. Add a small power penalty to the white optimizer (`white_best`, `gen_white_table.py`), so
   near-invisible channels (405 nm violet) are only used when they help. Then generate
   `white_table.h` for the 16-LED board.
2. Measure the v1 LEDs, and samples of the new parts, with the spectrometer before ordering the
   MCPCB, and rerun the analysis with measured spectra.
3. Optics: how a 16-emitter cluster mixes into the selenite without colour fringes.
