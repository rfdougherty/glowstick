# Handoff: controller v2 design (2026-12-14)

State of the `controller-v2-design` branch when development moved from the Mac to a Linux box.
Read this first; then [controller-v2.md](controller-v2.md) (the proposal) and
[tools/spectral/README.md](../../tools/spectral/README.md) (the simulation tools).

## Project goal and working rules

- **Goal:** "the very best, deliberately over-engineered, full-spectrum, maximized gamut lamp
  ever". Complexity is fine when it improves the light (gamut, spectral fidelity, brightness,
  flicker precision); not for its own sake. Rank light quality above part count.
- **Optimize three things together:** gamut, a smooth high-fidelity white (TM-30 Rf, R9), and
  lumens. Never report a white without its brightness: a fidelity-only optimizer runs
  near-invisible LEDs (far-red, violet) at full duty and produces "perfect" 10 lm whites.
- **Stay focused on the optics.** The user chose a certified module over a bare chip for that
  reason.
- **Bench testing over USB:** flash the default `usb` PlatformIO env (duty capped at 0.35).
  Use `lamp` only when the lamp is on its own supply. All 7 channels at 50% drew ~1.6 A.
- **Datasheets:** link to them, don't commit them (`docs/datasheets/` is git-ignored).
- **Real spectra:** the user's spectrometer project (`../micros/spectrometer/`) will measure
  the LEDs. Prefer measured spectra (`glowspec.leds.from_measured_csv`) over the datasheet
  models once they exist.

## Done on this branch

| Commit | What |
|---|---|
| 18c677d | `tools/spectral`: LED spectral models, gamut, TM-30/CRI, smoothness; v2 proposal draft |
| e3da545 | Firmware: fidelity-optimized whites from a generated table (`src/core/white_table.h`) |
| cafd0f6 | Proposal: WROOM-1U, hybrid LEDC + PCA9685 PWM, I²C sensors; brightness floors |
| 19d8350 | 15-LED candidate library; absolute lumen floors; 8–15 LED search; 14-LED recommendation |
| 8f68da7 | Proposal §3.4: original ESP32 (WROOM-32UE), all 14 channels on-chip |
| b06be61 | Proposal §3.5: S3 + RP2040/RP2350 LED co-processor |

Key results (proposal §6):

- 14 LEDs: the current 7 plus PC amber, red-orange, red, 405 and 425 nm violets, sky blue and
  far-red.
- 93.1% of visible chromaticities (u′v′), against 77.7% for v1.
- Whites at Rf ≈ 98–99 and up to 1,312 lm, against ~500 lm for v1.
- Robust to bin spread. Nothing improves past 14 of the simulated candidates.
- 8 LEDs on the S3 alone already beat v1, but have to trade gamut against brightness and
  fidelity.

Firmware: native tests 40/40 pass; `pio run -e lamp` and `-e usb` build. The firmware has not
been flashed to hardware since the white-table change.

## High-CRI whites (2026-12-14, `compare_whites.py`, `out/whites/report.md`)

- Modelled: Luminus SST-20-WH Gen 2 at 2700 K and 4000 K (CRI > 95, R9 > 50, electrically
  isolated thermal path), traced from the datasheet's raster plot (`extract_raster_spd.py`).
  The traced curves give 2640 K / Ra 97 / R9 84 and 3860 K / Ra 98 / R9 96. Their flux is the
  85 °C minimum bin, against 25 °C typical for the Rebels, so their lumens are understated.
- **Cool white (2026-12-15): Nichia NVSW519A-V1, 5700 K, R9080** (`white_5700`). Its spectrum is
  vector, so `extract_nichia_spd.py` reads it exactly: 5690 K, Ra 95, R9 99. The datasheet rates
  it Ra 90 minimum, 93 typical. It is the only cool high-CRI high-power part found with both a
  published spectrum and an isolated thermal pad. The others fail:
  - Cree XP-G3/XP-G4 Broadcast: no spectrum;
  - XP-L2 Broadcast: an unscaled raster in a test report;
  - Luminus and Bridgelux 95-CRI parts: stop at 4000 K;
  - Samsung LH351 and OSRAM: ≤ 90 CRI.

  As the single white on the 14-LED board it ties with the 4000 K, which stays the pick. As a
  15th channel it adds ~200 lm.
