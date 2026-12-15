# Glowstick controller v2: design proposal

**Status:** draft for discussion (2026-12-15). Section 6 recommends 14 LEDs, from the
simulations in [`tools/spectral`](../../tools/spectral/); LED spectra are still datasheet
models until the spectrometer measures them.

**Goal:** the best full-spectrum, widest-gamut lamp we can build. It is deliberately
over-engineered: we accept complexity that improves the light (gamut, spectral fidelity,
brightness, flicker precision). We don't add complexity that leaves the light unchanged.

## 1. Summary

- **Microcontroller:** an Espressif [ESP32-S3-WROOM-1U-N16R2][wroom] module on our own board,
  replacing the Wemos S3 Mini. The module is certified, has a U.FL antenna connector and plenty
  of GPIO.
- **LEDs: 14** (section 6): the current 7 without amber and the 660 nm deep red, plus PC amber,
  red-orange, red, two violets (405 and 425 nm), sky blue, a 670 nm deep red, far-red and a
  4000 K high-CRI white. Simulated: 93% of all visible chromaticities (v1: 78%), white light
  at TM-30 Rf ≈ 99, and up to ~1,370 lm of white (v1: ~500 lm).
- **LED channels:** the 8 brightest LEDs use the S3's LEDC peripheral at 14-bit/500 Hz. The
  other 6 use a [PCA9685][pca] 16-channel 12-bit PWM controller, clocked from the S3 so its PWM
  stays in lockstep with the LEDC channels (section 3.2). 10 PCA9685 channels stay spare.
- **LED drivers:** one [PAM2804][pam] synchronous buck constant-current driver per LED, as in Ben
  Krasnow's [MultiSpectLED](https://github.com/benkrasnow/MultiSpectLED). These replace the
  linear MOSFET current sinks.
- **Sensing:** the I²C bus carries an LED-rail power monitor and a precision temperature sensor
  on the LED board. The firmware then limits power and temperature from measurements, not
  from estimates based on duty.
- **Alternative MCU (section 3.4):** the original ESP32 (ESP32-WROOM-32UE) has 16 LEDC
  channels, enough for all 14 LEDs on-chip at 16-bit with no PCA9685 and no clock sync. It
  costs a USB-UART bridge, native USB and any room to grow past 14. Or keep the S3 and
  give the LEDs a dedicated RP2040/RP2350 co-processor (section 3.5): 16-bit, aligned by
  construction, and independent of the S3, at the cost of a second firmware. Undecided
  (section 8).
- **Power:** the LEDs run only from the DC input, never from USB, so plugging in USB to program
  the board can't overload a port.

## 2. Why change

What's wrong with the v1 board, from the [README](../../README.md#measurements) measurements:

| v1 problem | Effect | v2 fix |
|---|---|---|
| Linear current sinks drop (V<sub>supply</sub> − V<sub>f</sub>) × I in a MOSFET and a 0.75 Ω resistor | A red or amber channel wastes ~1.9 W of its 3.35 W: about 42% efficient. The MOSFETs reach 62–65 °C at 50% duty, so amber and deep red are capped at 75% and lime at 90% | The buck regulates current at 85–93%. Each IC dissipates ~0.15 W (section 4.3) |
| No pull-downs on the gate drive | LEDs flash while the MCU resets or is unplugged | A 100 kΩ pull-down on every EN pin |
| MCU on headers, TO-220 parts, through-hole | Big board and hand assembly | One SMT board (target ~45 × 35 mm, to be confirmed in layout), assembled by JLCPCB/PCBWay |
| 7 PWM channels | A gap between amber (590 nm) and deep red (660 nm), which hurts red rendering and full-spectrum mixes | 8 channels on LEDC (all the S3 has), plus up to 16 more on a PCA9685 |
| Module on headers with 11 usable GPIO | No pins left for more channels, sensors or a synchronised PWM clock | WROOM-1U on the board, with ~30 GPIO to spare |

## 3. Microcontroller: ESP32-S3-WROOM-1U-N16R2

From the [ESP32-S3-WROOM-1/1U datasheet][wroom] (v1.8):

- 18.0 × 19.2 × 3.2 mm castellated module. Up to 36 GPIO, 3.0–3.6 V supply. The supply must
  deliver at least 0.5 A.
- **Variant: N16R2** (16 MB quad flash, 2 MB quad PSRAM). Every variant with octal PSRAM (R8,
  R16V) is rated only to **65 °C ambient**, and those variants also lose IO35–37 to the PSRAM.
  N16R2 is rated to 85 °C, which matters inside a lamp. The firmware uses 16.5% of internal
  RAM today and needs no PSRAM, so 2 MB is headroom. 16 MB flash covers OTA and the web page.
