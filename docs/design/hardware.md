# Glowstick v2: hardware

**Status:** design, 2026-12-15. Nothing is built yet. The LED set and its simulated light are in
[light-quality.md](light-quality.md). The other architectures we considered (ESP32-S3 +
PCA9685, the original ESP32, S3 + RP2040 co-processor) are in the
[archive](archive/controller-v2-options-2026-12-15.md#3-microcontroller-esp32-s3-wroom-1u-n16r2).

## 1. Summary

- **Microcontroller:** a [Raspberry Pi Pico 2 W][p2w] module (RP2350A + CYW43439 Wi-Fi/BLE),
  soldered onto our own board. One chip drives all 16 LEDs with **16-bit, phase-aligned
  hardware PWM**, with no PWM expander and no co-processor.
- **LEDs: 16** ([light-quality.md](light-quality.md)), one PWM channel each, which is every PWM
  channel the module has. Whether one of them is far-red is still open; either board uses 16.
- **LED drivers:** one [PAM2804][pam] synchronous buck constant-current driver per LED, as in Ben
  Krasnow's [MultiSpectLED](https://github.com/benkrasnow/MultiSpectLED), at 667 mA.
- **Sensing:** an INA228 power monitor on the LED rail and a TMP117 on the LED board, on I²C. The
  firmware limits power and temperature from measurements. The TMP117 also cuts the LED rail in
  hardware.
- **Power:** ~35 W at full output. The LEDs run only from the DC input, never from USB.
- **Firmware:** `src/core` (colour, effects, flicker, sun, Home Assistant payloads) carries over.
  The network layer, settings, LED HAL and render task are ported from Arduino-ESP32 to
  arduino-pico (section 6).

What v2 fixes, from the v1 [measurements](../../README.md#measurements):

| v1 problem | Effect | v2 fix |
|---|---|---|
| Linear current sinks drop (V<sub>supply</sub> − V<sub>f</sub>) × I in a MOSFET and a 0.75 Ω resistor | A red or amber channel wastes ~1.9 W of its 3.35 W (~42% efficient). The MOSFETs reach 62–65 °C at 50% duty, so amber and deep red are capped at 75% and lime at 90% | Buck drivers at 85–93% efficiency, ~0.16 W per IC (section 4.3) |
| No pull-downs on the gate drive | LEDs flash while the MCU resets or is unplugged | A pull-down on every EN pin, and the RP2350 resets with its pads pulled down |
| 7 PWM channels | A gap between amber (590 nm) and deep red (660 nm), poor red rendering, spiky whites | 16 channels, 16-bit |
| MCU on headers, TO-220 parts, through-hole | Big board, hand assembly | One SMT board, assembled by JLCPCB/PCBWay |

## 2. Microcontroller: Raspberry Pi Pico 2 W

From the [Pico 2 W datasheet][p2w] and the [RP2350 datasheet][rp2350]:

- RP2350A: two Cortex-M33 cores at 150 MHz, 520 KB SRAM; 4 MB QSPI flash on the module.
- CYW43439 radio: 2.4 GHz 802.11n, WPA3, Bluetooth 5.2. On-module antenna only.
- 51 × 21 × 1 mm, castellated edges: reflow-soldered as an SMT module.
- VSYS input 1.8–5.5 V through an on-module buck-boost; up to ~300 mA from its 3V3 pin for
  external loads.
- **−20 to +70 °C**, including self-heating (datasheet §2.3; the product brief says 85 °C, so
  design to 70).
- $7; in production until at least January 2040. The product brief claims modular radio
  certification. Check the regional grant conditions on Raspberry Pi's product information
  portal before layout.

**Why this part.** It is the simplest hardware that gives every LED the best PWM:

- 16 identical 16-bit channels on one clock, started in phase by one register write.
- No PCA9685, no co-processor and second firmware, no clock sync between chips, no USB-UART
  bridge.
- Two cores: one for the LEDs, one for the network.

**What it costs**, against the alternatives in the archive:

- **70 °C**, against 85 °C for the ESP32 modules. The controller board must stay away from LED
  and driver heat (section 5).
- **On-module antenna** with a 14 × 9 mm keepout. It must sit at a board edge with no metal
  nearby. The printed-plastic enclosure is fine; keep the antenna end away from the heatsink.
- **16 channels and no more**, none spare. PIO could add PWM later, but would need the I²C pins.
  The RP2350B with Raspberry Pi's [RM2][rm2] radio module gets 24 channels, at the cost of
  laying out the RP2350 ourselves.
- **A firmware port** of the network half (section 6).
- **No independent safety MCU.** The safety layer runs on the same chip (section 3.3).

### 2.1 PWM

RP2350 datasheet §12.5:

- The RP2350 has 12 PWM slices with two outputs (A/B) each. On the QFN-60 RP2350A only slices
  0–7 reach pins: GPIO0–15 are slices 0A/0B to 7A/7B, and GPIO16–29 repeat them. That's
  **16 independent outputs**.
- Each slice has a 16-bit counter and an 8.4 fractional clock divider. A fractional divider
  jitters the PWM clock, so use an integer one: at 150 MHz, divide by 5 with TOP = 59,999 for
  exactly **500 Hz at 60,000 steps** (15.9 bits), or by 4 with TOP = 65,535 for ~572 Hz at a
  full 16 bits. 500 Hz is the PAM2804's recommended dimming frequency.
- One write to the EN register enables all slices at once (the SDK wraps it as
  `pwm_set_mask_enabled`; confirm in the spike). From then on they count in lockstep from one
  clock, so all 16 channels flicker in phase.
- Compare and TOP values are double-buffered and applied at the counter wrap, so duty changes
  never produce partial pulses.
- The radio uses GPIO23, 24, 25 and 29, which are channels 3B, 4A, 4B and 6B. GPIO7, 8, 9 and 13
  reach the same channels, so all 16 LEDs go on GPIO0–15.

### 2.2 Pin map

| GPIO | Function | Notes |
|---|---|---|
| 0–15 | LED 1–16 EN | GPIO *n* = slice ⌊*n*/2⌋, channel A (even) or B (odd). Series 100 Ω, pull-down to GND |
| 20 / 21 | I²C0 SDA / SCL | INA228, TMP117; 2.2 kΩ pull-ups |
| 16 | INA228 ALERT | over-power or under-voltage interrupt |
| 17 | TMP117 ALERT | also gates the LED rail enable in hardware |
| 18 | LED rail enable | firmware enable, ANDed with the TMP117 ALERT |
| 19, 22 | spare | e.g. a button or encoder |
| 26–28 | spare, ADC0–2 | e.g. an ambient light sensor |
| 23–25, 29 | radio, on the module | not available |
| micro-USB (on the module) | programming (UF2/picotool), serial console | |
| SWD pads | debug | |

**EN pull-downs and erratum RP2350-E9.** On the A2 stepping, a GPIO pad with its input enabled
leaks ~120 µA when it sits between V<sub>IL</sub> and V<sub>IH</sub>, and holds itself near 2.2 V
against weak pulls. The A4 stepping fixes this. The datasheet's workaround for A2 is a pull of
8.2 kΩ or less. Use **4.7 kΩ** EN pull-downs (0.7 mA per high pin at 3.3 V, 11 mA for all 16):
they hold the drivers off whatever the stepping. At reset the RP2350's pads come up isolated
with their internal pull-downs enabled (PADS_BANK0 ISO = 1, PDE = 1), so the drivers stay off
through boot, reflashing and watchdog resets.

## 3. Sensing and safety

### 3.1 Sensors on I²C

- **INA228** (or similar) shunt monitor on the LED 5 V rail: voltage, current and power. The
  power budget uses measured watts, not a model based on duty, and can see a sagging supply.
- **TMP117** (or similar) on the LED board, beside the LEDs. Its ALERT pin gates the LED rail
  enable, so an over-temperature cuts the LEDs even if the firmware hangs.

### 3.2 Real-time split

- **Core 1** runs only the LED path: effect rendering at 100 Hz, the 1 ms flicker tick, limits,
  and the PWM writes.
- **Core 0** runs Wi-Fi, the web server, MQTT and OTA. A network stall can't delay the LEDs.

**Flicker during flash writes.** Writing flash (a settings save, OTA) pauses the other core. A
save would freeze the flicker tick for the length of a sector erase. To keep flicker running,
take it off the CPU (proposed, to prove in the spike): DMA paced by the PWM wrap writes compare
values from a precomputed table in SRAM, so the waveform keeps playing through a flash write.
It needs a DMA channel per slice (8 of the RP2350's 16), or one channel writing all 8 slices'
compare registers through a control-block chain. Simpler fallback: defer saves while flicker is
on.

### 3.3 Safety without a second MCU

- The hardware watchdog resets the chip, and reset turns every LED off (pull-downs).
- The TMP117 ALERT cuts the LED rail in hardware, without firmware.
- The INA228 ALERT interrupts on over-power, and the firmware dims the mix.
- What we give up, against a separate co-processor: a fault that hangs core 1 without
  tripping the watchdog would leave the LEDs at their last duties, under the hardware thermal
  cutoff.

## 4. LED drivers: PAM2804 buck, one per LED

From the [PAM2804 datasheet][pam] (Diodes DS36403 rev 3-2):

| Parameter | Value |
|---|---|
| Input voltage | 2.5–6.0 V |
| Output current | up to 1 A; I<sub>LED</sub> = 0.1 V / R<sub>S</sub> (V<sub>FB</sub> 0.095–0.105 V) |
| Switching | 1.5 MHz (1.2–1.8), synchronous, R<sub>DS(on)</sub> 0.30 Ω (P) / 0.35 Ω (N) typ |
| Efficiency | up to 93% |
| EN | > 1.5 V on, < 0.3 V off, leakage ±0.01 µA (**no internal pull-down**). The RP2350's 3.3 V GPIO drive it directly |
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
| R<sub>EN</sub> pull-down | **4.7 kΩ** to GND at each EN | holds the driver off while the MCU resets or is unprogrammed (section 2.2, erratum E9) |
| Series R on EN | 100 Ω | damps ringing on the PWM line |

Layout: the datasheet's checklist applies (short, wide VIN/SW/GND; FB taken straight from
R<sub>S</sub>). Keep each switching loop small, and keep the inductors away from the Pico's
antenna.

### 4.2 Headroom

At 5.0 V in and 667 mA: V<sub>LED,max</sub> ≈ 5.0 − 0.667 × (0.45 + 0.1 + 0.15) ≈ 4.5 V, using
worst-case R<sub>DS(on)</sub>. That's well above the highest Rebel V<sub>f</sub> max (3.51 V, DS68
Table 3). The 405 nm violet is the tight one: the SST-10-UV's V<sub>f</sub> is 4.0 V max at
500 mA, so a worst-case part at 667 mA may sit near 4.2 V. Check it on the first build, or run
that channel at 500 mA (R<sub>S</sub> 0.2 Ω); its T<sub>j</sub> max is also only 100 °C.

### 4.3 Losses and supply sizing

Per IC, with the datasheet's loss formula and typical R<sub>DS(on)</sub>, switching losses
excluded: P ≈ I²·(V<sub>o</sub>·R<sub>H</sub> + (V<sub>in</sub>−V<sub>o</sub>)·R<sub>L</sub>)/V<sub>in</sub>
≈ 0.16 W at V<sub>o</sub> = 2.2–3.3 V. That's under half the 0.4 W limit, but give each IC a
ground pour with vias.

Each channel at 667 mA, average V<sub>f</sub> ≈ 2.9 V and ~88% efficiency draws about **2.2 W**:
**~35 W (7.0 A at 5 V) for all 16**. The whites run several channels well below 100%, but
saturated colours and the power budget have to cover all of them. Seven amps at 5 V is
awkward through one connector, so the recommended input is:

- **USB-C Power Delivery at 20 V:** a PD sink controller negotiates 20 V at up to 3 A (60 W),
  and an on-board synchronous buck makes the 5 V LED rail (≥ 8 A). It gives a small connector
  and a cool cable, and the LED rail is regulated by us, not the adapter. Parts not chosen yet.
- The alternative is a 5 V / 8 A adapter on a barrel jack or screw terminal: simpler, but a
  high-current connector and cable.

Either way:

- The firmware's power budget uses the INA228's measurement and dims the whole mix to stay
  inside it.
- Input protection: a fuse, TVS on the 5 V rail (the PAM2804's 6.0 V maximum leaves little
  margin), and bulk capacitance.
- **Logic power:** the Pico takes VSYS from the 5 V rail through a Schottky diode, ORed with the
  module's own micro-USB VBUS path, so the board can be programmed from USB alone. The LED rail
  is never fed from USB. The INA228 sees a missing LED rail and the firmware reports it.

### 4.4 Dimming caveat

The PAM2804 soft-starts each time EN goes high ("Start up with Enable" plot, datasheet p.5).
Short PWM pulses are lost or rounded, so light output at low duty won't track the duty. The
datasheet curve only shows I<sub>LED</sub> vs duty at 500 Hz, and the text gives no start-up
time. **Before layout is frozen:** build one channel and measure light vs duty with a
photodiode from 0.1% to 100%. The firmware then applies a per-channel linearization table and a
minimum duty. 40 Hz flicker needs the same measurement.

## 5. LED module and thermal

- **Our own aluminium MCPCB** (JLCPCB makes them) with 16 footprints in six package families:
  Rebel for 9 LEDs; LUXEON C (2.0 × 2.0 mm) for the 425 nm violet and sky blue; LUXEON C ES for
  the 670 nm deep red; Luminus SST-10 (3.5 × 3.5 mm) for the 405 nm violet; Luminus SST-20 for
  the 2700 and 4000 K whites; Nichia 519A for the 5700 K white. (Board B, with far-red, swaps
  the LUXEON C ES deep red and the 2700 K white for a Rebel 660 nm deep red and a Cree XP-E2
  far-red, 3.45 × 3.45 mm.) Every thermal pad is electrically
  neutral or isolated. MultiSpectLED learned this the hard way when the Luxeon IR LEDs' pads
  turned out to be tied to the anode.
- **Drivers on the LED board** (recommended). Only the 5 V rail, ground, I²C and the 16 EN lines
  run to the controller, and the controller board, with the 70 °C Pico, stays cool in the
  base. The drivers' ~2.6 W goes into the LED heatsink. (Drivers on the controller board would
  need 32 LED wires and put that heat next to the Pico.)
