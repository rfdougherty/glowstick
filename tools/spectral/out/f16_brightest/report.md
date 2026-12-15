# 16-LED candidate: brightest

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
| violet 405 | SST-10-UV-A130-G405-00 | ohno | 405 | 411.1 | 10 | 0.1725 | 0.0049 | 1 | 1238 |
| violet 425 | L1C1-VLT1000000000 | ohno | 425 | 434.2 | 20 | 0.1673 | 0.0084 | 8 | 1092 |
| sky blue | L1C1-BLU1000000000 (CAT bin 50) | ohno | 483 | 482.5 | 20 | 0.0911 | 0.1708 | 87 | 713 |
| deep red 670 | L1C2-DRD1000000000 (bin 20) | ohno | 670 | 653.3 | 22 | 0.7276 | 0.2724 | 24 | 812 |
| white 2700 | SST-20-WH27-A2-B4272 | template | 636 | 586.1 | 145 | 0.4574 | 0.3983 | 205 | 792 |
| white 4000 | SST-20-WH40-A2-B7402 | template | 624 | 580.7 | 244 | 0.3854 | 0.3754 | 243 | 887 |
| white 5700 | NVSW519A-V1 (R9080, sm573) | template | 449 | 510.5 | 121 | 0.3282 | 0.3402 | 276 | 1033 |

## Gamut

- Hull (counter-clockwise): violet_405, deep_red_670, red, red_orange, amber, pc_amber, green, cyan, sky_blue, blue, royal_blue, violet_425; inside the hull: lime, white_2700, white_4000, white_5700
- Area: 0.2596 in xy, 0.1768 in u′v′
- Coverage of Rec.2020: 95.2% (xy), 99.0% (u′v′)
- Coverage of Pointer's gamut of real surface colours: 100.0% (u′v′)
- Coverage of sRGB: 100.0%; of all visible chromaticities: 90.6% (u′v′)

## White light

Rf/Rg: ANSI/IES TM-30-18 fidelity and gamut index. Ra/R9: CIE 13.3. *smooth*: relative RMS difference from the reference illuminant, 400-700 nm (0 = identical). LER: lm per optical W. lm: brightest this white can be, with every LED at most 100% duty. Duties in LED order.

| CCT | mix | x, y | Duv | Rf | Rg | Ra | R9 | smooth | LER | lm | duty |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 2700 K | max Rf | 0.4599, 0.4106 | -0.0000 | 99 | 100 | 99 | 98 | 0.33 | 257 | 1201 | 0.00 0.00 0.04 0.25 1.00 0.32 1.00 0.00 0.65 0.04 0.06 0.18 1.00 1.00 1.00 0.00 |
| 4000 K | max Rf | 0.3804, 0.3767 | -0.0000 | 100 | 100 | 100 | 99 | 0.20 | 253 | 1236 | 0.00 0.06 0.28 0.07 1.00 0.00 0.61 0.07 0.04 0.11 0.20 0.24 0.64 1.00 1.00 0.81 |
| 6500 K | max Rf | 0.3135, 0.3236 | +0.0000 | 99 | 100 | 98 | 97 | 0.15 | 242 | 1188 | 0.18 0.29 0.33 0.59 1.00 0.01 0.79 0.03 0.05 0.16 0.39 0.37 0.35 0.04 0.77 0.97 |
| 2700 K | smooth | 0.4598, 0.4106 | -0.0000 | 95 | 101 | 96 | 90 | 0.32 | 261 | 1201 | 0.00 0.00 0.02 0.00 1.00 0.13 1.00 0.15 0.37 0.03 0.00 0.06 1.00 1.00 1.00 0.37 |
| 4000 K | smooth | 0.3804, 0.3767 | -0.0000 | 99 | 100 | 98 | 93 | 0.18 | 261 | 1236 | 0.00 0.04 0.29 0.00 0.91 0.00 0.64 0.00 0.09 0.08 0.18 0.19 0.45 1.00 1.00 1.00 |
| 6500 K | smooth | 0.3135, 0.3236 | +0.0000 | 98 | 102 | 97 | 85 | 0.11 | 240 | 1181 | 0.16 0.24 0.52 0.07 0.98 0.00 0.00 0.00 0.00 0.15 0.37 0.25 0.15 0.97 1.00 1.00 |