- **Not modelled:** the Cree XP-G3 Broadcast 5700 K. CLD-DS139 has no spectrum for it, only the
  70/80 CRI whites.
- 14-LED board: TM-30 Rf is unchanged (~99; differences of ±0.3 are optimizer noise). Each
  white adds ~200 lm (1312 → 1474–1533 lm worst case; both: 1695 lm) and makes the whites
  smoother (6500 K: 0.17 → 0.11).
- Controls (any 15th LED): a second lime gives *more* lumens (1666 lm) but no smoothness; the
  670 nm deep red gives almost the same smoothness (0.13) but no lumens. Only a white gives both.
- A white instead of far-red keeps 14 channels: +160–220 lm and smoother, for −3.5 points of
  gamut (93.1 → 89.6% of visible, all of it near-invisible deep red). This bears on open
  decision 2.
- 8-LED board (S3 alone): a 9th channel with a white lifts worst-case Rf at ≥ 800 lm from 78.6
  to 96.4–98.0. Swapping a white in for one of the 8 always costs Rf, lumens or gamut.
- **13–16-of-17 search (`out/w13`–`w16`): the best 14-LED board now has a white.** Its *best
  gamut* pick swaps amber and the 660 nm deep red for the 670 nm deep red and the 4000 K
  white (`out/w14_best_gamut/`). Against the recommended 14, with the same channel count:
  - gamut is the same, 93.1%;
  - it is brighter: 1374 lm against 1312;
  - its whites are smoother: 0.18 against 0.29 (mean over the three CCTs);
  - Rf at ≥ 800 lm is 98.8, R9 99.

  Under bin spread it ranges 92.0–93.1% and 1330–1402 lm, against 1246–1340 lm. It is the
  new 14-LED candidate, and it keeps the ESP32 option open.
- At 15–16 LEDs, every pick except *balanced* uses both whites. The brightest boards reach
  1695 lm. Read `brightest`, `best_gamut` and `best_smooth`: *balanced* is a tie-break on gamut.
- The server's `leds.toml` now has 17 LEDs: rerunning `run_x.sh` would overwrite `x8`–`x15`
  with a different pool. Use a new `--name` prefix.

## Open decisions (proposal §8)

1. **LED PWM architecture:**
   - S3 + PCA9685 (§3.2);
   - original ESP32 alone (§3.4), capped at 14 channels by pins;
   - S3 + RP2040/RP2350 co-processor (§3.5).

   Claude's recommendation is the co-processor, if a second firmware is acceptable. Next to
   that, the ESP32 is the simplest if 14 channels is final.
2. Far-red: wanted for its own sake? For colour it adds nothing visible, and the white
   optimizer runs it at full duty (~1.3 W).
3. Power input: a 5 V adapter, or USB-C PD at 20 V with an on-board 5 V buck (recommended for
   14 channels, ~31 W).
4. Drivers on the controller board or on the LED board.
5. Drive current: 667 or 700 mA.
6. The 405 nm violet's V<sub>f</sub> headroom on a 5 V rail.

## Next steps

1. **High-CRI whites:** done for 2700, 4000 and 5700 K (see above). A 14–16-of-18 search with
   all three whites (`v14`–`v16`) is running on psychengine (`run_v.sh`).
2. Digitize the far-red (Cree CLD-DS56) SPD: its FWHM is currently a guess (25 nm).
3. Add a small power penalty to `white_best`/`gen_white_table.py`, so near-invisible channels
   are only used when they help.
4. Optics: how a 14-emitter cluster mixes into the selenite without colour fringes. This is
   the user's stated next design focus.
5. Measure the v1 LEDs and samples of the new parts with the spectrometer.

## Environment on Linux

```bash
# uv (Python) and PlatformIO
curl -LsSf https://astral.sh/uv/install.sh | sh
pipx install platformio          # or: uv tool install platformio
cd tools/spectral && uv sync && uv run selftest.py   # expect 20 PASS
cd ../.. && pio test -e native && pio run -e usb
```

- Serial port: on Linux the S3 shows up as `/dev/ttyACM0` (`/dev/tty.usbmodem101` on the
  Mac). Add yourself to the `dialout` group (`uucp` on Arch), or install the PlatformIO udev rules, to flash
  without sudo.
