# 12-LED selection

455 combinations of 12 from: royal_blue, blue, cyan, green, lime, amber, pc_amber, red_orange, red, deep_red, violet_405, violet_425, sky_blue, deep_red_670, far_red. Drive 700 mA each. White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least 60% of the brightest white the board can make at each; the *≥500/800 lm* columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, *lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of the best such board, then the largest gamut.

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
| best fidelity | royal_blue+blue+cyan+green+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 836 | 98.9 | 95 | 502 | 98.1 | 90.9 | 0.22 |
| brightest | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue | 87.0 | 99.0 | 1312 | 98.4 | 96 | 787 | 98.8 | 98.5 | 0.34 |
| best gamut | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 908 | 98.8 | 94 | 589 | 98.3 | 95.8 | 0.25 |
| balanced | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 928 | 98.4 | 98 | 557 | 98.8 | 95.4 | 0.30 |
| best smooth | royal_blue+blue+cyan+lime+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 91.2 | 96.3 | 910 | 98.6 | 98 | 546 | 98.7 | 79.8 | 0.22 |
| current7 plus one | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+far_red | 90.5 | 99.0 | 1147 | 98.5 | 94 | 688 | 98.4 | 97.5 | 0.32 |

## Pareto front: gamut vs Rf

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+cyan+green+lime+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 92.4 | 98.7 | 922 | 98.9 | 92 | 553 | 98.7 | 90.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 836 | 98.9 | 95 | 502 | 98.1 | 90.9 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 860 | 98.8 | 92 | 516 | 98.9 | 91.1 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 908 | 98.8 | 94 | 589 | 98.3 | 95.8 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 928 | 98.4 | 98 | 557 | 98.8 | 95.4 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 998 | 97.0 | 95 | 599 | 97.1 | 96.4 | 0.40 |
|  | royal_blue+blue+cyan+green+amber+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 831 | 94.6 | 70 | 499 | 95.9 | 78.9 | 0.29 |
|  | royal_blue+blue+cyan+green+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 848 | 94.6 | 72 | 509 | 95.9 | 78.8 | 0.35 |

## Pareto front: brightness vs Rf (≥500 lm)

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 860 | 98.8 | 92 | 516 | 98.9 | 91.1 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1059 | 98.4 | 93 | 635 | 98.9 | 98.8 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1126 | 98.3 | 87 | 676 | 98.8 | 97.1 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+violet_425+sky_blue+deep_red_670+far_red | 90.5 | 99.0 | 1164 | 97.9 | 91 | 698 | 98.8 | 95.8 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670 | 88.0 | 99.0 | 1205 | 97.7 | 95 | 732 | 98.8 | 95.7 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue | 87.0 | 99.0 | 1312 | 98.4 | 96 | 787 | 98.8 | 98.5 | 0.34 |

