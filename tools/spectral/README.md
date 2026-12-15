# Spectral tools

Simulates what a set of LEDs can do: colour gamut, and how well they render colour when mixed
to white. Used to check the current 7-LED board and to choose the LED count and set for the v2
board ([light quality](../../docs/design/light-quality.md)).

```bash
cd tools/spectral
uv run selftest.py                    # sanity checks (D65, Ra=100 for a blackbody, locus, bins...)
uv run evaluate.py --firmware         # the current board, plus what firmware v0.2 mixed
uv run gen_white_table.py             # regenerate src/core/white_table.h (5-10 min)
uv run evaluate.py --leds royal_blue,blue,cyan,green,lime,amber,red_orange,deep_red --name my8
uv run select8.py --n 8 --bins 20     # search every 8-of-15 board (~90 min on 30 cores)
uv run channel_count.py x             # summarize runs named x8 ... x15 (select8.py --name xN)
uv run design_figures.py --leds royal_blue,...,white_4000   # figures for the design doc, against v1
```

`select8.py` takes `--n` (LEDs per board), `--exclude`/`--require` (LED keys), `--dup`
(allow two of an LED), `--jobs` and `--name`. Large searches were run on a 16-core server; the
committed results under `out/` are the summaries (`x_channel_count.*`, each size's `xN/report.md`
and `pareto.png`) and the full output for the recommended 14-LED board (`x14_balanced/`).

Outputs go to `out/<name>/`: `gamut.png` (CIE 1931 xy and CIE 1976 u′v′), `gamut_xy.png`
(a single xy panel styled after the Rec.2020 reference image), `spectra.png`, `report.md`.

`design_figures.py` writes the design proposal's figures to `out/design/` (`--name`), each
comparing a board with v1 (`--compare current7`):

- `gamut_v1_v2.png`: the u′v′ gamut, with v1's hull dotted and lightened;
- `smoothness_v1_v2.png`: the smoothest white of at least 500 lm at 2700/4000/6500 K (the mix
  behind the search's *smooth* column) against its reference illuminant, v1 and the board side
  by side on one scale. The difference is shaded, and the 400–700 nm band the metric uses is
  left unshaded;
- `led_spectra.png`: every LED's absolute spectrum at the drive current, with V(λ), so you
  can see which LEDs carry power but almost no lumens.

## How the LEDs are modelled

The LED data are in [`leds.toml`](leds.toml). Each LED gets a whole spectrum, not just a single
wavelength:

- **Single-colour LEDs** (InGaN blue/cyan/green, AlInGaP amber/red) use the
  [Ohno (2005)](https://doi.org/10.1117/1.1854432) LED model, `(g + 2g⁵)/3` with a Gaussian `g`.
  Its width is set so the FWHM matches DS68 Table 2 exactly. Lumileds bins Royal Blue and Deep
  Red by *peak* wavelength and everything else by *dominant* wavelength (Table 1, note 2). For
  dominant-binned LEDs the tool solves for the peak that gives the bin's dominant wavelength.
  For a 30 nm green that peak is ~2 nm short of the dominant wavelength; for deep red (660 nm peak) the
  dominant wavelength is ~648 nm.
- **Phosphor-converted LEDs** (Lime, PC Amber) can't be described by one peak and a width. They
  use the datasheet's own curves. Fig. 1 on page 7 of the DS68 PDF is vector art, so
  [`extract_datasheet_spd.py`](extract_datasheet_spd.py) reads the exact published curves out of
  the PDF into [`data/luxeon_rebel_spd.csv`](data/luxeon_rebel_spd.csv). The self-test checks
  that both curves land in their Table 8 colour bins.
- **Output**: the datasheet's typical flux (lm) or radiometric power (mW) at its test current,
  scaled to the drive current as `(I/I_test)^0.85` (droop). Royal Blue is rated at 700 mA, the
  others at 350 mA.
- LEDs beyond DS68 (two violets, sky blue, a 670 nm deep red, far-red) come from their own
  datasheets, listed in `leds.toml` with the revision used. Test conditions differ between
  makers: LUXEON C flux is at T<sub>j</sub> = 85 °C (conservative next to the Rebel's 25 °C),
  and Cree's colour flux is a minimum bin. The far-red datasheet gives no FWHM: 25 nm is
  assumed.
- Real spectra: `glowspec.leds.from_measured_csv()` loads a spectrometer CSV (wavelength, power)
  as an LED. Once the LEDs are measured, use that.

`selftest.py` also compares the Ohno model at each bin centre with the plotted datasheet curve.
They differ by at most 0.02 Δu′v′. The plotted curves are a single sample LED, not the bin centre.

## Metrics

- **Gamut**: convex hull of the LED chromaticities, with area in xy and u′v′. The tool also
  reports how much of all visible chromaticities, Rec.2020, sRGB and
  [Pointer's gamut](https://doi.org/10.1002/col.5080050308) (real surface colours) the hull
  covers. Compare boards in u′v′: xy area overweights green.
- **White light**: a mix of LEDs has no single CRI. Its CRI depends on the duties. For each CCT
  (2700/4000/6500 K), `white_best` finds the non-negative duties that maximize **TM-30 Rf**
  while holding the chromaticity exactly on the Planckian locus (Duv = 0). The tool reports
  Rf, Rg, CIE Ra and R9 for that mix, and its maximum lumens with no LED above 100% duty.
  With `lm_frac` (the search uses 0.6), the white must keep at least that fraction of the
  brightest white the LEDs can make at that colour (a linear program, `max_lumens`). Without the
  floor, Rf is nearly indifferent to LEDs you can barely see. The optimizer then runs far-red or
  violet at full duty and dims everything else, giving a "perfect" 10 lm white.
  A relative floor can't compare boards of different sizes: a board with more LEDs has a
  brighter maximum, so its floor is higher. `lm_min` sets an absolute floor in lumens instead,
  and the search reports worst-case Rf at ≥ 500 lm and ≥ 800 lm (about the current board's
  maximum, and well above it). A board that can't reach a floor gets no score (nan) there.
  TM-30 Rf is the primary metric. CIE Ra uses only 8 desaturated samples and can be gamed by
  narrow-band mixes. R9 (saturated red) is listed because Ra hides it.
- **smooth**: the relative RMS difference between the mix and the reference illuminant
  (blackbody or CIE daylight) over 400–700 nm, at equal luminance. It measures how much the
  spectrum resembles a full-spectrum light, separately from how well it renders colour.
  `white_smooth` is the mix that minimizes it. Mixes can render colour well and still be spiky.
  The search reports it for whites of at least 500 lm.
- **Firmware v0.2 baseline** (`--firmware`, current board only):
  [`glowspec/firmware.py`](glowspec/firmware.py) ports the old geometric mixer from
  `src/core/color.cpp`. It applies that mixer's duties to the modelled LED spectra, which shows
  where the light really landed: the mixer worked from its own xy table, and the true LED
  chromaticities differ from it.
- **Firmware white table**: [`gen_white_table.py`](gen_white_table.py) writes
  `src/core/white_table.h`, which the firmware now uses. It holds the primaries (xy and lm from
  the LED models) and `white_best` mixes from 1500 to 10000 K plus D65. Each CCT warm-starts
  from its neighbour, so `mixKelvin()` can interpolate between rows. Regenerate it after the LEDs
  are measured, or for a new board (`--board`).

Uses [colour-science](https://www.colour-science.org/) for the CIE 1931 2° observer, CIE 13.3
and TM-30-18.