- **Antenna:** U.FL. To stay within the module's certification, the external antenna must not
  exceed 2.33 dBi gain. Mount it away from the heatsink and metal enclosure parts.
- **EN:** 10 kΩ / 1 µF RC delay, as Espressif recommends, plus a reset button. BOOT (IO0)
  button.
- **USB:** native USB on IO19/IO20 to a USB-C connector, for programming, the serial console
  and JTAG. No USB-UART chip is needed.
- **Strapping pins** IO0, IO3, IO45 and IO46 stay off the LED channels.

### 3.1 Pin map

| Module pin | GPIO | Function | Notes |
|---|---|---|---|
| 4–11 | IO4, IO5, IO6, IO7, IO15, IO16, IO17, IO18 | LED 1–8 EN (LEDC, 14-bit) | One contiguous run on one edge, so the 8 PWM lines route together. 100 kΩ pull-down on each |
| 39 | IO1 | I²C SDA | Shared by the PCA9685, the INA228 and the TMP117. 2.2 kΩ pull-ups |
| 38 | IO2 | I²C SCL | |
| 32 | IO39 | PCA9685 EXTCLK | CLK_OUT3 (datasheet pin table). Divider and source options still to confirm in the ESP32-S3 technical reference manual |
| 35 | IO42 | PCA9685 OE (active low) | 10 kΩ pull-up: outputs disabled until the firmware has configured them |
| 18 | IO10 | INA228 ALERT | over-power or under-voltage interrupt |
| 19 | IO11 | TMP117 ALERT | over-temperature interrupt, can also cut power in hardware (section 5) |
| 13–14 | IO19, IO20 | USB D−/D+ | |
| 27 | IO0 | BOOT button | strapping |
| 36–37 | RXD0, TXD0 | debug header | UART0 |
| — | IO12–14, IO21, IO38, IO40, IO41, IO47, IO48 | spare | e.g. a local button or encoder |

### 3.2 More than 8 channels: hybrid PWM

The ESP32-S3 has exactly 8 LEDC channels. We don't use MCPWM or software PWM for LEDs.
Channels beyond 8 come from a [PCA9685][pca] (NXP, rev 4, 2015):

| PCA9685 property | Value (datasheet) | Effect for us |
|---|---|---|
| Channels, resolution | 16, 12-bit (4096 steps) | 4× coarser than LEDC's 14-bit. Put the LEDs that dim deepest (night light, sunrise) on LEDC |
| PWM frequency | 24–1526 Hz via a prescaler; internal 25 MHz oscillator (typical; no tolerance given) | set to ~500 Hz, the PAM2804's recommended dimming frequency |
| External clock | EXTCLK pin, DC–50 MHz | driven from the S3 (IO39), so the PCA9685's PWM is frequency-locked to the S3 and the flicker engine |
| Glitch-free updates | new ON/OFF values take effect at the end of the current PWM cycle; outputs change on I²C STOP (default) or ACK | no partial pulses when the duty changes |
| Phase per channel | each channel has its own ON count | staggers the extra drivers' turn-on edges across the period, spreading input current |
| Power-up | outputs LOW at power-on reset; OE high disables them | no flash at boot or while programming |
| Supply, I²C | 2.3–5.5 V; I²C up to 1 MHz (Fm+) | runs from 3.3 V |

**Flicker.** The flicker engine updates every 1 ms. Writing all 16 PCA9685 channels takes about
70 bytes, ≈1.5 ms at 400 kHz I²C, so the firmware writes only the channels that changed, and
only once per PWM period (2 ms at 500 Hz). With EXTCLK from the S3, that period is known and
fixed, so LEDC and PCA9685 channels flicker in phase. On its free-running oscillator, the
PCA9685 would apply updates at an unknown point within its cycle: up to ~8% phase jitter on a
40 Hz sine.

### 3.3 Sensors on I²C

- **INA228** (or similar) shunt monitor on the LED 5 V rail: voltage, current and power. The
  firmware's power budget then uses measured watts, not a model, and can see a sagging
  adapter.
- **TMP117** (or similar) on the LED board, beside the LEDs. Its ALERT pin can also gate the
  PCA9685 OE and an enable on the LED rail, so an over-temperature cuts the LEDs even if the
  firmware hangs.

### 3.4 Alternative: original ESP32 (ESP32-WROOM-32UE), all 14 channels on-chip

