# 9-LED selection

5005 combinations of 9 from: royal_blue, blue, cyan, green, lime, amber, pc_amber, red_orange, red, deep_red, violet_405, violet_425, sky_blue, deep_red_670, far_red. Drive 700 mA each. White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least 60% of the brightest white the board can make at each; the *≥500/800 lm* columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, *lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of the best such board, then the largest gamut.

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
| best fidelity | royal_blue+blue+cyan+lime+pc_amber+red_orange+red+violet_425+deep_red_670 | 84.4 | 96.3 | 801 | 98.8 | 98 | 513 | 98.7 | 64.3 | 0.29 |
| brightest | royal_blue+cyan+green+lime+amber+pc_amber+red_orange+red+sky_blue | 72.2 | 98.5 | 1205 | 94.2 | 97 | 738 | 94.3 | 94.2 | 0.49 |
| best gamut | royal_blue+blue+cyan+green+pc_amber+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 265 | 83.7 | -34 | 159 | nan | nan | nan |
| balanced | royal_blue+cyan+lime+pc_amber+red_orange+deep_red+violet_405+sky_blue+far_red | 90.5 | 96.1 | 837 | 98.5 | 98 | 502 | 98.5 | 78.6 | 0.36 |
| best smooth | royal_blue+blue+cyan+lime+pc_amber+red+violet_425+deep_red_670+far_red | 86.9 | 96.3 | 790 | 98.6 | 92 | 476 | 98.7 | nan | 0.26 |
| current7 plus one | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425 | 85.3 | 99.0 | 896 | 97.6 | 88 | 538 | 97.8 | 94.5 | 0.39 |

## Pareto front: gamut vs Rf

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+lime+pc_amber+red_orange+red+violet_425+deep_red_670 | 84.4 | 96.3 | 801 | 98.8 | 98 | 513 | 98.7 | 64.3 | 0.29 |
|  | royal_blue+blue+cyan+lime+pc_amber+red_orange+deep_red+violet_425+far_red | 86.9 | 96.3 | 801 | 98.7 | 98 | 488 | 98.7 | 64.3 | 0.33 |
|  | royal_blue+blue+cyan+lime+pc_amber+red+violet_405+violet_425+deep_red_670 | 87.0 | 96.3 | 790 | 98.7 | 93 | 532 | 98.7 | nan | 0.27 |
|  | royal_blue+green+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670 | 87.7 | 98.7 | 835 | 98.6 | 92 | 501 | 98.7 | 90.3 | 0.29 |
|  | royal_blue+cyan+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670 | 88.0 | 96.1 | 800 | 98.5 | 91 | 502 | 98.4 | nan | 0.28 |
|  | royal_blue+cyan+lime+pc_amber+red_orange+deep_red+violet_405+sky_blue+far_red | 90.5 | 96.1 | 837 | 98.5 | 98 | 502 | 98.5 | 78.6 | 0.36 |
|  | royal_blue+cyan+green+lime+pc_amber+deep_red+violet_405+sky_blue+far_red | 92.4 | 98.7 | 554 | 97.9 | 92 | 333 | 92.9 | nan | 0.38 |
|  | royal_blue+cyan+green+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red | 92.4 | 98.7 | 360 | 97.4 | 88 | 312 | nan | nan | nan |
|  | royal_blue+blue+cyan+green+pc_amber+deep_red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 360 | 97.2 | 88 | 311 | nan | nan | nan |
|  | royal_blue+blue+cyan+green+pc_amber+red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 550 | 95.0 | 84 | 330 | 81.6 | nan | 0.56 |
|  | royal_blue+blue+cyan+green+pc_amber+red_orange+violet_405+sky_blue+far_red | 93.1 | 99.0 | 617 | 91.5 | 36 | 370 | 87.4 | nan | 0.55 |
|  | royal_blue+blue+cyan+green+pc_amber+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 265 | 83.7 | -34 | 159 | nan | nan | nan |

## Pareto front: brightness vs Rf (≥500 lm)

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+lime+pc_amber+red_orange+deep_red+violet_425+sky_blue | 85.1 | 96.3 | 881 | 98.5 | 98 | 546 | 98.8 | 79.8 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_425 | 85.4 | 99.0 | 926 | 98.4 | 97 | 614 | 98.7 | 95.3 | 0.36 |
|  | royal_blue+green+lime+amber+pc_amber+red+violet_425+sky_blue+deep_red_670 | 85.1 | 98.7 | 982 | 98.6 | 95 | 630 | 98.6 | 98.6 | 0.31 |
|  | blue+cyan+green+lime+amber+red_orange+red+violet_425+deep_red_670 | 86.0 | 98.9 | 1038 | 97.1 | 97 | 623 | 97.2 | 94.8 | 0.36 |
|  | blue+cyan+green+lime+pc_amber+red_orange+red+violet_425+deep_red_670 | 86.0 | 98.9 | 1057 | 97.2 | 98 | 672 | 97.2 | 95.4 | 0.35 |
|  | blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425 | 85.1 | 98.9 | 1146 | 97.2 | 96 | 687 | 97.2 | 96.8 | 0.41 |
|  | blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425 | 78.1 | 98.8 | 1154 | 95.7 | 89 | 745 | 96.1 | 95.7 | 0.49 |
|  | royal_blue+cyan+green+lime+amber+pc_amber+red_orange+red+sky_blue | 72.2 | 98.5 | 1205 | 94.2 | 97 | 738 | 94.3 | 94.2 | 0.49 |