## Current 7 + one more LED

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+far_red | 90.5 | 99.0 | 1147 | 98.5 | 94 | 688 | 98.4 | 97.5 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue | 87.0 | 99.0 | 1312 | 98.4 | 96 | 787 | 98.8 | 98.5 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670 | 88.0 | 99.0 | 1139 | 98.3 | 93 | 684 | 98.7 | 98.4 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue | 89.6 | 99.0 | 1146 | 98.3 | 95 | 688 | 98.8 | 97.3 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670 | 90.6 | 99.0 | 1138 | 98.3 | 94 | 683 | 98.1 | 97.9 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 1145 | 98.2 | 94 | 687 | 97.6 | 97.4 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670 | 88.9 | 99.0 | 1169 | 98.2 | 93 | 701 | 98.5 | 97.8 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670 | 88.0 | 99.0 | 1207 | 98.2 | 94 | 724 | 98.7 | 98.1 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 898 | 98.1 | 87 | 539 | 98.6 | 94.7 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+deep_red_670+far_red | 90.5 | 99.0 | 891 | 98.1 | 94 | 535 | 97.9 | 92.4 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue | 89.6 | 99.0 | 1312 | 98.1 | 97 | 789 | 98.1 | 97.8 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670 | 90.6 | 99.0 | 1205 | 98.0 | 94 | 723 | 98.3 | 98.2 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425 | 87.9 | 99.0 | 1169 | 98.0 | 95 | 701 | 98.5 | 98.2 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+far_red | 91.5 | 99.0 | 1080 | 98.0 | 91 | 648 | 98.3 | 97.9 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+far_red | 88.8 | 99.0 | 1169 | 98.0 | 97 | 701 | 98.5 | 98.2 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 1078 | 97.9 | 92 | 647 | 97.7 | 97.5 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+far_red | 90.5 | 99.0 | 1080 | 97.9 | 91 | 648 | 98.6 | 98.6 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue | 89.6 | 99.0 | 1079 | 97.8 | 91 | 652 | 98.7 | 98.5 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 829 | 97.8 | 89 | 498 | 98.6 | 92.4 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670 | 88.9 | 99.0 | 1140 | 97.8 | 94 | 684 | 98.6 | 98.1 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 891 | 97.8 | 94 | 535 | 98.5 | 92.3 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+far_red | 90.5 | 99.0 | 1152 | 97.7 | 94 | 691 | 98.4 | 95.3 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+deep_red_670+far_red | 88.8 | 99.0 | 1169 | 97.7 | 90 | 722 | 97.7 | 97.9 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 958 | 97.7 | 87 | 575 | 98.4 | 96.0 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue | 89.6 | 99.0 | 1151 | 97.7 | 94 | 691 | 97.9 | 95.2 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+deep_red_670+far_red | 88.8 | 99.0 | 1141 | 97.6 | 94 | 684 | 98.6 | 98.3 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670 | 88.9 | 99.0 | 1048 | 97.6 | 95 | 629 | 97.6 | 96.0 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+deep_red_670+far_red | 91.4 | 99.0 | 892 | 97.6 | 96 | 535 | 97.9 | 92.4 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670 | 86.3 | 99.0 | 1169 | 97.6 | 97 | 751 | 98.3 | 97.8 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+far_red | 91.4 | 99.0 | 1048 | 97.6 | 95 | 657 | 97.5 | 95.3 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670 | 88.0 | 99.0 | 1184 | 97.6 | 94 | 717 | 98.7 | 96.0 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+far_red | 91.4 | 99.0 | 959 | 97.6 | 86 | 576 | 97.5 | 96.0 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 958 | 97.5 | 86 | 575 | 97.7 | 95.8 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+deep_red_670+far_red | 88.8 | 99.0 | 1048 | 97.5 | 95 | 634 | 98.0 | 96.0 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+far_red | 91.5 | 99.0 | 1148 | 97.5 | 91 | 689 | 98.3 | 97.2 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+far_red | 90.5 | 99.0 | 959 | 97.4 | 86 | 575 | 98.4 | 96.0 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+far_red | 91.4 | 99.0 | 1169 | 97.4 | 96 | 702 | 97.8 | 97.1 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670 | 88.9 | 99.0 | 1169 | 97.3 | 98 | 701 | 97.6 | 96.9 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670 | 90.6 | 99.0 | 1184 | 97.3 | 93 | 710 | 98.4 | 95.8 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 891 | 97.3 | 93 | 534 | 97.8 | 92.3 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 1152 | 97.1 | 94 | 691 | 97.9 | 95.2 | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+deep_red_670+far_red | 91.4 | 99.0 | 1169 | 97.0 | 95 | 724 | 96.7 | 96.9 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+deep_red_670+far_red | 91.4 | 99.0 | 1139 | 97.0 | 93 | 684 | 96.8 | 97.0 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 864 | 96.7 | 96 | 518 | 96.9 | 94.0 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+deep_red_670+far_red | 90.5 | 99.0 | 864 | 96.7 | 91 | 518 | 96.8 | 94.1 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+deep_red_670+far_red | 91.5 | 99.0 | 865 | 96.7 | 96 | 519 | 96.8 | 94.1 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 794 | 96.7 | 89 | 476 | 95.8 | nan | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 862 | 96.6 | 97 | 517 | 96.8 | 94.0 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+deep_red_670+far_red | 91.4 | 99.0 | 1048 | 96.5 | 94 | 657 | 96.6 | 95.8 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+far_red | 82.6 | 99.0 | 1312 | 94.6 | 96 | 811 | 93.6 | 93.9 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670 | 80.3 | 99.0 | 1312 | 94.6 | 97 | 791 | 93.8 | 94.0 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 602 | 94.5 | 94 | 361 | 93.9 | nan | 0.42 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+deep_red_670+far_red | 82.6 | 99.0 | 1204 | 94.3 | 92 | 722 | 94.9 | 94.0 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+deep_red_670+far_red | 82.6 | 99.0 | 1137 | 94.0 | 89 | 682 | 93.9 | 94.4 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+deep_red_670+far_red | 82.6 | 99.0 | 1184 | 93.7 | 93 | 710 | 94.9 | 94.1 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+deep_red_670+far_red | 80.9 | 99.0 | 1169 | 93.7 | 94 | 708 | 93.2 | 93.2 | 0.32 |

## Bin spread (20 random draws within each LED's wavelength bins, 5th-95th percentile)

| board | visible % | max lm | Rf min | R9 min |
|---|---|---|---|---|
| best fidelity | 91.9–93.1 | 821–879 | 96.9–98.5 | 68–95 |
| brightest | 84.5–87.7 | 1231–1336 | 97.2–98.6 | 87–97 |
| best gamut | 91.9–93.1 | 885–938 | 97.7–98.6 | 85–96 |
| balanced | 91.7–93.2 | 887–963 | 97.5–98.6 | 85–97 |
| best smooth | 87.5–92.1 | 835–955 | 97.3–98.6 | 90–98 |
| current7 plus one | 88.7–90.5 | 1091–1223 | 96.7–98.5 | 82–97 |