- `extract_datasheet_spd.py` needs `pdftocairo` (poppler-utils) and a local copy of DS68:
  luxeonstar.com returns 403 to scripts, so download it in a browser.

### Search runs on psychengine (192.168.1.20, 16-core Ryzen)

- The working copy is `~/glowstick-spectral/`, a copy of `tools/spectral` without `.venv`
  and `out`. The full results (86 MB, including `results.csv` for every size) are in
  `~/glowstick-spectral/out/x8 … x15`. Earlier runs that are now invalid are in `out/old/`.
- Only summaries are committed (`out/x_channel_count.*`, `out/xN/report.md` and `pareto.png`,
  and `out/x14_balanced/`). `tools/spectral/out/*` is git-ignored except `current7/`, so use
  `git add -f` to commit new results.
- Sync code: `rsync -a --exclude .venv --exclude out --exclude __pycache__
  tools/spectral/ 192.168.1.20:glowstick-spectral/`. **Don't use `--delete`**: it removes the
  run scripts (`run_x.sh`, `sweep_small.sh`) that live only on the server.
- Pull results: `rsync -a 192.168.1.20:glowstick-spectral/out/x* tools/spectral/out/`.
- Run time with `--jobs 30`: 8 LEDs (6,435 boards) ~90 min; 9 ~80 min; 10 ~60 min; 11
  ~35 min; 12–15 a few minutes each.
- **Killing jobs over ssh:** `pkill -f select8.py` also matches the remote shell running the
  command, because the pattern is in its own command line, and kills your ssh session (exit
  255). Use a bracketed pattern (`pkill -f "[s]elect8.py"`) and kill the wrapper script
  before its workers. Otherwise the wrapper starts the next size.

## LED datasheets found by the research (2026-12-13)

| Part | Datasheet |
|---|---|
| LUXEON C colour (violet 425, blue/sky blue, lime, PC amber, deep/far red) | [DS144](https://otmm.lumileds.com/adaptivemedia/f5fbe66cb9d857d62d895f92b8d6be3cc5919925) |
| LUXEON C ES colour (670 nm deep red, lime, mint) | [DS565](https://otmm.lumileds.com/adaptivemedia/42ef5f3e5a086530b792f1f74fab48a8f7cac801) |
| LUXEON CZ colour | [DS198](https://otmm.lumileds.com/adaptivemedia/9c21449c25a32f401ecccf9de6d4fdd6bc8533af) |
| Cree XP-E2 (far-red, PC amber, photo red) | [CLD-DS56](https://assets.cree-led.com/a/ds/x/XLamp-XPE2.pdf) |
| Cree XP-G3 (far-red, high-CRI white) | [CLD-DS139](https://assets.cree-led.com/a/ds/x/XLamp-XPG3.pdf) |
| Luminus SST-10-UV (405 nm) | [PDS-002674](https://download.luminus.com/datasheets/Luminus_SST-10-UV_Datasheet.pdf) |
| Luminus SST-20-WH Gen 2 (high-CRI warm white) | [PDS-003367](https://download.luminus.com/datasheets/Luminus_SST-20-WH_Gen%202_Datasheet.pdf) |
| OSRAM OSLON SSL 150 red-orange | [GA CSHPM1.23](https://look.ams-osram.com/m/23f26bbf0812a995/original/GA-CSHPM1-23.pdf) |
| ESP32-S3-WROOM-1/1U | [Espressif](https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf) |
| ESP32-WROOM-32E/32UE | [Espressif](https://www.espressif.com/sites/default/files/documentation/esp32-wroom-32e_esp32-wroom-32ue_datasheet_en.pdf) |
| PCA9685 | [NXP](https://www.nxp.com/docs/en/data-sheet/PCA9685.pdf) |
| PAM2804 | [Diodes](https://www.diodes.com/assets/Datasheets/PAM2804.pdf) |

Rejected because their thermal pads aren't neutral (anode and cathode pads only): Cree XQ-E,
Nichia NVSU119C/NVSU233C, and Nichia Optisolis, which is also limited to 100 mA.

No narrow-band parts exist at 550–575, 600–610 or 680–690 nm in the families checked.
