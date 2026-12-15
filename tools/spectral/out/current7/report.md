# Current glowstick LED module (SP-02, 7 x Rebel)

Drive current 670 mA per LED (datasheet output scaled with droop).

## LEDs

| LED | part | model | peak nm | dominant nm | FWHM nm | x | y | lm | mW |
|---|---|---|---|---|---|---|---|---|---|
| royal blue | LXML-PR02-A900 | ohno | 450 | 453.1 | 20 | 0.1539 | 0.0218 | 29 | 992 |
| blue | LXML-PB01-0040 | ohno | 472 | 472.5 | 20 | 0.1220 | 0.0765 | 71 | 934 |
| cyan | LXML-PE01-0070 | ohno | 505 | 502.5 | 30 | 0.0774 | 0.5399 | 132 | 437 |
| green | LXML-PM01-0100 | ohno | 528 | 530.0 | 30 | 0.1826 | 0.7322 | 177 | 337 |
| lime | LXML-PX02-0000 | template | 543 | 566.5 | 100 | 0.4102 | 0.5517 | 320 | 689 |
| amber | LXM5-PL01 | ohno | 592 | 590.0 | 20 | 0.5751 | 0.4242 | 165 | 332 |
| deep red | LXM3-PD01 | ohno | 660 | 647.8 | 20 | 0.7248 | 0.2752 | 31 | 625 |

## Gamut

- Hull (counter-clockwise): royal_blue, deep_red, amber, green, cyan, blue; inside the hull: lime
- Area: 0.2461 in xy, 0.1516 in u′v′
- Coverage of Rec.2020: 95.2% (xy), 99.0% (u′v′)
- Coverage of Pointer's gamut of real surface colours: 100.0% (u′v′)
- Coverage of sRGB: 100.0%; of all visible chromaticities: 77.7% (u′v′)

## White light

Rf/Rg: ANSI/IES TM-30-18 fidelity and gamut index. Ra/R9: CIE 13.3. *smooth*: relative RMS difference from the reference illuminant, 400-700 nm (0 = identical). LER: lm per optical W. lm: brightest this white can be, with every LED at most 100% duty. Duties in LED order.

| CCT | mix | x, y | Duv | Rf | Rg | Ra | R9 | smooth | LER | lm | duty |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 2700 K | max Rf | 0.4599, 0.4106 | -0.0000 | 94 | 100 | 95 | 94 | 0.94 | 233 | 296 | 0.05 0.02 0.16 0.00 0.48 0.54 1.00 |
| 4000 K | max Rf | 0.3804, 0.3767 | -0.0000 | 94 | 101 | 96 | 89 | 0.73 | 259 | 484 | 0.21 0.03 0.44 0.00 0.88 0.64 1.00 |
| 6500 K | max Rf | 0.3135, 0.3236 | -0.0000 | 94 | 102 | 96 | 86 | 0.58 | 259 | 536 | 0.43 0.05 0.70 0.00 1.00 0.52 0.69 |
| 2700 K | smooth | 0.4596, 0.4110 | +0.0002 | 74 | 90 | 64 | -57 | 0.64 | 308 | 425 | 0.08 0.03 0.00 0.00 0.73 1.00 0.69 |
| 4000 K | smooth | 0.3803, 0.3770 | +0.0001 | 78 | 90 | 75 | -25 | 0.50 | 313 | 437 | 0.15 0.12 0.00 0.00 1.00 0.55 0.42 |
| 6500 K | smooth | 0.3135, 0.3238 | +0.0001 | 84 | 92 | 85 | 10 | 0.44 | 287 | 438 | 0.27 0.20 0.21 0.00 1.00 0.36 0.27 |
| 7492 K | firmware white() | 0.3024, 0.3031 | -0.0050 | 60 | 113 | 48 | -207 | 1.67 | 173 | 230 | 0.17 0.09 0.46 0.21 0.19 0.18 1.00 |
| 2635 K | firmware mixKelvin(2700) | 0.4576, 0.3984 | -0.0044 | 71 | 83 | 53 | -138 | 0.75 | 328 | 282 | 0.05 0.03 0.15 0.07 0.22 1.00 0.33 |
| 4042 K | firmware mixKelvin(4000) | 0.3736, 0.3565 | -0.0077 | 88 | 101 | 88 | 87 | 0.91 | 238 | 402 | 0.17 0.09 0.46 0.21 0.40 0.82 1.00 |
| 7677 K | firmware mixKelvin(6500) | 0.3018, 0.2964 | -0.0084 | 59 | 115 | 45 | -225 | 1.73 | 169 | 222 | 0.17 0.08 0.44 0.20 0.18 0.17 1.00 |