The original ESP32's LEDC peripheral has **16 channels**, 8 high-speed and 8 low-speed, all
clocked from the 80 MHz APB clock ([ESP-IDF LEDC docs][ledc32]). That covers the recommended 14
LEDs with no PCA9685.

| | S3 + PCA9685 (sections 3.1–3.2) | ESP32-WROOM-32UE |
|---|---|---|
| PWM channels | 8 LEDC + 16 PCA9685 = 24 | 16 LEDC |
| Resolution at 500 Hz | 14-bit (LEDC), 12-bit (PCA9685) | **16-bit on every channel** (80 MHz / 500 Hz = 160,000 counts) |
| Sync for flicker | needs EXTCLK from a CLK_OUT pin (config not yet confirmed) and once-per-period I²C writes | one clock, no sync work (below) |
| Duty update latency | LEDC: next period. PCA9685: an I²C transaction (~0.1–1.5 ms), then its next period | next period, for all channels |
| Firmware | two PWM back ends | one, as today |
| Parts | + PCA9685, EXTCLK trace, OE pull-up | + USB-UART bridge (e.g. CP2102N) and a 2-transistor auto-reset circuit |
| USB | native: serial, flashing and JTAG on one port | UART bridge for serial and flashing; JTAG needs an external probe |
| LED channels available | 24 (10 spare) | **14 is the ceiling**: limited by clean GPIO, not LEDC (below) |
| Chip | ESP32-S3 (2021), BLE 5 | ESP32 (2016), BT Classic + BLE 4.2 |
| Ambient rating | 85 °C (N16R2) | 85 °C (-UE N4/N8/N16) |

