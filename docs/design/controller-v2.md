# Glowstick controller v2: design proposal

**Status:** draft for discussion (2026-12-13). The LED choice in section 6 waits on the
simulation results in [`tools/spectral`](../../tools/spectral/).

## 1. Summary

- **Microcontroller:** the [Seeed XIAO ESP32-S3][xiao] replaces the Wemos S3 Mini. The XIAO is
  soldered flat to the controller board through its castellated edge pads.
- **LED drivers:** eight [PAM2804][pam] synchronous buck constant-current drivers, one per LED,
  as in Ben Krasnow's [MultiSpectLED](https://github.com/benkrasnow/MultiSpectLED). They replace
  the seven linear MOSFET current sinks.
- **LEDs:** an eighth channel, with the set chosen by the gamut and colour-rendering simulation
  (section 6).
- **Power:** the LEDs run from a dedicated 5 V supply, and USB powers only the logic. A USB
  port can then never be overloaded, so the "35% on USB" firmware build is no longer needed
  on this board.

## 2. Why change

What's wrong with the v1 board, from the [README](../../README.md#measurements) measurements:

| v1 problem | Effect | v2 fix |
|---|---|---|
| Linear current sinks drop (V<sub>supply</sub> − V<sub>f</sub>) × I in a MOSFET and a 0.75 Ω resistor | A red or amber channel wastes ~1.9 W of its 3.35 W: about 42% efficient. The MOSFETs reach 62–65 °C at 50% duty, so amber and deep red are capped at 75% and lime at 90% | The buck regulates current at 85–93%. Each IC dissipates ~0.15 W (section 4.3) |
| No pull-downs on the gate drive | LEDs flash while the MCU resets or is unplugged | A 100 kΩ pull-down on every EN pin |
| MCU on headers, TO-220 parts, through-hole | Big board and hand assembly | One SMT board (target ~45 × 35 mm, to be confirmed in layout), assembled by JLCPCB/PCBWay |
| 7 PWM channels | A gap between amber (590 nm) and deep red (660 nm), which hurts red rendering and full-spectrum mixes | 8 channels: ESP32-S3 LEDC has exactly 8 |

## 3. Microcontroller: XIAO ESP32-S3

From the [XIAO ESP32-S3 Series datasheet][xiao] (v26.11.3):

- 21 × 17.8 mm module with ESP32-S3R8, 8 MB PSRAM, 8 MB flash, native USB-C, and a
  battery charger we won't use.
- **11 GPIO (D0–D10) on castellated edge pads** at 2.54 mm pitch, plus 5V/VBUS, 3V3 and GND.
  Section 7.3 of the datasheet gives the pad dimensions; use the Standard footprint, not the Plus one. Only the edge pads need to be soldered: nothing in
  this design uses the bottom pads (JTAG, BOOT, battery).
- **Antenna:** an external 2.4 GHz FPC antenna on a U.FL connector (in the retail package).
  It must sit away from the heatsink and metal enclosure parts: stick it to the inside of the
  enclosure wall, not the heatsink.
- **Power input** (datasheet §4.3.1): the board can take an external regulated 5 V on the VBUS
  pin *only through a series Schottky diode* (anode at the supply, cathode at VBUS). The diode
  stops the supply back-feeding the USB host when both are connected. Never feed 3V3 from
  outside.
- **VBUS is not a power bus for the LEDs.** Seeed load-tested the VBUS pad to just 2.3 A for
  under 10 s, with a 0.25 V drop and a temperature rise. The LED rail must come straight from
  the DC input and never pass through the module.

### 3.1 Pin map

| XIAO pin | GPIO | Function | Why this pin |
|---|---|---|---|
| D0 | 1 | LED 1 EN | ADC-capable but not needed; no output at boot |
| D1 | 2 | LED 2 EN | " |
| D3 | 4 | LED 3 EN | " |
| D4 | 5 | LED 4 EN | " |
| D5 | 6 | LED 5 EN | " |
| D8 | 7 | LED 6 EN | " |
| D9 | 8 | LED 7 EN | " |
| D7 | 44 | LED 8 EN | U0RXD: an input during boot, so the pull-down holds it low |
| D2 | 3 | NTC thermistor on the LED board (ADC1_CH2) | ADC1 (ADC2 conflicts with Wi-Fi). GPIO3 is a strapping pin only for JTAG source selection, which is unused |
| D10 | 9 | LED-rail voltage sense, divider 10k/10k (ADC1_CH8) | lets the firmware tell when the 5 V LED supply is missing or sagging |
| D6 | 43 | spare / debug UART TX | U0TXD prints the ROM boot log, so it can't drive an LED |

Avoid D6 for LEDs. ESP32-S3's LEDC peripheral has 8 channels, so all eight LEDs get hardware
PWM at the current 500 Hz / 14-bit setting.

