# Glowstick v2: circuit and PCB plan

**Status:** plan, 2026-12-27. Cooling, enclosure and board split are decided (section 7); the driver
IC waits for the coupon. Only the driver coupon is drawn; nothing is
ordered. It replaces the 5 V
rail and PAM2804 drivers of [hardware.md](hardware.md) §4 and the MCPCB of §5. The LED set and the
Pico 2 W stay as they are. *Est.* marks estimates; other figures come from datasheets, vendor
pages or `tools/spectral`.

## 1. Proposal

- **Drivers:** 16 discrete buck constant-current channels, each running straight from the USB-C
  voltage. No 5 V / 8 A rail.
- **Driver IC:** TI TPS54201 (synchronous) is the front-runner and Diodes AL8861 the alternative.
  A bench coupon decides (section 4).
- **Power:** USB-C PD, 20 V preferred, full output also at 15 V / 3 A.
- **Boards:** two. An LED and driver board on the heatsink under the crystal, and a controller
  board with the USB-C port and the Pico, plugged together as a stack (section 3.4).
- **PCB material:** ordinary 4-layer FR4 with thermal vias, not aluminium.
- **Cooling:** a finned heatsink with a slow fan, in a vented base.

## 2. Power and heat

Modelled at 667 mA and 20 V in. Forward voltages and driver losses are *est.*

| Mix | Light | Input power | Heat left in the base |
|---|---|---|---|
| Fidelity whites (Rf 99) | ~1,200 lm | ~14 W | ~10 W |
| **Brightest whites (sizing case)** | 1,890–1,980 lm | 23–24 W | **~17 W** |
| All 16 LEDs at 100% | not a useful colour | 35 W | 23 W |

With AL8861 drivers, add about 2.4 W to the brightest whites and 3.5 W to all-on.

**Design rule:** run the brightest whites continuously; let the temperature limit dim anything
hotter. Targets: LED board ≤ 60 °C, Pico well under its 70 °C limit, crystal ≤ 40 °C. Gypsum slowly
loses water when warm and dry. No published limit for selenite was found, so 40 °C is cautious.

**LED junctions at a 60 °C heatsink** (*est.*, 10 °C/W board): green, the hottest at 1.9 W, reaches
~100 °C; the 405 nm violet ~75–80 °C against its 100 °C limit. Check each datasheet's thermal
resistance before layout.

**Sink to air is the bottleneck, not the PCB.** For a 25 °C room:

| Cooling | Resistance | Rise at 10 W | Rise at 17 W |
|---|---|---|---|
| 80 × 50 mm pin-fin sink, open air (MechaTronix LPF8050) | 2.4 °C/W | 24 °C | 41 °C |
| Same sink in a vented base, no fan | ~3.1 °C/W *est.* | 31 °C | 53 °C |
| Same sink with a slow 60–80 mm fan | ~1.2 °C/W *est.* | 12 °C | 20 °C |

Without a fan, 60 °C allows about 11 W of heat: the fidelity whites, but not the brightest ones.
The present closed plastic base would be worse than any row here.

**Heatsink to look for:**

- 17 W continuous, 25 W worst case. At most 1.5 °C/W with a slow fan, or ~2.5 °C/W in a no-fan rating.
- 70–90 mm across, 30–50 mm tall; pin fins or side-open fins, with the fan blowing up from below.
- Flat solid base ≥ 5 mm thick with room for tapped M3 holes; no large centre hole.
- For the hat stack: a neck ~45 mm in diameter and 12–15 mm tall, or an aluminium disc bolted on.

## 3. Boards

### 3.1 Why FR4

| | 4-layer FR4 + vias | 1-layer aluminium | 1-layer copper core |
|---|---|---|---|
| Resistance per LED | ~8–10 °C/W (Cree, 1.6 mm); less at 1.0 mm | ~7–10 °C/W *est.* (1 W/mK dielectric) | lowest |
| Rise at the hottest LED (green, 1.9 W) | ~15–19 °C | ~13–19 °C | few °C |
| Can it route 16 bucks? | yes | not sensibly | not sensibly |
| JLCPCB, 5 bare boards | ~$8 | from $4 | from $47 |
| JLCPCB assembly | Economic, ~$10 + $3 per extended part type | Standard, ~$50 + parts | Standard, ~$50 + parts |

- FR4 gives up little against cheap aluminium and carries the LEDs and drivers on one board.
- JLCPCB suspended epoxy-filled via-in-pad on 2- and 4-layer boards on 2026-12-24. Use small open
  vias in and around the pads, with a solder-wicking test on the coupon.

### 3.2 LED and driver board

- Round, ~90 mm. All parts on top; the bottom stays flat against the heatsink through an
  insulating thermal pad.
- LEDs in the central ~36 mm, drivers in the ring around them. Driver area is ~1,300 mm²
  (TPS54201) or ~2,100 mm² (AL8861) *est.*, against ~4,700 mm² available.
