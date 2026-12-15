# 8-LED selection

6435 combinations of 8 from: royal_blue, blue, cyan, green, lime, amber, pc_amber, red_orange, red, deep_red, violet_405, violet_425, sky_blue, deep_red_670, far_red. Drive 700 mA each. White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least 60% of the brightest white the board can make at each; the *≥500/800 lm* columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, *lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of the best such board, then the largest gamut.

![pareto](pareto.png)

## Candidate LEDs at the drive current

| LED | part | lm | mW | source |
|---|---|---|---|---|
| royal_blue | LXML-PR02-A900 | 30 | 1030 | DS68 Tables 1-3, 7b |
| blue | LXML-PB01-0040 | 74 | 969 | DS68 Tables 1-3, 7a |
| cyan | LXML-PE01-0070 | 137 | 453 | DS68 Tables 1-3, 7a |
| green | LXML-PM01-0100 | 184 | 350 | DS68 Tables 1-3, 7a |
| lime | LXML-PX02-0000 | 332 | 715 | DS68 Tables 1-3, 8; Fig 1b |
| amber | LXM5-PL01 | 171 | 345 | DS68 Tables 1-3, 7a |
| pc_amber | LXM2-PL01-0000 | 198 | 532 | DS68 Tables 1-3, 8; Fig 1b |
| red_orange | LXM5-PH01 | 162 | 630 | DS68 Tables 1-3, 7a |
| red | LXM5-PD01 | 115 | 720 | DS68 Tables 1-3, 7a |
| deep_red | LXM3-PD01 | 33 | 649 | DS68 Tables 1-3, 7b |
| violet_405 | SST-10-UV-A130-G405-00 | 1 | 1238 | Luminus SST-10-UV PDS-002674 Rev 05 |
| violet_425 | L1C1-VLT1000000000 | 8 | 1092 | Lumileds DS144 LUXEON C Color Line 20261030 |
| sky_blue | L1C1-BLU1000000000 (CAT bin 50) | 87 | 713 | Lumileds DS144 LUXEON C Color Line 20261030 (bin 50 by CAT code) |
| deep_red_670 | L1C2-DRD1000000000 (bin 20) | 24 | 812 | Lumileds DS565 LUXEON C ES Color Line 20260520 |
| far_red | XPEBFR-L1-0000-00C01 | 0 | 766 | Cree CLD-DS56 REV 25B (FWHM assumed 25 nm: not stated) |

Gamut corners made by LEDs with almost no lumens (violet, far-red) are real but dim colours.

## Picks

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
| current 7 | current7: royal_blue+blue+cyan+green+lime+amber+deep_red | 77.7 | 99.0 | 503 | 93.5 | 86 | 307 | 76.8 | nan | 0.54 |
| best fidelity | royal_blue+blue+cyan+lime+pc_amber+red_orange+violet_425+deep_red_670 | 84.4 | 96.3 | 801 | 98.7 | 94 | 505 | 98.7 | 64.3 | 0.31 |
| brightest | royal_blue+cyan+green+lime+pc_amber+red_orange+red+sky_blue | 72.1 | 98.5 | 1100 | 94.0 | 90 | 660 | 94.4 | 92.8 | 0.49 |
| best gamut | royal_blue+blue+cyan+green+pc_amber+violet_405+sky_blue+far_red | 93.1 | 99.0 | 265 | 83.7 | -34 | 159 | nan | nan | nan |
| balanced | royal_blue+cyan+lime+pc_amber+red_orange+violet_405+sky_blue+deep_red_670 | 88.0 | 96.1 | 837 | 98.4 | 94 | 502 | 98.4 | 78.6 | 0.34 |
| best smooth | royal_blue+blue+cyan+lime+pc_amber+red+violet_425+deep_red_670 | 84.4 | 96.3 | 790 | 98.7 | 92 | 532 | 98.7 | nan | 0.29 |
| current7 plus one | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_425 | 85.3 | 99.0 | 515 | 94.8 | 94 | 309 | 76.8 | nan | 0.49 |

