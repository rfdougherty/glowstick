# Handoff: glowstick v2 design (2026-12-15)

Read this first; then [light-quality.md](light-quality.md) (the LED set and its simulated light),
[hardware.md](hardware.md) (the Pico 2 W design) and
[tools/spectral/README.md](../../tools/spectral/README.md) (the simulation tools). Earlier
options and search history are in [archive/](archive/).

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

## Where things stand

- **Decided:** Raspberry Pi Pico 2 W as the single MCU ([hardware.md](hardware.md)); 16 LEDs.
- **Open: far-red** ([light-quality.md §2.2](light-quality.md#22-far-red-open-decision)). Board A
  (no far-red): 90.6% gamut, 1,968 lm. Board B (with far-red): 93.1%, 1,806 lm. B's extra gamut
  is a thin wedge of purples and deep reds that can reach only ~1–5 lm.
- **Nothing built yet.** The firmware still targets the v1 board (ESP32-S3, 7 LEDs). Native
  tests pass; it has not been flashed since the white-table change.
- **Searches:** with far-red, `v15`/`v16` done on psychengine and `v14` running there; without
  far-red (`--exclude far_red`), f15/f16 done, f14 running locally, f13 queued on psychengine
  (`run_f13.sh`, waits for `run_v.sh`). The 13/14 rows in light-quality.md §3.3 are filled in
  when they finish.
- **Design figures:** `tools/spectral/design_figures.py` → `tools/spectral/out/design/`.
- **Git-ignored results the docs link to** must be committed with `git add -f`:
  `out/design*/*.png`, `out/[fv]1*/report.md`, `out/[fv]1*/pareto.png` and `out/f16_brightest/`.

## Next steps

1. Pico 2 W feasibility spike ([hardware.md §6](hardware.md#6-firmware-port)).
2. Power penalty in the white optimizer, then `white_table.h` for 16 LEDs.
3. Optics: a 16-emitter cluster into the selenite without colour fringes.
4. Measure the LEDs with the spectrometer; rerun the analysis with measured spectra.
5. Schematic and layout: controller board (Pico 2 W, sensors, PD input) and LED MCPCB
   (16 LEDs + drivers).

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
- `tools/spectral/out/*` is git-ignored except `current7/`: use `git add -f` for results to
  keep.
