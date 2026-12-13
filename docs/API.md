# Glowstick API

Three ways in: the local REST/JSON API (`http://glowstick.local`), MQTT for Home Assistant, and the USB serial console. If an admin password is set (web page → Settings), every HTTP request needs HTTP Digest auth as user `admin`, and the same password guards espota uploads.

LED names, in spectral (logical) order: `royal_blue`, `blue`, `cyan`, `green`, `lime`, `amber`, `red`.

## REST

### `GET /api/state`
The live state:

```json
{
  "on": true, "brightness": 200, "color_mode": "color_temp", "hue": 30, "sat": 60, "kelvin": 2700,
  "effect": "Fire", "speed": 50, "intensity": 50, "duration": 30,
  "flicker": false, "flicker_hz": 40, "flicker_amplitude": 50, "flicker_max_hz": 60, "raw": false,
  "out": {"royal_blue": 0.001, "blue": 0, "cyan": 0, "green": 0, "lime": 0.04, "amber": 0.12, "red": 0.14},
  "preview": "#ff8400", "level": 0.14, "max_duty": 0.35,
  "time_valid": true, "utc": 1796693790, "sun_utc": 1796693790, "sun_speed": 1,
  "info": {"elevation": 12.3, "morning": false, "progress": 0, "sky": "colourful rose",
           "vividness": 0.62, "fog": 0, "flavour": 0.31},
  "temp_mv": 3104, "fps": 100, "effects": ["Solid", "Sun", "..."]
}
```

`out` is the duty each LED is being driven at (0–1, after brightness and limits, before flicker). `preview` is an sRGB approximation of the colour. `info` describes the sun for the Sun, Sunrise and Sunset effects.

### `POST /api/light`
The same JSON that Home Assistant sends on `glowstick/light/set`, plus the effect numbers. Every field is optional.

```json
{"state": "ON", "brightness": 180, "effect": "Sun", "transition": 2,
 "color": {"h": 20, "s": 100}, "color_temp": 2700,
 "speed": 40, "intensity": 70, "duration": 20,
 "flicker": true, "flicker_hz": 40, "flicker_amplitude": 50}
```

- `brightness` is 0–255, on a perceptual (CIE L*) curve. 0 turns the light off; any other value turns it on.
- `color` (hs) or `color_temp` (kelvin, 1800–6500) sets the colour. Saturation 100 means the edge of the LEDs' gamut, not sRGB's. Choosing a colour while an animated effect runs switches to Solid (Breathe keeps breathing the new colour).
- `effect` is one of the names in `/api/state` (case-insensitive). Selecting Sunrise or Sunset (re)starts it.
- `transition` is a cross-fade in seconds (the default is set in Settings).

- `flicker` overlays a sinusoidal flicker on whatever is showing: any effect, and raw channels too. `flicker_hz` is 0.5–60 Hz. `flicker_amplitude` is the Michelson contrast in percent (0–100). The gain is `(1 + m·sin 2πft) / (1 + m)`, so peaks stay at the unflickered level, troughs fall to `(1−m)/(1+m)` and the mean to `1/(1+m)`. The gain never exceeds 1, so flicker can't break the limits or the USB cap. It is a sinusoid in PWM duty; at very low duties the driver rounds off short pulses, so the light may not follow exactly (unmeasured). The duty is updated every 1 ms and the PWM runs at 500 Hz, so the sine is a staircase of 2 ms steps (60 Hz is about 8 steps per cycle). Turning flicker on or off and changing the amplitude ease at 200%/s. The frequency and amplitude are saved, but flicker is always off after a reboot.

Returns the new state.

### `POST /api/channels`: low-level control
Drives exact duties (0–1), bypassing colour, effects and brightness. The limits and the build's ceiling still apply. Give LED names (unnamed LEDs keep their current raw values), or an array of seven duties in spectral order:

```json
{"amber": 0.2, "red": 0.1}
{"duty": [0, 0, 0.1, 0, 0, 0.2, 0]}
```

Any colour or effect command leaves raw mode.

### `GET /api/sun/day[?t=<unix>]`
A day of the Sun effect, from solar midnight in 10-minute steps: `colors` (sRGB hex), `levels` (relative luminance), `elevation` (degrees), plus `rise`, `noon` and `set` (unix UTC) and `sky_am` / `sky_pm` (the outlook for the sunrise and the sunset).

### `POST /api/sun/clock`
Time-lapse for the Sun effect (not saved; the wall clock is unaffected):

```json
{"speed": 60, "start": "sunset"}     // also "sunrise", "noon", or a unix time
{"speed": 720, "start": 1796630400}  // a whole day in 2 minutes
{"speed": 1}                          // back to real time
```

### `GET/POST /api/config`
`lat` and `lon` (degrees); `night_level` (the Sun effect's moonlight when the sun is down, 0–0.2 relative luminance, where 0 is dark); `total_max` (the sum of all duties allowed, 0.1–7, default 3.5); `transition` (the default cross-fade in seconds). GET also reports the version, build variant, `max_duty`, the OTA partition, network details, uptime, free heap and the MQTT status.

### `GET/POST /api/mqtt`
`enabled`, `host`, `port`, `user`, `pass`. The password is write-only: GET reports only `pass_set`. GET also gives `status` and `node`.

### Other
- `POST /api/admin {"pass": "..."}`: set the admin password (`""` removes it).
- `POST /api/reboot`, `POST /api/wifi/reset` (forget Wi-Fi and reboot into the setup portal).
- `POST /update`: firmware upload, e.g. `curl -F "firmware=@.pio/build/lamp/firmware.bin" http://glowstick.local/update`.

## MQTT (Home Assistant)

The base topic is `glowstick`. The discovery configs are retained under `homeassistant/<component>/glowstick_<mac6>/<object>/config`.

| Topic | Direction | Payload |
|---|---|---|
| `glowstick/status` | out (retained, LWT) | `online` / `offline` |
| `glowstick/light` | out (retained) | JSON-schema light state: `state`, `brightness`, `color_mode`, `color{h,s}` or `color_temp` (K), `effect` |
| `glowstick/state` | out (retained) | `speed`, `intensity`, `duration`, `elevation`, `sky`, `sky_event`, `vividness`, `fog`, `flavour`, `temp_mv`, `rssi`, `uptime_s` |
| `glowstick/light/set` | in | JSON light command (as for `POST /api/light`, without the numbers) |
| `glowstick/speed/set`, `glowstick/intensity/set` | in | `0`–`100` |
| `glowstick/duration/set` | in | `1`–`120` (minutes) |

On connect the lamp clears any retained command (so a stale one never fires), subscribes, and re-announces itself whenever HA publishes `online` on `homeassistant/status`. The sun sensors always follow the real sun, whichever effect is playing.

## Serial console (115200 baud)

`state` · `on` · `off` · `flicker <hz> [amplitude %]` · `flicker off` · `bri <0-255>` · `k <kelvin>` · `hs <hue> <sat>` · `fx <effect>` · `speed <0-100>` · `int <0-100>` · `solo <led> [percent]` (light one LED alone, raw) · `lapse <x> [sunrise|sunset|noon]` (time-lapse the Sun; `lapse 1` = real time) · `mqtt` · `net` · `reboot`
