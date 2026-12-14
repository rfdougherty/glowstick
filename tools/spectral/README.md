# Spectral tools

Simulates what a set of LEDs can do: colour gamut, and how well they render colour when mixed
to white. Used to check the current 7-LED board and to choose LEDs for an 8-LED board.

```bash
cd tools/spectral
uv run selftest.py                    # sanity checks (D65, Ra=100 for a blackbody, locus, bins...)
uv run evaluate.py --firmware         # the current board, plus what firmware v0.2 mixed
uv run gen_white_table.py             # regenerate src/core/white_table.h (5-10 min)
uv run evaluate.py --leds royal_blue,blue,cyan,green,lime,amber,red_orange,deep_red --name my8
uv run select8.py --bins 30           # search every 8-of-N board (~15 min on 8 cores)
```

Outputs go to `out/<name>/`: `gamut.png` (CIE 1931 xy and CIE 1976 u′v′), `gamut_xy.png`
(a single xy panel styled after the Rec.2020 reference image), `spectra.png`, `report.md`.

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
- `violet` and `far_red` aren't in DS68. Their values are typical figures for the class and
  are marked UNVERIFIED in `leds.toml`.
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
  TM-30 Rf is the primary metric. CIE Ra uses only 8 desaturated samples and can be gamed by
  narrow-band mixes. R9 (saturated red) is listed because Ra hides it.
- **smooth**: the relative RMS difference between the mix and the reference illuminant
  (blackbody or CIE daylight) over 400–700 nm, at equal luminance. It measures how much the
  spectrum resembles a full-spectrum light, separately from how well it renders colour.
  `white_smooth` is the mix that minimizes it. Mixes can render colour well and still be spiky.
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
