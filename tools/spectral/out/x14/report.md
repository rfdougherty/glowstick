# 14-LED selection

15 combinations of 14 from: royal_blue, blue, cyan, green, lime, amber, pc_amber, red_orange, red, deep_red, violet_405, violet_425, sky_blue, deep_red_670, far_red. Drive 700 mA each. White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least 60% of the brightest white the board can make at each; the *≥500/800 lm* columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, *lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of the best such board, then the largest gamut.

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
| best fidelity | royal_blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 92.4 | 98.7 | 1205 | 98.9 | 99 | 748 | 98.7 | 98.5 | 0.24 |
| brightest | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1312 | 98.6 | 99 | 811 | 99.0 | 98.0 | 0.22 |
| best gamut | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1209 | 98.8 | 94 | 725 | 98.8 | 98.2 | 0.24 |
| balanced | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 1312 | 98.6 | 97 | 787 | 98.8 | 98.6 | 0.29 |
| best smooth | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1205 | 97.8 | 97 | 732 | 98.5 | 95.8 | 0.22 |
| current7 plus one | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1209 | 98.8 | 94 | 725 | 98.8 | 98.2 | 0.24 |

## Pareto front: gamut vs Rf

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 92.4 | 98.7 | 1205 | 98.9 | 99 | 748 | 98.7 | 98.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1209 | 98.8 | 94 | 725 | 98.8 | 98.2 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1142 | 98.8 | 93 | 685 | 98.6 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1312 | 98.6 | 99 | 811 | 99.0 | 98.0 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 1312 | 98.6 | 97 | 787 | 98.8 | 98.6 | 0.29 |
|  | royal_blue+blue+cyan+green+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 926 | 94.3 | 71 | 556 | 95.9 | 79.3 | 0.28 |

## Pareto front: brightness vs Rf (≥500 lm)

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1312 | 98.6 | 99 | 811 | 99.0 | 98.0 | 0.22 |

## Current 7 + one more LED

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1209 | 98.8 | 94 | 725 | 98.8 | 98.2 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1142 | 98.8 | 93 | 685 | 98.6 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1312 | 98.6 | 97 | 790 | 98.9 | 98.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 1312 | 98.6 | 97 | 787 | 98.8 | 98.6 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+far_red | 90.5 | 99.0 | 1312 | 98.1 | 98 | 796 | 98.6 | 98.4 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1312 | 97.7 | 93 | 787 | 97.5 | 98.2 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1184 | 97.6 | 94 | 710 | 97.8 | 96.0 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+far_red | 91.5 | 99.0 | 1169 | 97.6 | 94 | 751 | 98.6 | 97.8 | 0.23 |

## Bin spread (20 random draws within each LED's wavelength bins, 5th-95th percentile)

| board | visible % | max lm | Rf min | R9 min |
|---|---|---|---|---|
| best fidelity | 91.6–92.4 | 1184–1227 | 97.2–98.5 | 88–99 |
| brightest | 91.7–93.0 | 1241–1340 | 97.2–98.4 | 88–97 |
| best gamut | 91.7–93.0 | 1170–1252 | 97.7–98.5 | 90–96 |
| balanced | 92.0–93.0 | 1246–1340 | 97.3–98.5 | 89–97 |
| best smooth | 91.7–93.0 | 1132–1223 | 96.4–98.2 | 77–96 |
| current7 plus one | 91.7–93.0 | 1170–1252 | 97.7–98.5 | 90–96 |