## Current 7 + one more LED

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425 | 85.3 | 99.0 | 896 | 97.6 | 88 | 538 | 97.8 | 94.5 | 0.39 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425 | 85.3 | 99.0 | 827 | 97.5 | 93 | 543 | 98.0 | 92.3 | 0.39 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405 | 87.9 | 99.0 | 895 | 96.9 | 87 | 537 | 95.9 | 94.3 | 0.41 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425 | 85.4 | 99.0 | 791 | 96.5 | 87 | 475 | 95.4 | nan | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405 | 87.9 | 99.0 | 790 | 96.5 | 89 | 474 | 95.4 | nan | 0.40 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405 | 87.9 | 99.0 | 826 | 96.2 | 92 | 548 | 97.1 | 92.3 | 0.42 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+sky_blue | 79.3 | 99.0 | 786 | 94.8 | 91 | 472 | 93.1 | nan | 0.42 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_425+sky_blue | 87.0 | 99.0 | 515 | 94.8 | 94 | 309 | 76.8 | nan | 0.49 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_425+far_red | 88.8 | 99.0 | 518 | 94.8 | 94 | 311 | 78.3 | nan | 0.47 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425 | 87.9 | 99.0 | 519 | 94.8 | 94 | 311 | 76.9 | nan | 0.48 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+sky_blue | 89.6 | 99.0 | 517 | 94.7 | 94 | 310 | 76.9 | nan | 0.51 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+far_red | 91.4 | 99.0 | 520 | 94.7 | 89 | 312 | 78.3 | nan | 0.49 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+far_red | 80.9 | 99.0 | 788 | 94.6 | 93 | 473 | 94.3 | nan | 0.40 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red | 77.7 | 99.0 | 1141 | 94.5 | 93 | 685 | 94.6 | 93.3 | 0.41 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+deep_red_670 | 78.6 | 99.0 | 857 | 94.5 | 95 | 514 | 94.1 | 93.2 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_425+deep_red_670 | 86.3 | 99.0 | 599 | 94.5 | 90 | 360 | 93.9 | nan | 0.46 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+deep_red_670 | 88.9 | 99.0 | 600 | 94.4 | 88 | 360 | 93.8 | nan | 0.49 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red | 77.7 | 99.0 | 1074 | 94.2 | 91 | 645 | 94.4 | 94.2 | 0.40 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+far_red | 80.9 | 99.0 | 823 | 94.1 | 95 | 494 | 92.3 | 91.9 | 0.41 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+sky_blue | 79.3 | 99.0 | 822 | 94.1 | 92 | 538 | 93.6 | 91.9 | 0.43 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+far_red | 80.9 | 99.0 | 894 | 93.9 | 84 | 536 | 94.3 | 93.1 | 0.41 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+sky_blue+far_red | 82.6 | 99.0 | 506 | 93.8 | 89 | 304 | 78.1 | nan | 0.51 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+sky_blue+deep_red_670 | 80.2 | 99.0 | 596 | 93.8 | 89 | 357 | 93.2 | nan | 0.51 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+deep_red_670 | 78.6 | 99.0 | 887 | 93.5 | 94 | 560 | 92.9 | 91.9 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+deep_red_670+far_red | 80.9 | 99.0 | 597 | 93.5 | 86 | 358 | 93.0 | nan | 0.49 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+sky_blue | 79.3 | 99.0 | 893 | 93.4 | 86 | 536 | 94.7 | 93.4 | 0.43 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+deep_red_670 | 78.6 | 99.0 | 954 | 93.1 | 81 | 572 | 93.7 | 93.1 | 0.39 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red | 77.7 | 99.0 | 1048 | 92.3 | 94 | 657 | 94.4 | 93.3 | 0.42 |

## Bin spread (20 random draws within each LED's wavelength bins, 5th-95th percentile)

| board | visible % | max lm | Rf min | R9 min |
|---|---|---|---|---|
| best fidelity | 81.1–85.9 | 729–820 | 97.2–98.8 | 92–97 |
| brightest | 71.6–76.4 | 1179–1229 | 90.6–94.5 | 54–95 |
| best gamut | 91.3–93.0 | 254–289 | 79.8–87.3 | -53–-15 |
| balanced | 88.9–91.5 | 823–852 | 97.1–98.4 | 86–97 |
| best smooth | 83.7–88.0 | 724–799 | 96.7–98.6 | 71–97 |
| current7 plus one | 83.4–86.4 | 864–942 | 95.9–97.6 | 63–92 |