- TMP117 beside the LEDs.
- **LED placement is provisional** until the optics are tested. Starting point: rings of 1, 5 and
  10, with similar hues on opposite sides and the hottest LEDs (green, cyan, PC amber) apart.
- **LED assembly:** JLCPCB fits the drivers; the LEDs go on by hand with low-temperature bismuth
  solder on a hotplate. Order a lead-free finish (ENIG): bismuth solder is unreliable on leaded
  finishes.

### 3.3 Controller board

- USB-C, PD controller, fuse, TVS, load switch, INA228 and Pico 2 W, with the antenna at the edge
  and away from the heatsink.

### 3.4 Joining the boards: a "hat" stack

The two boards plug together with pin headers near the perimeter; no cable. The obstacle is the
heatsink, which must touch the back of the LED board:

| | Controller ring above the heatsink (**proposed**) | Controller under the heatsink and fan |
|---|---|---|
| Gap between boards | ~12 mm: ordinary headers | ~65–75 mm: too tall for ordinary headers; needs riser boards or a cable |
| Heat path | through a ~45 mm aluminium neck in the ring's central hole: +1–2 °C at 17 W *est.* | direct |
| Drivers (~5 W in total, all channels on) | overhang the neck; cooled by copper spreading and moving air | pressed onto the heatsink |
| Pico | warmer, close to the heatsink | coolest place |
| USB-C | partway up the side, or on a short lead to the base | at the base |

- **Controller ring:** ~110 mm outside, ~50 mm hole. A Pico (51 × 21 mm) fits lengthwise in the ring.
- **Connectors:** two 2 × 8 headers, 2.54 mm, on opposite sides: 32 pins for 16 PWM, I²C, alert, 3.3 V
  and several each for LED power and ground. Offset one so the boards can't be plugged in backwards.
  Screwed standoffs carry the load, not the headers.
- **LED board:** solder the headers underneath by hand after the LEDs, so the hotplate step has a flat
  bottom.
- **To prove in the mock-up:** the drivers stay cool off the heatsink, the Pico stays below 60 °C, and Wi-Fi works with its antenna just
  outside the edge of an 80 mm heatsink. If either fails, the Pico moves to the base on a cable.

## 4. Drivers

| | TPS54201 | AL8861 | PAM2804 + 5 V rail (old plan) | Mean Well LDD-700H |
|---|---|---|---|---|
| Works from 15–20 V | yes | yes | needs an 8 A buck | yes |
| Type | synchronous, 600 kHz | Schottky, hysteretic | synchronous, 1.5 MHz | module |
| Loss, all channels on (*est.*) | ~4.8 W | ~8.2 W | ~7 W (4 W drivers + 3 W 5 V buck) | not compared |
| Inductor | 22 µH, 6 × 6 mm, 89 mΩ (Sunlord SWPA6045S220MT, $0.09) | 68 µH, 8 × 8 mm, 255 mΩ (SWPA8040S680MT, $0.14) | 4.7 µH | built in |
| IC or module price | $0.26 | $0.24 | not checked | $10.03 |
| 16 channels | ~$10 *est.* | ~$10 *est.* | not costed | $160, ~100 cm², 12 mm tall |

The modules are out on size and cost; one distributor also lists the LDD-700H as discontinued.
Against the old plan, the TPS54201 saves about 2 W and the whole 5 V / 8 A converter.

**What the datasheets don't settle:**

- **TPS54201 loop speed.** TI promises only "relatively linear" dimming below 1 kHz and recommends a
  4 kHz filter on the current feedback. A 1% pulse lasts 20 µs, much faster than that loop. This is the
  main risk to the front-runner.
- **Low duty.** Fidelity whites use channels at 3–7%. Dimmed to 10% brightness, that is 0.3–0.7%,
  below the 1% both parts specify.
- **AL8861 soft-start** is 0.1 ms, but a 1% pulse at 500 Hz lasts only 20 µs. Its datasheet still
  claims better than 1% accuracy there; confirm it.
- **AL8861 at one LED.** It would switch at ~11–24% duty; the datasheet recommends 25–75%. Current
  may shift between 15 V and 20 V, and so would the colour.

**TPS54201 wake-up (datasheet §8.4):** it shuts down only after PWM stays low for 40 ms. Waking takes
~0.3 ms of mode detection plus the 0.6 ms soft-start.
- At 500 Hz, and in 40 Hz flicker (12.5 ms dark), it never shuts down.
- A channel fading up from zero loses about its first PWM cycle.
- Full-depth flicker below ~12 Hz (at 50% on-time) restarts it every cycle: the coupon must show how
  that looks.

**TPS54201 channel:** VIN capacitor, 0.1 µF BOOT capacitor, IC, ~22 µH inductor, output capacitor,
FB filter, LED, 0.15 Ω sense resistor to ground (667 mA).

- **PWM needs a divider.** Above ~2 V its PWM pin switches to analog dimming. 3.9 kΩ over 3.3 kΩ
  gives 1.5 V from the Pico's 3.3 V.
