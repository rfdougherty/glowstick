# glowstick

A 7-channel light-art lamp: seven narrow-band power LEDs (royal blue to deep red) under a selenite crystal, driven by an ESP32-S3 and integrated with Home Assistant. It mixes any colour from its seven primaries, with a gamut far wider than an RGB lamp's (deep red, cyan and royal blue all lie well outside sRGB), and plays generative effects: a **sun simulator** that follows the real sun for your latitude and longitude, with a different random sunrise and sunset every day (including San Francisco fog), plus **fire**, candle, aurora, storm and more.

This work was inspired by a [project](https://github.com/rfdougherty/ledFlicker) that I built many years ago to do visual experiments in an MRI scanner. Some [old python code from that work](https://github.com/vistalab/vistadisp/tree/master/ledFlicker/python) might be useful. E.g., here's [code](https://github.com/vistalab/vistadisp/blob/master/ledFlicker/python/ledFlickComputeXform.py) to compute human cone LMS stimulation from LED color power spectra.

<p align="center">
  <img src="enclosure/glowstick.png" height="500" alt="Glowstick">
</p>

## Hardware

The LED drivers use a simple [constant-current driver](https://www.instructables.com/Power-LED-s---simplest-light-with-constant-current/) with the LED current determined by a current-sense resistor Rcs. The LED current is approximately equal to 0.5 / Rcs and the power dissipated by the resistor is approximately 0.25 / Rcs. In the schematic here, I set Rcs to 0.75Ω to achieve an LED current of about 0.67A, safely under the 700mA rating for the [Luxeon Rebel LEDs](https://luxeonstar.com/wp-content/uploads/documentation/ds68.pdf) that I used. With this value, Rcs will dissipate up to 333mW, so be sure to use at least a 1/2W resistor. The MOSFETs will also dissipate some power, with the amount a function of the LED power and the voltage difference between the source supply and the LED forward voltage. E.g., if the LEDs are drawing 700mA at a Vf of 3V using a 5V supply, the MOSFETs will dissipate about 2*0.7=1.4W. At these levels, the MOSFETs will get quite hot and should be attached to a small heatsink. While not nearly as efficient as a buck driver, this driver circuit is simple, reliable, and cheap.

Note that to consistently drive the LEDs at or near 700mA you will also need adequate thermal management for the LED module. From the LuxeonStar site:
> A suitable finned heatsink or other cooling method must always be used with the SP-02 LED module to ensure that the junction temperature of the LEDs is kept well below the maximum rating specified in the Lumileds datasheet. The size of the heatsink will depend on the ambient temperature and the current used to power the LEDs. Bench testing that we have conducted with SP-02 modules powered at 700mA in an open-air environment and an ambient temperature of 25°C has indicated that a heat sink with a thermal rating of 9 C°/W or lower should be adequate.

The schematic and layout was designed in [EasyEDA](https://easyeda.com/) and the [EasyEDA json files](hardware/) are included. After getting the board made and testing it, I realized that I forgot to add pull-down resistors to keep the LEDs off when the microcontroller is not connected or is rebooting. For my build, I squeezed 10kΩ resistors in with the 1kΩ resistor leads and the ground end of the 0.75Ω resistor leads. But it would be best to update the schematic to include these pull-downs.

<div style="display: flex; gap: 20px;">
    <img src="hardware/glowstick_schematic.svg" width="500" alt="Schematic">
    <img src="hardware/glowstick_layout.svg" width="500" alt="Layout">
</div>

The circuit includes a voltage regulator so a microcontroller can be powered by the LED supply. If you use a 5V supply and your microcontroller has a 5V input, then you can omit the voltage regulator and just add a bypass wire. Or, you could populate it with a 3.3V regulator if your input supply is less than 5V but greater than 3.3V. Also, as noted above, the power dissipation of the MOSFETs is affected by the voltage difference between the source supply and the LED forward voltage. So you could make it more efficient by using a supply that is closer to the maximum LED forward voltage. Just be sure to account for the 0.5V dropout in the circuit. E.g., if you are using LEDs with a Vf of no more than 3.2V, then you could use a 3.7V supply to get the best efficiency.

I used a [Wemos S3 Mini](https://www.wemos.cc/en/latest/s3/s3_mini.html) for the microcontroller.

### Next: controller v2

A [design proposal](docs/design/controller-v2.md) for the next board aims for the best full-spectrum, widest-gamut lamp we can build. It puts an [ESP32-S3-WROOM-1U](https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf) module on our own board, replaces the linear drivers with PAM2804 buck LED drivers (one per LED, as in [MultiSpectLED](https://github.com/benkrasnow/MultiSpectLED)), and goes beyond 8 LEDs: 8 channels on the S3's 14-bit LEDC plus 6 more on a [PCA9685](https://www.nxp.com/docs/en/data-sheet/PCA9685.pdf) clocked from the S3. I²C sensors measure LED power and temperature. Simulation recommends 14 LEDs (the current 7 plus PC amber, red-orange, red, two violets, sky blue and far-red): about 93% of visible chromaticities against 78% now, TM-30 Rf ≈ 98–99 whites, and up to ~1,300 lm. An alternative under consideration uses the original ESP32 (WROOM-32UE), whose 16 LEDC channels drive all 14 LEDs on-chip at 16-bit with no PWM expander. A third keeps the S3 and gives the LEDs an RP2040/RP2350 co-processor: 16-bit PWM aligned by design, plus a watchdog and thermal cutoff that work even if the S3 crashes.

### Spectral simulation

[tools/spectral](tools/spectral/) models each LED's whole spectrum, not just its wavelength: it uses the peak or dominant wavelength and FWHM from the [LUXEON Rebel datasheet (DS68)](https://luxeonstar.com/wp-content/uploads/documentation/ds68.pdf), the curves published in that datasheet for the phosphor-converted LEDs, and other makers' datasheets for the violets, sky blue, 670 nm deep red and far-red. From those it computes a board's colour gamut (CIE 1931 xy and 1976 u′v′ diagrams) and the colour rendering (TM-30 Rf/Rg, CIE Ra, R9) of its best white mixes, and it searches LED combinations for the v2 board (every board of 8–15 LEDs from 15 candidates). It also simulates what the current firmware mixes.

## Firmware

The firmware (v0.2) is built with [PlatformIO](https://platformio.org/) on Arduino-ESP32 3.x (pioarduino), using the same patterns as the [thermosmart](../thermosmart) project: pure, unit-tested logic in `src/core/`, a Wi-Fi setup portal, a local web page and JSON API, and Home Assistant over MQTT discovery. The v0.1 Arduino sketch is kept in [archive/firmware-v0.1/](archive/firmware-v0.1/).

```bash
pio test -e native                 # unit tests on your computer (colour, solar, effects, flicker, HA)
pio run -t upload                  # flash the USB bench build (every LED capped at 35% duty)
pio run -e lamp -t upload          # full-power build, for the lamp on its own 5 V supply
pio run -e lamp_ota -t upload      # same, over Wi-Fi (glowstick.local)
pio device monitor                 # serial console: type "help"
```

**Power safety.** The default `usb` build caps every LED's duty at 35% inside the LED driver, so nothing (effects, API, Home Assistant, saved state) can draw too much current through a USB port. In that build, 100% brightness means 35% duty. Only flash the `lamp` build when the lamp is on its own 5 V supply. Both builds also apply the thermal limits from the measurements below (amber and deep red at most 75%, lime 90%) and a total power budget, and they reduce power by dimming the whole mix, so the colour never shifts.

**First boot.** If the lamp has no saved Wi-Fi network, it opens a **Glowstick-Setup** network; join it and pick your network. Then browse to `http://glowstick.local`.

### Effects

| Effect | What it does |
|---|---|
| Solid | One colour: Home Assistant's colour wheel (100% saturation = the LEDs' full gamut) or white from 1800 to 6500 K |
| **Sun** | Follows the real sun at your location (set latitude/longitude in Settings). Deep blue astronomical twilight, a violet blue hour, rose or crimson afterglow, golden hour, then warm-to-neutral daylight. Every sunrise and sunset is drawn at random but is stable for that day: usually moderate, about one in six spectacular, in a rose/magenta or a fire flavour. Fog (the marine layer, likeliest in summer) mutes and greys it. Slow noise drifts through it like passing cloud. Optional night light (moonlight). |
| Sunrise / Sunset | A sunrise (wake-up light) or sunset (wind-down) played over *Ramp* minutes. Sunset turns the light off at the end. |
| **Fire** | Three Fire2012-style flames (random cooling and sparks). Deep red is the ember bed, amber the flames, lime the hottest tips; each colour follows a different flame, so the light moves inside the crystal. |
| Candle | One gentle 1800–2100 K flame with the occasional draught |
| Breathe | Slow breathing of the chosen colour |
| Spectrum | Walks the hue all the way around the LEDs' gamut |
| Aurora | Folding green curtains over a deep blue sky, cyan glints, the occasional red upper fringe |
| Ocean | Light through moving water |
| Storm | Brooding blue-grey cloud and bursts of lightning |
| Prism | Every LED twinkles on its own, so pure spectral colours bloom and fade |

*Speed* and *Intensity* (0–100) shape each effect. The web page's Sun card shows today's simulated sky as a strip, with sunrise, sunset and the outlook ("spectacular rose", "foggy", …), and can play a sunrise, a sunset or a whole day as a fast preview.

### Flicker

A sinusoidal flicker can be laid over any effect, or over direct LED control, for flicker-light experiments such as 40 Hz. The web page's Flicker card sets the frequency (0.5–60 Hz) and the amplitude, which is Michelson contrast. Peaks stay at the effect's level and troughs fall to (1−m)/(1+m) of it, so the average light falls to 1/(1+m): half at 100% contrast. Because the gain never exceeds 1, flicker can't break the power limits or the USB cap. While flicker is on, the engine rewrites the duty every 1 ms. The PWM runs at 500 Hz, so the sine is a staircase of 2 ms steps, which is why the top frequency is 60 Hz. The waveform is a sine in PWM duty; it hasn't been checked with a photodiode, and at low brightness the driver rounds off short pulses. Flicker is always off after a reboot. Flicker at about 3–30 Hz can trigger seizures in people with photosensitive epilepsy.

### How colour works

Each LED's CIE 1931 chromaticity and relative luminous output are in [src/core/color.cpp](src/core/color.cpp). A target colour is treated as a hue angle and saturation around D65: the ray from white through the target meets the gamut polygon between two adjacent LEDs, and the target is mixed exactly from that edge colour and a broad-spectrum white made from all seven LEDs. The mixing is linear in X+Y+Z, so there's no iteration and the result is exact.

The whites are chosen for colour rendering, not just colour. A mix of narrow-band LEDs can hit a white chromaticity in many ways, and most of them render colours badly. [src/core/white_table.h](src/core/white_table.h) is generated by [tools/spectral/gen_white_table.py](tools/spectral/gen_white_table.py) from modelled LED spectra. It holds the LED primaries and, for 1500–10000 K, the mix that maximizes TM-30 colour fidelity while landing exactly on the Planckian locus. Colour temperature interpolates between those mixes, and the D65 one is the white that hue/saturation colours are mixed with. In simulation that is Rf 92–94 (Ra ~95) at every colour temperature, where the previous geometric white rendered at Ra ~50 with a slight magenta tint. After measuring the LEDs, put the spectra into the tool and regenerate the table. A primary overridden at run time with `setPrimary()` makes the firmware fall back to the geometric white.

### Home Assistant

The lamp joins Home Assistant through MQTT discovery as a **Glowstick** device with:
- a `light` (on/off, brightness, hs colour, colour temperature, an effect list, transitions);
- `number`s for effect speed, effect intensity and the sunrise/sunset duration;
- sensors for sun elevation and the *Sky outlook* (with vividness, fog and flavour attributes), plus diagnostics (driver thermistor mV, Wi-Fi signal, uptime).

Set the broker on the web page (*Settings → Home Assistant (MQTT)*). If the broker needs a login, give the lamp its own user (on the HA server: `sudo mosquitto_passwd -b /etc/mosquitto/passwd glowstick <password>` then `sudo systemctl reload mosquitto`). Example automation, a 30-minute wake-up sunrise:

```yaml
action: light.turn_on
target: { entity_id: light.glowstick }
data: { effect: Sunrise, brightness: 255 }
```

Topics, the REST API and the serial console are documented in [docs/API.md](docs/API.md).

### Layout

```
include/        board pin map, firmware version
src/core/       colour mixing, sun position, sky model, effects, flicker, limits, HA payloads (pure C++, unit-tested)
src/app/        engine (100 Hz render task, 1 kHz while flickering), settings (NVS)
src/hal/        LED PWM driver (the only code that touches the LEDC peripheral)
src/net/        Wi-Fi + OTA, web server and API, MQTT
data/           web page (embedded in the firmware)
test/           native unit tests
archive/        v0.1 Arduino sketch
```

The LED channel order on the driver board is Cyan, Deep Red, Royal Blue, Blue, Lime, Green, Amber (GPIO 37, 5, 6, 7, 8, 9, 33). That was checked on the lamp, and it's mapped in `color::kHwChannel`. GPIO 10 reads a thermistor divider; it's reported (mV) but not yet used as a cutoff, because the divider's topology isn't documented. PWM is 500 Hz (the frequency the driver was validated at) with 14-bit resolution.

TODO:
- Measure the LED spectra and put real chromaticities and flux in the colour table (and feed them to [tools/spectral](tools/spectral/))
- Thermistor calibration and an over-temperature cutoff
- More effects (e.g. weather-driven sky from Home Assistant's cloud cover)
- Measure the flicker waveform with a photodiode; expose flicker to Home Assistant

## Enclosure

An [enclosure](enclosure/) for the pcb, microcontroller module, and a 7-chip [LuxeonStar](https://luxeonstar.com/) LED module was designed in [OpenSCAD](https://www.openscad.org/). The seven [Luxen Rebel](https://luxeonstar.com/wp-content/uploads/documentation/ds68.pdf) LEDs illuminate a large [selenite](https://en.wikipedia.org/wiki/Selenite_(mineral)) tower crystal. The LED module that I used had the following chips [custom-mounted to a 40mm round FR4 Coolbase board](https://luxeonstar.com/product/sp-02/):
 * Royal-Blue (LXML-PR02-A900)
 * Blue (LXML-PB02)
 * Cyan (LXML-PE01-0070)
 * Green (LXML-PM01-0100)
 * Lime (LXML-PX02-0000)
 * Amber (LXM5-PL01)
 * Deep Red (LXM3-PD01)

The LEDs were diffused with a [Polymer Optics 12° 39 mm Circular Beam Diffused Optic](https://luxeonstar.com/product/264/). A summary of the relevant specs (all driven at 350mA, except royal blue at 700mA) from the datasheet.
| Color      | Flux/Power  | Vf (typ) | Wavelength |
|------------|----------------|-------|------------|
| Royal-Blue | 940 mW         | 2.9V  | 440-460 nm |
| Blue       | 41 lm          | 2.95V | 460-485 nm |
| Cyan       | 76 lm          | 3.17V | 490-515 nm |
| Green      | 102 lm         | 3.21V | 520-540 nm |
| Lime       | 184 lm         | 2.75V | 566-569 nm |
| Amber      | 99 lm          | 2.1V  | 585-595 nm |
| Deep Red   | 360 mw         | 2.1V  | 650-670 nm |

## Measurements
The MOSFETs used in this build are the most temperature critical parts, as you can easily fry them with a good thermal design. The IRL2703 MOSFETs that I used have a junction-to-case thermal resistance of 3.3 W/°C and maximum junction temperature of 175°C, the [maximim safe case temerature](https://community.infineon.com/t5/Knowledge-Base-Articles/Calculating-the-case-temperature-Tc-of-MOSFET-and-controller-in-CCG7DC/ta-p/401569#.) is 170°C for the Vf 2.1V LEDs driven at 700mA. That's pretty toasty, so I try to keep it under 100°C. 

To test the safe operating range, I first measured everything in open-air (room temp ~20°C) with no heatsinks at a 25% PWM duty cycle (LED PWM value of 256) and noted that the peak board temperature (ie, MOSFET case temp) was under 55°C. 

I made individual LED measurements at a 50% duty cycle (LED value of 512), and observed the following temperatures after about 5 minutes (that's when temps seem to asymptote). At this duty cycle, the total system curent draw was about 300 mA for one LED.

| Color      | Vf (typ) | Temp |
|------------|----------|------|
| Royal-Blue | 2.9V     | 42°C |
| Blue       | 2.95V    | 42°C |
| Cyan       | 3.17V    | 41°C |
| Green      | 3.21V    | 42°C |
| Lime       | 2.75V    | 43°C |
| Amber      | 2.1V     | 65°C |
| Deep Red   | 2.1V     | 62°C |

With small stick-on heatsinks (~5x5x4mm), I tested running all 7 LEDs at 50% duty cycle. This drew a total of about 1.6A and resulted in the following thermals for the board (left) and LED module (right):

<div style="display: flex; gap: 20px;">
    <img src="hardware/img_thermal_1731793438477.jpg" width="400" alt="Board thermal image">
    <img src="hardware/img_thermal_1731793451250.jpg" width="400" alt="LED board thermal image">
</div>

With further testing with the small heatsinks on the MOSFETs, I would be comfortable driving all the LEDs except Amber and Deep Red at 100% duty cycle and keep the Amber and Deep Red at 75% or less and only drive them higher for brief periods of time. I'd also avoid driving lime at 100%. I will try using larger heatsinks and revisit these limits. For the LED module, you could get away not using a heatsink if only driving a couple of LEDs at full power for long periods of time. But your LEDs will be happier to be keep cooler with a modest heatsink. 