**Sync.** Every channel counts from the same 80 MHz clock, so they can never drift apart. In
the HAL, use the ESP-IDF LEDC API directly (it's available under Arduino) to bind all 8
high-speed channels to one high-speed timer and all 8 low-speed channels to one low-speed timer,
then start both timers together. Arduino's `ledcAttach` spreads channels over several timers,
started at arbitrary times. High-speed duty changes apply at the next period; low-speed changes
need a software update trigger (`ledc_update_duty`), then also apply at the next period.

**Pins.** The WROOM-32UE has fewer clean outputs than its 16 channels suggest:

- GPIO6–11 are the flash; GPIO1/3 are UART0, needed for programming.
- GPIO34–39 are input-only. GPIO0 must be high to boot.
- GPIO5, 14 and 15 put out signals during boot, and 5 and 15 have internal pull-ups that would
  turn a driver on through its 100 kΩ pull-down.

That leaves exactly 16 good outputs, 14 LEDs plus I²C:

| Function | GPIO |
|---|---|
| LED 1–14 EN | 2, 4, 12, 13, 16, 17, 18, 19, 23, 25, 26, 27, 32, 33 |
| I²C SDA / SCL | 21 / 22 |
| INA228 / TMP117 ALERT | 34 / 35 (input-only; external pull-ups) |
| Programming | TXD0 (1), RXD0 (3) to the USB-UART bridge; EN and GPIO0 from its DTR/RTS |
| Spare | 5, 14, 15 (buttons or other inputs); 36, 39 (input-only) |

- GPIO2 and GPIO12 are strapping pins that must be **low** at reset. The LED pull-downs keep
  them low, and for GPIO12 (flash voltage: low = 3.3 V) that's required. Check both straps on
  the first board.
- Pick a variant without PSRAM: modules that have it use GPIO16/17.
- GPIO32/33 are free as long as no 32 kHz crystal is fitted.

**Firmware port.** The PWM code is already small (`src/hal/leds.cpp`: one `ledcAttach` and
`ledcWrite` per LED), and the app, effects, web UI and MQTT don't depend on the chip. The work
is a new board definition without the S3's USB-CDC/PSRAM flags, the timer binding above, and
16-bit counts. The firmware uses ~17% of internal RAM today and doesn't need PSRAM.

**Status:** Espressif marked the older ESP32-WROOM-32D/32U NRND. The 32E/32UE replaced them
and DigiKey lists them as active (2026-12). Check the
[longevity page](https://www.espressif.com/en/products/longevity-commitment) before
committing.

**Trade-off.** For exactly 14 LEDs, the ESP32 is simpler and better at the PWM itself: 16-bit
everywhere, one clock, no second chip, and no CLK_OUT question to settle. The S3 hybrid costs
more design effort to sync, but keeps native USB/JTAG, a newer chip, and 10 spare channels.
Section 6 found that nothing improves past 14 *of the candidates simulated*. The high-CRI
white LEDs (Cree XP-G3 5700 K, Luminus SST-20 2700 K) haven't been simulated yet. If they
earned channels, the ESP32 would have no pins left for them.

### 3.5 Alternative: S3 + an RP2040/RP2350 LED co-processor

Keep the S3 (section 3), but replace the PCA9685 with a Raspberry Pi RP2040 or RP2350 that owns
all LED timing. The S3 keeps Wi-Fi, the web UI, MQTT, colour maths and the white table. It
sends the co-processor duties and effect parameters over SPI.

**PWM.** The RP2040 has 8 PWM slices with 2 outputs each: **16 hardware PWM outputs with
16-bit counters**, all on one system clock. At 500 Hz every channel gets full 16-bit
resolution. One register write starts all slices together, so they are phase-aligned by
construction. Each slice double-buffers its compare value and applies it at the end of the
period, so duty changes never glitch. If 16 is ever not enough, the PIO state machines can
generate more PWM on any of the 30 GPIO. The RP2350 is the newer part: its larger package
(RP2350B, 48 GPIO) adds PWM slices. Confirm the slice count and pin mapping in its datasheet
before relying on more than 16.

**What moves to the co-processor:**

- The PWM outputs, 14 used and 2 spare.
- Flicker synthesis: the S3 sends frequency, depth and phase; the co-processor computes the
  sine at ≥ 1 kHz, in lockstep with its own PWM.
- Per-channel duty linearization (section 4.4) and temporal dithering beyond 16 bits for the
  deepest dimming.
- **An independent safety layer:**
  - a watchdog that fades the LEDs to off if the S3 stops talking;
  - an over-temperature cutoff from the TMP117 ALERT, wired to the co-processor;
  - a hard power cap.

  These keep working if the S3 crashes, reboots or is being reflashed.

**Link.** SPI from the S3 (any pins through the GPIO matrix), with the S3 as master. A full
14-channel update is ~28 bytes plus framing, about 25 µs at 10 MHz. With a CRC and a
sequence number, a corrupted or missed frame is detected and dropped. Proposed S3 pins, from
section 3.1's spares, freed by dropping the PCA9685:

| S3 GPIO | Function |
|---|---|
| IO12 / IO13 / IO14 / IO21 | SPI SCK / MOSI / MISO / CS |
| IO39 | co-processor IRQ to the S3 (fault, ready); CLK_OUT is no longer needed |
| IO42 | co-processor RUN (reset), driven by the S3 |
| IO40 / IO41 | SWD clock / data, so the S3 can reflash the co-processor |
| IO47 | co-processor BOOTSEL (optional) |

The S3's 8 LEDC pins (IO4–7, IO15–18) become free, or can stay connected as a fallback path.

**Parts.**

- Bare RP2040: QFN-56, external QSPI flash (≥ 2 MB), 12 MHz crystal and decoupling, about
  15 parts. Its internal regulator supplies the 1.1 V core.
- The RP2354 variants put 2 MB of flash in the package, removing the flash chip.
- A Pico or Pico 2 module needs none of that, but at 51 × 21 mm it is large.

The LED EN lines keep their 100 kΩ pull-downs, so every driver stays off while the
co-processor resets or is unprogrammed.

**Firmware.** A second, small image: C/C++ with the Pico SDK (or Arduino-Pico). It has a
fixed job, and changes rarely once linearization and flicker work. To update it:

- **Normal path:** the S3 holds RUN, writes the image over SWD, then releases RUN. Open-source
  SWD flashers for microcontrollers exist; we'd adapt one. The S3 firmware can then carry the
  co-processor image, so one OTA updates both.
- **Recovery:** an SWD header and a BOOTSEL button.

The S3 side shrinks to one SPI "PWM back end" in place of LEDC + PCA9685.

**Microchip alternatives considered:**

- dsPIC33CK: 16 high-resolution PWM outputs, but aimed at power conversion, with a proprietary
  toolchain.
- SAMD21/51: TCC timers with mixed channel counts and resolutions, awkward for 14 matched
  channels.
- PIC18-Q and AVR-Dx: a few 16-bit PWM channels each, so several chips would be needed.

None offers the RP2040's 16 identical, aligned 16-bit channels at ~$1 with a free, open
toolchain.

**Comparison of the three PWM options:**

| | S3 + PCA9685 (3.2) | ESP32 only (3.4) | S3 + RP2040 (3.5) |
|---|---|---|---|
| Resolution at 500 Hz | 14-bit / 12-bit | 16-bit | 16-bit, more with dithering |
| Sync for flicker | EXTCLK from the S3, unconfirmed | one clock | one clock, flicker computed locally |
| LED channels | 24 | 14 (pin-limited) | 16 hardware, more via PIO |
| Native USB / JTAG | yes | no (UART bridge) | yes |
| Firmware images | 1 | 1 | 2 |
| LEDs safe if the main MCU crashes | outputs hold their last state | no | yes: watchdog, thermal and power limits |
| Extra parts | PCA9685 | USB-UART bridge + auto-reset | RP2040 + flash + crystal (or RP2354) |

**Assessment.** If we accept maintaining a second small firmware, this is the strongest
option. It is the only one with all of: native USB, 16-bit dimming, sync by construction,
room past 14 channels, and LED safety that doesn't depend on the Wi-Fi MCU. The original
ESP32 stays the simplest if 14 channels is final.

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
R<sub>S</sub>). Keep each switching loop small, and keep the inductors away from the antenna
cable. Driver channels 1–8 take EN from LEDC, the rest from the PCA9685 outputs, which have
totem-pole outputs (25 mA sink, 10 mA source at 5 V) and drive EN directly.

### 4.2 Headroom

At 5.0 V in and 667 mA: V<sub>LED,max</sub> ≈ 5.0 − 0.667 × (0.45 + 0.1 + 0.15) ≈ 4.5 V,
using worst-case R<sub>DS(on)</sub>. That's well above the highest Rebel V<sub>f</sub> max
(3.51 V, DS68 Table 3). The 405 nm violet is the tight one: the SST-10-UV's V<sub>f</sub> is
4.0 V max at 500 mA, so a worst-case part at 667 mA may sit near 4.2 V. Check it on the first
build, or run that channel at 500 mA (R<sub>S</sub> 0.2 Ω); its T<sub>j</sub> max is also only
100 °C. A 280 nm UV-C LED (Ben's 5–7.5 V) would
**not** work, so stay with visible LEDs.

### 4.3 Losses and supply sizing

Per IC, with the datasheet's loss formula and typical R<sub>DS(on)</sub>, switching losses
excluded:
P ≈ I²·(V<sub>o</sub>·R<sub>H</sub> + (V<sub>in</sub>−V<sub>o</sub>)·R<sub>L</sub>)/V<sub>in</sub>
≈ 0.16 W at V<sub>o</sub> = 2.2–3.3 V. That's under half the 0.4 W limit, but give each IC a
ground pour with vias.

Each channel at 667 mA, average V<sub>f</sub> ≈ 2.9 V and ~88% efficiency draws about
**2.2 W**. That's 17.6 W (3.5 A at 5 V) for 8 channels and **~31 W (6.2 A) for the
recommended 14**. In practice the whites run several channels well below 100% (section 6), but
saturated colours and the power budget have to cover all of them. Several amps at 5 V is awkward through one connector, so there are two options:

- **A. 5 V adapter** (8 channels: 5 V / 4 A; more channels: 5 V / 6–8 A) on a barrel jack or
  screw terminal. Simple, but a high-current connector and cable.
- **B. USB-C Power Delivery, 20 V** (recommended for 14 channels): a PD sink controller
  negotiates 20 V at up to 3 A (60 W) or 5 A (100 W, needs a 5 A cable), and an on-board
  synchronous buck makes the 5 V LED rail (≥ 8 A). The same USB-C port can carry the S3's USB
  data, so one cable gives power and programming. This takes more parts, but gives a smaller,
  cooler connector, and the LED rail is regulated by us, not the adapter. Parts not chosen yet.

Either way:

- The firmware's total power budget uses the INA228's measurement and dims the whole mix to stay
  inside it, as now.
- Input protection: reverse polarity (A only), a fuse, TVS on the 5 V rail (the PAM2804's
  6.0 V maximum leaves little margin), and bulk capacitance.
- Logic 3.3 V comes from a small buck, ≥ 1 A (the module needs ≥ 0.5 A, plus the PCA9685 and
  sensors). It runs from the main input *or* from USB VBUS through an ideal-diode/OR, so the
  board can be programmed from USB alone. The LED rail is never fed from USB VBUS. The INA228
  sees a missing LED rail and the firmware reports it.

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
  CoolBase. v2 needs our own aluminium MCPCB (JLCPCB makes them) with as many footprints as
  section 6 decides: 14, in four packages (Rebel for 10, LUXEON C 2.0 × 2.0 mm for the 425 nm
  violet and sky blue, Luminus SST-10 3.5 × 3.5 mm for the 405 nm violet, Cree XP-E2
  3.45 × 3.45 mm for far-red). The research behind these checked that each has an electrically
  neutral or isolated thermal pad. Every
  LED's thermal pad must be electrically neutral or tied to ground. MultiSpectLED learned this
  when the Luxeon IR LEDs' pads turned out to be tied to the anode.
- More emitters make a bigger cluster. The current 39 mm 12° diffused optic is sized for 7
  Rebels. **Optics are the next design focus:** how the cluster mixes into the selenite with
  no colour fringes as the LED count grows.
- Temperature: TMP117 on the LED board (section 3.3), with a hardware over-temperature cutoff.
- Each LED channel needs its own anode and cathode wire: 2 per channel (28 for 14) plus 4 for the I²C
  sensor (3.3 V, GND, SDA, SCL; ALERT optional). Use locking connectors (e.g. 2 × 20-pin,
  1.25 mm), or put the drivers on the LED board itself and run only power and I²C. The
  second option is cleaner for 12+ channels, but puts the drivers' heat on the LED heatsink.

## 6. LED selection

### 6.1 How it was chosen

`tools/spectral/select8.py` scored every board of 8 to 15 LEDs drawn from 15 candidates,
16,384 boards in all. The candidates were the 10 Rebel colours of DS68, plus 5 datasheet-backed
parts that fill gaps in the spectrum:

- violets at 405 nm (Luminus SST-10-UV) and 425 nm (LUXEON C);
- a sky blue (LUXEON C blue, 480–485 nm bin);
- a 670 nm deep red (LUXEON C ES);
- a far-red (Cree XP-E2, 730 nm).

There are no narrow-band LEDs at 550–575, 600–610 or 680–690 nm in any family checked. Lime
and PC amber, both phosphor-converted, are the only fill there.

A second search added two **high-CRI phosphor whites** as candidates: Luminus SST-20-WH Gen 2
at 2700 K and 4000 K (CRI > 95, R9 > 50). It then scored every board of 13 to 16 drawn from
the 17 candidates (`out/w13`–`w16`). Their spectra are traced from the datasheet's plot
(`extract_raster_spd.py`). The traced curves give Ra 97/98 and R9 84/96.

Each board was scored on:

- its gamut;
- its brightest white at 2700, 4000 and 6500 K;
- the worst-case TM-30 Rf of fidelity-optimized whites at **≥ 500 lm** (about the most the
  v1 board can make) and **≥ 800 lm**;
- spectral smoothness: the RMS difference from blackbody or daylight, lower is smoother.

The floors are absolute, so boards of different sizes compare fairly
([tools README](../../tools/spectral/README.md#metrics)).

### 6.2 How many LEDs

![LED count](../../tools/spectral/out/x_channel_count.png)

The top row is misleading on its own: at every size *some* board reaches the full 93% gamut,
and some other board reaches 1,100+ lm. The bottom row shows the best single board that does
everything at once: Rf ≥ 98 at 500 lm, at least 800 lm, then the largest gamut.

| LEDs | gamut (visible, u′v′) | brightest white | Rf, whites ≥ 800 lm | smoothness |
|---|---|---|---|---|
| v1 (7) | 77.7% | 503 lm | can't reach 800 lm (Rf 77 at 500 lm) | 0.54 |
| 8 (LEDC only) | 88.0% | 837 lm | 79 | 0.34 |
| 10 | 92.4% | 926 lm | 95 | 0.36 |
| 12 | 93.1% | 928 lm | 95 | 0.30 |
| 14 | 93.1% | 1,312 lm | 98 | 0.22 |
| 15 | 93.1% | 1,312 lm | 98 | 0.22 |
| **14, with a 4000 K white** | **93.1%** | **1,374 lm** | **98.8** | **0.18** |
| 16, with both whites | 93.1% | 1,695 lm | 98.6 | 0.19 |

(Full tables: [`x_channel_count.md`](../../tools/spectral/out/x_channel_count.md) and each
size's `out/xN/report.md`; with the whites, `out/wN/report.md` and
[`out/whites/report.md`](../../tools/spectral/out/whites/report.md).)

- **8 LEDs, the S3 alone, would already beat v1 everywhere**, but each 8-LED board must trade:
  - the widest-gamut 8-LED board (93%) makes only 265 lm of white;
  - the brightest (1,100 lm) covers only 72% of visible chromaticities;
  - the best compromise (88%, 837 lm) renders well at 500 lm but drops to Rf 79 near full
    brightness.
- **10–12 LEDs** reach the full gamut and Rf ≈ 95 at 800 lm.
- **13–14 LEDs** add the brightness: ~1,300 lm while holding Rf 98, and the smoothest spectra.
- **Nothing improves past 14 among the coloured LEDs.** A white is the one 15th or 16th LED
  that still helps: each adds ~200 lm and smoother whites. Rf is unchanged, because it is
  already ~99. A second lime adds lumens but no smoothness. The 670 nm deep red adds
  smoothness but no lumens.
- **A white fits within 14:** it can replace two colours without losing gamut (section 6.3).

That's the case for the PCA9685: it turns an 8-LED lamp that must choose between colour,
fidelity and brightness into one that has all three.

### 6.3 Recommended board: 14 LEDs

The current 7 LEDs, minus amber and the 660 nm deep red, plus 9: PC amber, red-orange, red,
405 and 425 nm violets, sky blue, the 670 nm deep red, far-red and a **4000 K high-CRI
white**. It's the widest-gamut pick of the 14-of-17 search
([report](../../tools/spectral/out/w14/report.md), whites and spectra in
[`w14_best_gamut`](../../tools/spectral/out/w14_best_gamut/report.md)).

| Channel | LED | Part | lm at 700 mA (model) | PWM |
|---|---|---|---|---|
| 1 | lime | LXML-PX02-0000 | 332 | LEDC |
| 2 | white 4000 K, CRI > 95 | SST-20-WH40-A2-B7402 | 243 | LEDC |
| 3 | PC amber | LXM2-PL01-0000 | 198 | LEDC |
| 4 | green | LXML-PM01-0100 | 184 | LEDC |
| 5 | red-orange | LXM5-PH01 | 162 | LEDC |
| 6 | cyan | LXML-PE01-0070 | 137 | LEDC |
| 7 | red | LXM5-PD01 | 115 | LEDC |
| 8 | sky blue | L1C1-BLU1000000000, CAT bin 50 (480–485 nm) | 87 | LEDC |
| 9 | blue | LXML-PB01-0040 | 74 | PCA9685 |
| 10 | royal blue | LXML-PR02-A900 | 30 | PCA9685 |
| 11 | deep red 670 nm | L1C2-DRD1000000000, bin 20 (665–675 nm) | 24 | PCA9685 |
| 12 | violet 425 nm | L1C1-VLT1000000000 | 8 | PCA9685 |
| 13 | violet 405 nm | SST-10-UV-A130-G405-00 | 0.7 | PCA9685 |
| 14 | far-red 730 nm | XPEBFR-L1-0000-00C01 | 0.5 | PCA9685 |

The brightest LEDs get LEDC's 14-bit PWM, because their smallest duty step is the most visible
when dimming. On the dim channels, the PCA9685's 12-bit step is a negligible amount of light.

Simulated performance:

- 93.1% of visible chromaticities and 99.0% of Rec.2020 (u′v′). The white and lime sit inside
  the hull. PC amber covers the corner the 590 nm amber used to hold.
- Fidelity whites at 2700/4000/6500 K: Rf 99–100, Ra 98–100, R9 99–100, 824–876 lm.
- Brightest white: 1,374 lm. The white's flux is its 85 °C minimum bin, against 25 °C typical
  for the Rebels, so this is conservative.
- Smoothness (mean over the three CCTs): 0.18.
- **Bin spread:** across 20 random draws within every coloured LED's wavelength bins (5th–95th
  percentile), gamut stays at 92.0–93.1%, brightest white at 1,330–1,402 lm and Rf at
  97.4–98.5. The result doesn't depend on lucky bins.

**Against the previous 14-LED board** (the current 7 plus PC amber, red-orange, red, violets,
sky blue and far-red; [`x14_balanced`](../../tools/spectral/out/x14_balanced/report.md)):

| | previous 14 | with the white |
|---|---|---|
| gamut | 93.1% | 93.1% |
| brightest white | 1,312 lm (bin spread 1,246–1,340) | 1,374 lm (1,330–1,402) |
| Rf, whites ≥ 800 lm | 98.6 | 98.8 |
| R9 (fidelity whites) | 97 | 99 |
| smoothness | 0.29 | 0.18 |

The new board matches or beats the old one on every measure, with the same channel count, so
the ESP32 option (section 3.4) is still open. It costs two more part families (LUXEON C ES and
Luminus SST-20-WH) on the LED board.

**More channels:** a 16-LED board with both whites (2700 and 4000 K) reaches 1,695 lm with the
same gamut and Rf. The S3 + PCA9685 and co-processor options have room for that; the ESP32
does not.

**A cool white** (Nichia NVSW519A-V1, 5700 K, R9080: Ra 93 typ, R9 ≥ 80; vector spectrum,
traced at Ra 95, R9 99) is the only cool high-CRI part found that has both a published
spectrum and an isolated thermal pad. As the board's single white it is no better than the
4000 K. Each CCT keeps a worst case of ~1,370 lm and Rf ≈ 99. The 5700 K is brighter at
4000/6500 K (1,500/1,479 lm) and a little less smooth. The 4000 K stays the pick. As a 15th
channel the 5700 K adds ~200 lm (worst case 1,574 lm; 6500 K smoothness 0.09). With all three
whites (16 LEDs) the board reaches 1,769 lm worst case and 1,928 lm at 4000 K
([`out/whites/report.md`](../../tools/spectral/out/whites/report.md)).

**Caveat on far-red and violets in whites:** the Rf-optimized whites run far-red at full duty.
It is almost invisible (0.5 lm) and Rf barely notices it. That's ~1.3 W of input power (1.9 V × 0.67 A) for no measurable
benefit, unless we want the far-red for its own sake (see open questions). The firmware's white
table should add a small power penalty so near-invisible channels are only used when they help.

### 6.4 The current 7-LED board

Findings on the v1 board ([full report](../../tools/spectral/out/current7/report.md)):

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

- `kN = 14`; a new pin map and channel map (section 6.3); primaries from the simulator,
  later from spectrometer measurements (../micros/spectrometer).
- S3 option: a PWM HAL with two back ends, LEDC (channels 1–8) and PCA9685 (the rest). The flicker engine
  writes PCA9685 channels once per PWM period, only when they change.
  Configure CLK_OUT on IO39 for the PCA9685 EXTCLK; set the PCA9685 prescaler for ~500 Hz.
- ESP32 option: one LEDC back end, 16-bit, with each speed group bound to one timer
  (section 3.4); a new board definition.
- Co-processor option: an SPI PWM back end on the S3, and a new RP2040/RP2350 firmware
  (PWM, flicker synthesis, linearization, watchdog and thermal cutoff), flashed by the S3
  over SWD (section 3.5).
- Remove the 35% USB cap on this board, since the LEDs can't draw from USB. Keep the per-LED
  thermal ceilings until v2 has been measured.
- INA228 power and TMP117 temperature: a measured power budget and an over-temperature cutoff.
- Regenerate `white_table.h` for the new board (`gen_white_table.py --board ...`), with a
  brightness floor and a small power penalty (section 6.3 caveat). The simulation predicts
  Rf ≈ 99 whites at ~800 lm, against Rf ≈ 94 at ~300 lm on v1.
- Duty linearization per channel (section 4.4).

## 8. Open questions

1. Confirm the 14-LED set (section 6.3). In particular: is far-red wanted for its own sake
   (for example, near-infrared/photobiomodulation or plant experiments)? For colour alone it
   adds nothing visible. Without far-red, the 14th channel could take a second white instead
   (simulated in `out/whites/report.md`: +160–220 lm and smoother whites, for 3.5 points of
   gamut, all of it near-invisible deep red). Past 14, a 5700 K white is the best 15th channel
   (section 6.3).
2. LED PWM: S3 + PCA9685 (3.2), the original ESP32 alone (3.4), or S3 + RP2040/RP2350
   co-processor (3.5)? The co-processor is the strongest if we accept a second firmware.
   With the whites simulated, 14 channels hold the recommended board. The ESP32 option stays
   viable, but has no room for the second white (16 LEDs, ~1,700 lm).
3. Power input: 5 V adapter or USB-C PD 20 V with an on-board 5 V buck (section 4.3)?
4. Drivers on the controller board or on the LED board (section 5)?
5. Drive current: 667 mA (same as v1) or 700 mA? The AlInGaP colours (amber, red) are rated
   700 mA DC, so 667 mA leaves a little margin.
6. Measure the v1 LEDs, and samples of the new ones, with the spectrometer before ordering
   the MCPCB. The simulator takes measured spectra (`from_measured_csv`). The 14-LED result
   is robust to bin spread, but the new parts' spectra are still datasheet models (far-red's
   FWHM is a guess).
7. The 405 nm violet's forward-voltage headroom at 667 mA (section 4.2).

[wroom]: https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf
[pca]: https://www.nxp.com/docs/en/data-sheet/PCA9685.pdf
[ledc32]: https://docs.espressif.com/projects/esp-idf/en/v5.2.4/esp32/api-reference/peripherals/ledc.html
[pam]: https://www.diodes.com/assets/Datasheets/PAM2804.pdf
[ds68]: https://luxeonstar.com/wp-content/uploads/documentation/ds68.pdf