- The divider also holds the LED off during reset, and its 7.2 kΩ total meets the RP2350-E9 limit
  of 8.2 kΩ.

## 5. USB-C input

- **HUSB238 (002DD version)**, $0.35–0.59. It asks for 20 V, then steps down by itself, and the
  Pico can read what it got.
- **Set VSET for 20 V and ISET to 3 A (22.6 kΩ).** Left open, ISET means 3.25 A, and a 3 A charger
  would be rejected at every voltage above 5 V.

| Charger offers | Power | Lamp behaviour |
|---|---|---|
| 20 V / 3 A (60 W and up) | 60 W | full output |
| 15 V / 3 A (every compliant 45 W) | 45 W | full output; 35–37 W needed |
| 12 V / 3 A (optional, many lack it) | 36 W | capped at ~30 W |
| 9 V / 3 A | 27 W | capped at ~22 W |
| 5 V only | ≤ 15 W | LEDs off, web page says why |

**12 V falls short of the "full power from 12–20 V" goal.** USB-C allows 3 A there, and all 16 LEDs need
35–37 W plus the Pico and fan. The brightest whites (~24 W) still fit.

- **Load switch** between USB-C and the LED supply. At most 10 µF ahead of it, bulk capacitance
  behind it. It closes only when the firmware enables it and the TMP117 has not tripped, so
  over-temperature cuts the LEDs without firmware.
- **Pico and fan supply:** a small 5 V / 1 A buck ahead of the load switch. It feeds VSYS through a
  Schottky diode, so the Pico's own USB can't back-feed it, and a 5 V fan. From a 5 V charger it
  passes a little under 5 V, enough for the Pico.
- **Fan control** on GPIO 19 or 22. Both share hardware PWM channels with LEDs, so generate the fan
  PWM with PIO.
- **INA228** moves from the 5 V rail to the USB-C supply. The firmware caps power from the contract
  and the measurement.

## 6. Order of work

1. **Driver coupon** (small 2-layer board): two channels each of TPS54201 and AL8861, plus one LED
   footprint with the via pattern. Schematic and
   100 × 66 mm layout done, not ordered: [schematic](../../hardware/driver-coupon/driver-coupon.pdf),
   [rendering](../../hardware/driver-coupon/driver-coupon.png). Drive it from the Pico already on the bench. Measure:
   - light against duty, 0.1–100%, at 9, 15 and 20 V, on a red (2.1 V) and a violet (3.4 V) LED;
   - current shift between 15 V and 20 V: accept ≤ 2%;
   - driver temperature, inductor noise at 500 Hz, and flicker at 40 Hz;
   - LED pad temperature above the heatsink (one package only; step 2 covers the packed cluster).
2. **Thermal and optics mock-up:** a 17 W heater on the chosen sink in a printed vented base, and
   the crystal over a trial LED cluster to check mixing, gap and diffuser.
3. **Schematics** in KiCad (installed here), then the two layouts.
4. **Order 5 of each board, assemble 2.** Bring up on a bench supply at 15 V before USB-C.
5. **Firmware:** 16 channels, contract-based power cap, INA228, TMP117, duty linearization table.
6. **New enclosure** in CNC-routed hardwood, similar in form to v1. Wood insulates, so all the heat
   leaves by air: 17 W at a 10 °C air rise needs ~5 m³/h, or ~30 cm² each of intake and outlet at
   0.5 m/s. Mount the heatsink on standoffs, not on the wood.
7. **Renderings** of the boards (KiCad) and of the whole lamp once the layouts and heatsink exist.

**Rough prototype cost** *est.*: coupon ~$40 assembled; LED/driver and controller boards ~$60–100
each for two assembled, plus LEDs, heatsink (~$25) and fan (~$15).

### LED supply problems to settle before layout

Checked 2026-12-27, single-unit distributor listings:

- **PC amber LXM2-PL01-0000** is marked obsolete at DigiKey (4,756 left). Buy early or replace it.
- **Deep red 670 nm L1C2-DRD** was found only with a 1,000-piece minimum. The L1C1-DRD ($3.68) is
  stocked, but its wavelength bin and package need checking.
- **Blue LXML-PB01-0040** is out of stock at DigiKey until February 2027.
- **The two SST-20 whites** were not found in the exact bins modelled; similar ones cost ~$2.

A new round of LED selection will settle these, and may change the packages. Any substitute needs a
rerun of `tools/spectral`. The driver coupon doesn't depend on it.

## 7. Decisions

Decided 2026-12-27:

1. **Cooling: fan**, running only when needed.
2. **Enclosure:** redesigned in CNC-routed hardwood, in a similar form factor, well ventilated around
   the heatsink. It may be larger than v1.
3. **Two boards:** LEDs and drivers above, Pico and USB-C on the other. Joined as a hat stack if the
   mock-up supports it (section 3.4).
4. **LEDs are fitted by hand.** For reference, LEDs plus hotplate and paste come to $217–281 for two
   boards, against $211–306 for JLCPCB fitting them (*est.*).