## Pareto front: gamut vs Rf

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+lime+pc_amber+red_orange+deep_red+violet_425 | 83.5 | 96.3 | 801 | 98.7 | 99 | 519 | 98.7 | 64.3 | 0.36 |
|  | royal_blue+blue+cyan+lime+pc_amber+red_orange+violet_425+deep_red_670 | 84.4 | 96.3 | 801 | 98.7 | 94 | 505 | 98.7 | 64.3 | 0.31 |
|  | royal_blue+green+lime+amber+red+violet_425+sky_blue+deep_red_670 | 85.1 | 98.7 | 804 | 98.6 | 91 | 513 | 98.3 | 82.6 | 0.34 |
|  | royal_blue+cyan+lime+pc_amber+red_orange+deep_red+violet_405+sky_blue | 87.0 | 96.1 | 837 | 98.4 | 99 | 502 | 98.4 | 78.6 | 0.39 |
|  | royal_blue+cyan+lime+pc_amber+red+violet_405+sky_blue+deep_red_670 | 88.0 | 96.1 | 800 | 98.4 | 91 | 511 | 98.4 | nan | 0.32 |
|  | royal_blue+cyan+lime+pc_amber+red_orange+violet_405+sky_blue+deep_red_670 | 88.0 | 96.1 | 837 | 98.4 | 94 | 502 | 98.4 | 78.6 | 0.34 |
|  | royal_blue+cyan+green+lime+pc_amber+deep_red+violet_405+sky_blue | 88.9 | 98.7 | 551 | 97.9 | 93 | 331 | 92.4 | nan | 0.41 |
|  | royal_blue+green+lime+pc_amber+deep_red+violet_405+sky_blue+far_red | 90.2 | 98.7 | 554 | 97.6 | 93 | 333 | 92.8 | nan | 0.39 |
|  | royal_blue+green+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red | 90.2 | 98.7 | 360 | 97.4 | 88 | 312 | nan | nan | nan |
|  | royal_blue+cyan+green+pc_amber+deep_red+violet_405+sky_blue+far_red | 92.4 | 98.7 | 360 | 97.2 | 88 | 311 | nan | nan | nan |
|  | royal_blue+cyan+green+pc_amber+red+violet_405+sky_blue+far_red | 92.4 | 98.7 | 550 | 94.8 | 80 | 330 | 81.4 | nan | 0.57 |
|  | royal_blue+cyan+green+pc_amber+red_orange+violet_405+sky_blue+far_red | 92.4 | 98.7 | 617 | 91.3 | 35 | 370 | 87.0 | nan | 0.56 |
|  | blue+cyan+green+pc_amber+violet_405+sky_blue+deep_red_670+far_red | 92.6 | 98.9 | 337 | 89.7 | 86 | 286 | nan | nan | nan |
|  | blue+cyan+green+pc_amber+deep_red+violet_405+sky_blue+far_red | 92.6 | 98.9 | 360 | 89.6 | 90 | 264 | nan | nan | nan |
|  | blue+cyan+green+pc_amber+red+violet_405+sky_blue+far_red | 92.7 | 98.9 | 550 | 87.1 | 78 | 330 | 78.2 | nan | 0.70 |
|  | royal_blue+blue+cyan+green+pc_amber+violet_405+sky_blue+far_red | 93.1 | 99.0 | 265 | 83.7 | -34 | 159 | nan | nan | nan |

## Pareto front: brightness vs Rf (≥500 lm)

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+lime+pc_amber+red_orange+deep_red+violet_425 | 83.5 | 96.3 | 801 | 98.7 | 99 | 519 | 98.7 | 64.3 | 0.36 |
|  | royal_blue+green+lime+pc_amber+red+violet_425+sky_blue+deep_red_670 | 85.1 | 98.7 | 834 | 98.0 | 92 | 500 | 98.6 | 90.3 | 0.31 |
|  | royal_blue+green+lime+amber+red_orange+deep_red+violet_425+sky_blue | 84.1 | 98.7 | 865 | 98.5 | 91 | 536 | 98.6 | 93.8 | 0.40 |
|  | royal_blue+green+lime+pc_amber+red_orange+deep_red+violet_425+sky_blue | 84.1 | 98.7 | 885 | 98.4 | 97 | 553 | 98.3 | 94.7 | 0.38 |
|  | blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_425 | 85.1 | 98.9 | 926 | 97.0 | 98 | 624 | 97.2 | 95.1 | 0.41 |
|  | royal_blue+cyan+lime+amber+pc_amber+red+violet_425+sky_blue | 77.5 | 96.0 | 936 | 95.1 | 90 | 568 | 96.7 | 85.9 | 0.45 |
|  | royal_blue+green+lime+amber+pc_amber+red+violet_425+sky_blue | 77.2 | 98.5 | 982 | 96.6 | 96 | 597 | 96.7 | 96.0 | 0.46 |
|  | blue+cyan+green+lime+amber+pc_amber+red+violet_425 | 78.1 | 98.8 | 995 | 96.1 | 94 | 597 | 96.1 | 95.7 | 0.49 |
|  | blue+cyan+green+lime+pc_amber+red_orange+red+violet_425 | 78.1 | 98.8 | 1057 | 96.1 | 91 | 662 | 96.1 | 93.3 | 0.49 |
|  | royal_blue+cyan+green+lime+pc_amber+red_orange+red+sky_blue | 72.1 | 98.5 | 1100 | 94.0 | 90 | 660 | 94.4 | 92.8 | 0.49 |

## Current 7 + one more LED

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_425 | 85.3 | 99.0 | 515 | 94.8 | 94 | 309 | 76.8 | nan | 0.49 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405 | 87.9 | 99.0 | 517 | 94.7 | 89 | 310 | 76.9 | nan | 0.52 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red | 77.7 | 99.0 | 786 | 94.5 | 91 | 472 | 94.3 | nan | 0.42 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red | 77.7 | 99.0 | 822 | 94.1 | 95 | 562 | 92.3 | 91.9 | 0.44 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+deep_red_670 | 78.6 | 99.0 | 596 | 93.5 | 86 | 357 | 93.0 | nan | 0.51 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+far_red | 80.9 | 99.0 | 506 | 93.5 | 86 | 307 | 78.1 | nan | 0.51 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+sky_blue | 79.3 | 99.0 | 503 | 92.9 | 79 | 303 | 76.8 | nan | 0.53 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red | 77.7 | 99.0 | 893 | 91.8 | 84 | 536 | 93.7 | 93.1 | 0.43 |

## Bin spread (20 random draws within each LED's wavelength bins, 5th-95th percentile)

| board | visible % | max lm | Rf min | R9 min |
|---|---|---|---|---|
| best fidelity | 81.3–85.5 | 727–825 | 95.1–98.7 | 76–98 |
| brightest | 69.7–79.2 | 1078–1105 | 91.0–95.4 | 67–96 |
| best gamut | 91.6–93.2 | 249–285 | 77.9–88.2 | -60–-7 |
| balanced | 86.4–88.9 | 814–844 | 97.3–98.5 | 81–98 |
| best smooth | 81.3–85.5 | 721–797 | 96.6–98.5 | 79–96 |
| current7 plus one | 83.4–87.5 | 400–583 | 87.9–96.0 | 16–88 |
