# 14-LED candidate: balanced

Drive current 700 mA per LED (datasheet output scaled with droop).

## LEDs

| LED | part | model | peak nm | dominant nm | FWHM nm | x | y | lm | mW |
|---|---|---|---|---|---|---|---|---|---|
| royal blue | LXML-PR02-A900 | ohno | 450 | 453.1 | 20 | 0.1539 | 0.0218 | 30 | 1030 |
| blue | LXML-PB01-0040 | ohno | 472 | 472.5 | 20 | 0.1220 | 0.0765 | 74 | 969 |
| cyan | LXML-PE01-0070 | ohno | 505 | 502.5 | 30 | 0.0774 | 0.5399 | 137 | 453 |
| green | LXML-PM01-0100 | ohno | 528 | 530.0 | 30 | 0.1826 | 0.7322 | 184 | 350 |
| lime | LXML-PX02-0000 | template | 543 | 566.5 | 100 | 0.4102 | 0.5517 | 332 | 715 |
| amber | LXM5-PL01 | ohno | 592 | 590.0 | 20 | 0.5751 | 0.4242 | 171 | 345 |
| pc amber | LXM2-PL01-0000 | template | 592 | 589.2 | 80 | 0.5699 | 0.4289 | 198 | 532 |
| red orange | LXM5-PH01 | ohno | 621 | 615.0 | 20 | 0.6801 | 0.3197 | 162 | 630 |
| red | LXM5-PD01 | ohno | 635 | 627.0 | 20 | 0.7037 | 0.2962 | 115 | 720 |
| deep red | LXM3-PD01 | ohno | 660 | 647.8 | 20 | 0.7248 | 0.2752 | 33 | 649 |
| violet 405 | SST-10-UV-A130-G405-00 | ohno | 405 | 411.1 | 10 | 0.1725 | 0.0049 | 1 | 1238 |
| violet 425 | L1C1-VLT1000000000 | ohno | 425 | 434.2 | 20 | 0.1673 | 0.0084 | 8 | 1092 |
| sky blue | L1C1-BLU1000000000 (CAT bin 50) | ohno | 483 | 482.5 | 20 | 0.0911 | 0.1708 | 87 | 713 |
| far red | XPEBFR-L1-0000-00C01 | ohno | 730 | 691.0 | 25 | 0.7344 | 0.2656 | 0 | 766 |

## Gamut

- Hull (counter-clockwise): violet_405, far_red, deep_red, red, red_orange, amber, pc_amber, green, cyan, sky_blue, blue, royal_blue, violet_425; inside the hull: lime
- Area: 0.2624 in xy, 0.1818 in u′v′
- Coverage of Rec.2020: 95.2% (xy), 99.0% (u′v′)
- Coverage of Pointer's gamut of real surface colours: 100.0% (u′v′)
- Coverage of sRGB: 100.0%; of all visible chromaticities: 93.1% (u′v′)

## White light

Rf/Rg: ANSI/IES TM-30-18 fidelity and gamut index. Ra/R9: CIE 13.3. *smooth*: relative RMS difference from the reference illuminant, 400-700 nm (0 = identical). LER: lm per optical W. lm: brightest this white can be, with every LED at most 100% duty. Duties in LED order.

| CCT | mix | x, y | Duv | Rf | Rg | Ra | R9 | smooth | LER | lm | duty |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 2700 K | max Rf | 0.4599, 0.4106 | -0.0000 | 99 | 100 | 99 | 98 | 0.46 | 222 | 833 | 0.09 0.02 0.00 0.51 1.00 0.50 1.00 0.05 0.51 1.00 0.03 0.04 0.21 1.00 |
| 4000 K | max Rf | 0.3804, 0.3767 | -0.0000 | 99 | 100 | 99 | 97 | 0.34 | 218 | 811 | 0.20 0.00 0.02 0.76 1.00 0.23 1.00 0.11 0.14 0.70 0.08 0.11 0.41 1.00 |
| 6500 K | max Rf | 0.3135, 0.3236 | -0.0000 | 99 | 101 | 98 | 99 | 0.26 | 206 | 787 | 0.34 0.12 0.14 0.95 0.87 0.13 1.00 0.01 0.10 0.40 0.17 0.20 0.46 0.86 |
| 2700 K | smooth | 0.4599, 0.4106 | +0.0000 | 96 | 100 | 97 | 94 | 0.45 | 226 | 833 | 0.07 0.06 0.23 0.38 1.00 0.41 1.00 0.30 0.31 0.94 0.01 0.05 0.11 1.00 |
| 4000 K | smooth | 0.3804, 0.3768 | +0.0000 | 97 | 101 | 97 | 99 | 0.30 | 223 | 811 | 0.16 0.12 0.42 0.52 1.00 0.21 1.00 0.15 0.19 0.53 0.05 0.14 0.16 1.00 |
| 6500 K | smooth | 0.3135, 0.3236 | +0.0000 | 97 | 102 | 96 | 92 | 0.19 | 205 | 787 | 0.31 0.21 0.59 0.54 1.00 0.00 1.00 0.06 0.10 0.31 0.10 0.24 0.22 1.00 |