## 4. LED drivers: PAM2804 buck, one per LED

From the [PAM2804 datasheet][pam] (Diodes DS36403 rev 3-2):

| Parameter | Value |
|---|---|
| Input voltage | 2.5–6.0 V |
| Output current | up to 1 A; I<sub>LED</sub> = 0.1 V / R<sub>S</sub> (V<sub>FB</sub> 0.095–0.105 V) |
| Switching | 1.5 MHz (1.2–1.8), synchronous, R<sub>DS(on)</sub> 0.30 Ω (P) / 0.35 Ω (N) typ |
| Efficiency | up to 93% |
| EN | > 1.5 V on, < 0.3 V off, leakage ±0.01 µA (**no internal pull-down**) |
| PWM dimming | on EN; "the recommended PWM frequency is 500 Hz" |
| Protection | soft-start, UVLO, open- and short-LED, thermal shutdown at 150 °C (30 °C hysteresis) |
| Package | TSOT25, θ<sub>JA</sub> 250 °C/W, so 0.4 W maximum at 25 °C |
| Dropout | above 100% duty it runs as an LDO: V<sub>LED</sub> = V<sub>IN</sub> − I<sub>LED</sub>(R<sub>DS(on)</sub> + R<sub>L</sub> + R<sub>S</sub>) |

### 4.1 Per-channel circuit

`VIN(5 V) ─ 10 µF ─ PAM2804 ─ SW ─ L ─ LED+ ; LED− ─ FB ─ R_S ─ GND ; 10 µF across the LED`

| Part | Value | Notes |
|---|---|---|
| R<sub>S</sub> | **0.15 Ω 1% 0805, ≥ 1/4 W** | 667 mA, the same as v1's 670 mA, so the thermal experience carries over. 0.143 Ω gives 700 mA. Each dissipates 67 mW |
| L | 4.7 µH, **I<sub>sat</sub> ≥ 1.5 A**, DCR ≤ 0.1 Ω | Diodes recommends 1–4.7 µH. Ben's CBC2518T4R7M saturates at 920 mA, fine at his 500 mA but marginal at 700 mA, where the peak is about I<sub>LED</sub> + ½ ripple |
| C<sub>IN</sub>, C<sub>OUT</sub> | 10 µF X5R/X7R, 0805, 10 V | as Ben's design |
| R<sub>EN</sub> pull-down | **100 kΩ** to GND at each EN | Ben's lesson: EN floats during programming, so LEDs flash and draw supply current |
| Series R on EN | 100 Ω | damps ringing on the PWM line |

Layout: the datasheet's checklist applies (short, wide VIN/SW/GND; FB taken straight from
R<sub>S</sub>). Keep each switching loop small, and keep the eight inductors away from the
antenna.

### 4.2 Headroom