- **Optics are the next design focus:** the current 39 mm 12° diffused optic is sized for 7
  Rebels. How does a 16-emitter cluster mix into the selenite without colour fringes?
- TMP117 on the LED board, with the hardware over-temperature cutoff (section 3.1).

## 6. Firmware port

`src/core` (≈ 1,900 lines: colour mixing, effects, flicker, sun and sky, Home Assistant
payloads) is portable, and its native tests carry over unchanged. Everything ESP-specific is in
`src/net`, `src/app`, `src/hal` and `platformio.ini`:

| Today (ESP32-S3, Arduino-ESP32) | Pico 2 W (arduino-pico) |
|---|---|
| `ledcAttach` / `ledcWrite` (`hal/leds.cpp`) | RP2350 PWM: 8 slices, one integer divider, all enabled together |
| `xTaskCreatePinnedToCore` (render task, MQTT worker) | `setup1()`/`loop1()` on core 1, or FreeRTOS SMP |
| `esp_random` | the core's hardware RNG call (`rp2040.hwrand32()`; confirm in the spike) |
| `Preferences` (NVS) | LittleFS file or EEPROM emulation |
| `esp_mqtt_client` (ESP-IDF) | an Arduino MQTT client, e.g. PubSubClient (`net/mqtt_ha.cpp` is a rewrite) |
| tzapu WiFiManager | our own setup page in AP mode (the core has no combined STA + AP mode) |
| `ESPmDNS` | LEAmDNS |
| `Update` + `esp_ota_ops` (HTTP OTA) | `Updater` / HTTPUpdateServer: the image is staged in LittleFS, so size the filesystem for it |
| `espota` upload | ArduinoOTA |
| ESPAsyncWebServer | lists RP2040/RP2350 as supported, **not yet verified on the Pico 2 W**; fallback is the synchronous WebServer |
| `board_build.embed_txtfiles` (web page) | a generated header, or the page in LittleFS |
| pioarduino platform | [maxgerhardt/platform-raspberrypi](https://github.com/maxgerhardt/platform-raspberrypi) |

About half of the 3,300-line firmware is rewritten: all of `net/` (Wi-Fi, web, MQTT, OTA),
settings, the render task and the LED HAL.

Also:

- `kN = 16`; the channel map of [light-quality.md](light-quality.md#2-the-board).
- Remove the 35% USB duty cap: the LEDs can't draw from USB on this board.
- Measured power budget (INA228) and over-temperature cutoff (TMP117).
- A white table for the 16-LED board (`gen_white_table.py`), with a small power penalty for
  near-invisible channels.
- Per-channel duty linearization (section 4.4).

**Spike first.** Before committing to layout, check on a $7 Pico 2 W:

1. ESPAsyncWebServer, MQTT and 16-channel PWM with 1 ms flicker, running together on two cores;
2. a settings save during flicker (section 3.2);
3. OTA with the web page and an image in LittleFS.

## 7. Open questions

1. **Power input:** USB-C PD at 20 V with an on-board 5 V buck (recommended), or a 5 V / 8 A
   adapter?
2. **Far-red** (board A or B, [light-quality.md §2.2](light-quality.md#22-far-red-open-decision)).
   Either way 16 channels; 15 would leave one spare (A: 1,793 lm without the 2700 K white).
3. **Drive current:** 667 mA (same as v1) or 700 mA? The AlInGaP colours (amber, red) are rated
   700 mA DC, so 667 mA leaves a little margin.
4. The 405 nm violet's forward-voltage headroom at 667 mA (section 4.2).
5. Thermal: confirm that the controller board stays well under 70 °C in the base with the LEDs
   at full power.
6. Measure the LEDs with the spectrometer before ordering the MCPCB.

[p2w]: https://datasheets.raspberrypi.com/picow/pico-2-w-datasheet.pdf
[rp2350]: https://datasheets.raspberrypi.com/rp2350/rp2350-datasheet.pdf
[rm2]: https://datasheets.raspberrypi.com/rm2/rm2-datasheet.pdf
[pam]: https://www.diodes.com/assets/Datasheets/PAM2804.pdf