At 5.0 V in and 667 mA: V<sub>LED,max</sub> ≈ 5.0 − 0.667 × (0.45 + 0.1 + 0.15) ≈ 4.5 V,
using worst-case R<sub>DS(on)</sub>. That's well above the highest Rebel V<sub>f</sub> max
(3.51 V, DS68 Table 3) and covers a 405 nm violet. A 280 nm UV-C LED (Ben's 5–7.5 V) would
**not** work, so stay with visible LEDs.

### 4.3 Losses and supply sizing

Per IC, with the datasheet's loss formula and typical R<sub>DS(on)</sub>, switching losses
excluded:
P ≈ I²·(V<sub>o</sub>·R<sub>H</sub> + (V<sub>in</sub>−V<sub>o</sub>)·R<sub>L</sub>)/V<sub>in</sub>
≈ 0.16 W at V<sub>o</sub> = 2.2–3.3 V. That's under half the 0.4 W limit, but give each IC a
ground pour with vias.

All eight LEDs at 667 mA, average V<sub>f</sub> ≈ 2.9 V and ~88% efficiency take about
**17.6 W, or 3.5 A from 5 V**. Proposal:

- 5 V / 4 A (20 W) regulated adapter on a USB-C power-only receptacle (5.1 kΩ CC pull-downs)
  or a barrel jack. The firmware's total power budget is set to the adapter rating and dims
  the whole mix to stay inside it, as now.
- Input protection: a P-MOSFET for reverse polarity, a 5 A polyfuse, an SMBJ5.0A TVS (the
  PAM2804's 6.0 V maximum leaves little margin), and 220 µF bulk capacitance.
- XIAO logic: fed from the LED 5 V rail through a Schottky into VBUS, as the datasheet
  requires. Plugging in USB for programming then powers only the logic. When only USB is
  connected, the LED rail is off, and D10's rail sense tells the firmware so.

### 4.4 Dimming caveat

The PAM2804 soft-starts each time EN goes high ("Start up with Enable" plot, datasheet p.5).
Short PWM pulses are therefore lost or rounded, so light output at low duty won't track the
duty. The datasheet curve only shows I<sub>LED</sub> vs duty at 500 Hz, and the text gives no
start-up time. **Before layout is frozen:** build one channel and measure light vs duty with
a photodiode from 0.1% to 100%. Then the firmware can apply a per-channel linearization table
and a minimum duty. The 40 Hz flicker feature has the same issue and needs the same
measurement.

## 5. LED module and thermal

- The v1 module is a LuxeonStar SP-02, seven Rebels custom-mounted on a 40 mm round
  CoolBase. Eight LEDs need either a new custom order from LuxeonStar or our own 40 mm
  aluminium MCPCB with eight Rebel footprints, which JLCPCB makes. An LED that isn't a Rebel
  (e.g. a 3535-package violet) needs its own footprint, and its thermal pad must be electrically
  neutral or tied to ground. MultiSpectLED learned this when the Luxeon IR LEDs' pads turned
  out to be tied to the anode.
- Put an NTC (10 k, B = 3435) on the LED board, wired to D2. Then add the over-temperature
  cutoff that the README lists as a TODO.
- Each LED channel needs its own anode and cathode wire: 16 wires plus 2 for the NTC. Use an
  18-pin, 1.25 mm or 2.0 mm locking connector, or two 10-pin ones.

## 6. LED selection

*Pending: the 8-LED search in `tools/spectral/select8.py` is running. This section will compare
the current 7 LEDs with the best 8-LED sets for gamut, white-light fidelity (TM-30 Rf at
2700/4000/6500 K) and a balance of the two.*

Findings so far, on the current 7-LED board ([full report](../../tools/spectral/out/current7/report.md)):

- **Gamut:** the hull covers 77.6% of all visible chromaticities (u′v′), 98.9% of Rec.2020
  (u′v′), and all of sRGB and of Pointer's gamut of real surface colours. Lime lies inside the
  hull, so it adds brightness and spectral fill but no gamut.
- **White light can be very good:** mixed for fidelity, the 7 LEDs reach TM-30 Rf ≈ 94, Ra ≈ 95,
  R9 85–95 at 2700, 4000 and 6500 K.
- **Firmware v0.2's whites were not:** applied to the modelled LED spectra, the v0.2
  `white()` and `mixKelvin()` land 0.004–0.009 below the Planckian locus (a magenta tint) and
  render poorly: Ra 45–53, R9 −140 to −225 at 2700 K, 6500 K and "white". The cause is
  the 6-direction complementary-pair white. It saturates deep red and starves lime. The
  firmware's xy table also puts cyan at (0.030, 0.500), but the modelled cyan is at
  (0.077, 0.540). This didn't need new hardware. The firmware now uses a generated table
  (`src/core/white_table.h`, from `tools/spectral/gen_white_table.py`): primaries computed from
  the LED models, and fidelity-optimized whites from 1500 to 10000 K, with TM-30 Rf 92–94
  throughout (simulated) and D65 at Rf 94 / Ra 96.

![current gamut](../../tools/spectral/out/current7/gamut.png)

## 7. Firmware changes

- `kN = 8`, a new `pins::kLed`, a new `kHwChannel` and new primaries (generated from the
  simulator's xy, or better, from measurements).
- Remove the 35% USB cap on this board, since the LEDs can't draw from USB. Keep the per-LED
  thermal ceilings until v2 has been measured.
- Read the rail sense (D10) and the NTC (D2), with an over-temperature cutoff.
- Regenerate `white_table.h` for the 8-LED board (`gen_white_table.py --board ...`).
- Duty linearization per channel (section 4.4).

## 8. Open questions

1. Board LED set (section 6): maximize gamut, maximize white quality, or balance them?
2. Drive current: 667 mA (same as v1) or 700 mA? The AlInGaP colours (amber, red) are rated
   700 mA DC, so 667 mA leaves a little margin.
3. Power input: USB-C power-only or a barrel jack?
4. LED module: a LuxeonStar custom 8-up or our own MCPCB?
5. Measure the v1 LEDs with a spectrometer before choosing. The simulator takes measured
   spectra (`from_measured_csv`), and the bin spread (cyan 490–515 nm, green 520–540 nm) is as
   large as the differences between candidate boards.

[xiao]: https://files.seeedstudio.com/wiki/XIAO/Seeed_Studio_XIAO_ESP32-S3_Series_Datasheet-26.11.3.pdf
[pam]: https://www.diodes.com/assets/Datasheets/PAM2804.pdf
[ds68]: https://luxeonstar.com/wp-content/uploads/documentation/ds68.pdf
