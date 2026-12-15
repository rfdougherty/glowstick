# 10-LED selection

3003 combinations of 10 from: royal_blue, blue, cyan, green, lime, amber, pc_amber, red_orange, red, deep_red, violet_405, violet_425, sky_blue, deep_red_670, far_red. Drive 700 mA each. White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least 60% of the brightest white the board can make at each; the *≥500/800 lm* columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, *lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of the best such board, then the largest gamut.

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
| best fidelity | royal_blue+green+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 90.2 | 98.7 | 836 | 98.8 | 92 | 502 | 98.7 | 90.3 | 0.26 |
| brightest | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+sky_blue | 72.8 | 98.8 | 1312 | 93.7 | 96 | 790 | 94.5 | 93.6 | 0.48 |
| best gamut | royal_blue+blue+cyan+green+pc_amber+red_orange+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 617 | 91.7 | 37 | 370 | 87.4 | nan | 0.52 |
| balanced | royal_blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_405+sky_blue+far_red | 92.4 | 98.7 | 926 | 98.5 | 98 | 556 | 98.5 | 94.9 | 0.36 |
| best smooth | royal_blue+blue+cyan+lime+pc_amber+red+violet_405+violet_425+deep_red_670+far_red | 89.6 | 96.3 | 790 | 98.8 | 92 | 476 | 98.7 | nan | 0.23 |
| current7 plus one | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425 | 85.4 | 99.0 | 1078 | 98.5 | 91 | 647 | 98.5 | 97.8 | 0.35 |

## Pareto front: gamut vs Rf

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue | 88.9 | 98.7 | 927 | 98.8 | 98 | 618 | 98.8 | 94.8 | 0.35 |
|  | royal_blue+green+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 90.2 | 98.7 | 836 | 98.8 | 92 | 502 | 98.7 | 90.3 | 0.26 |
|  | royal_blue+cyan+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 90.5 | 96.1 | 801 | 98.6 | 90 | 481 | 98.6 | 76.0 | 0.24 |
|  | royal_blue+cyan+lime+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red | 90.5 | 96.1 | 837 | 98.6 | 98 | 502 | 98.6 | 79.8 | 0.32 |
|  | royal_blue+cyan+green+lime+pc_amber+red+deep_red+violet_405+sky_blue+far_red | 92.4 | 98.7 | 857 | 98.5 | 92 | 514 | 98.5 | 90.5 | 0.35 |
|  | royal_blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_405+sky_blue+far_red | 92.4 | 98.7 | 926 | 98.5 | 98 | 556 | 98.5 | 94.9 | 0.36 |
|  | royal_blue+cyan+green+lime+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red | 92.4 | 98.7 | 557 | 98.0 | 92 | 334 | 93.1 | nan | 0.34 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+deep_red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 554 | 97.9 | 92 | 333 | 92.9 | nan | 0.37 |
|  | royal_blue+blue+cyan+green+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 360 | 97.6 | 88 | 312 | nan | nan | nan |
|  | royal_blue+blue+cyan+green+pc_amber+red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 550 | 95.2 | 84 | 330 | 81.6 | nan | 0.53 |
|  | royal_blue+blue+cyan+green+pc_amber+red_orange+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 617 | 91.7 | 37 | 370 | 87.4 | nan | 0.52 |
|  | royal_blue+blue+cyan+green+amber+pc_amber+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 499 | 79.7 | -71 | 299 | nan | nan | nan |

## Pareto front: brightness vs Rf (≥500 lm)

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+lime+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670 | 86.1 | 96.3 | 910 | 98.5 | 98 | 546 | 98.9 | 79.8 | 0.30 |
|  | royal_blue+blue+cyan+lime+amber+pc_amber+red_orange+violet_425+sky_blue+deep_red_670 | 86.1 | 96.3 | 1029 | 97.2 | 86 | 618 | 98.8 | 87.3 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+violet_425+deep_red_670 | 86.3 | 99.0 | 1068 | 98.3 | 97 | 672 | 98.8 | 95.6 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425 | 85.4 | 99.0 | 1146 | 98.1 | 94 | 687 | 98.7 | 97.0 | 0.36 |
|  | blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+far_red | 88.5 | 98.9 | 1147 | 97.3 | 96 | 688 | 97.3 | 97.0 | 0.38 |
|  | blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+deep_red_670 | 86.1 | 98.9 | 1154 | 97.1 | 99 | 694 | 97.3 | 97.2 | 0.35 |
|  | blue+cyan+green+lime+pc_amber+red_orange+red+violet_425+sky_blue+deep_red_670 | 87.7 | 98.9 | 1163 | 97.2 | 98 | 698 | 97.2 | 95.4 | 0.35 |
|  | blue+cyan+green+lime+pc_amber+red_orange+red+deep_red+violet_425+sky_blue | 86.8 | 98.9 | 1180 | 96.9 | 95 | 708 | 97.0 | 95.1 | 0.40 |
|  | royal_blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue | 79.4 | 98.6 | 1205 | 96.0 | 94 | 724 | 96.7 | 96.0 | 0.45 |
|  | blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue | 79.8 | 98.8 | 1305 | 95.7 | 95 | 783 | 96.1 | 95.7 | 0.49 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+sky_blue | 72.8 | 98.8 | 1312 | 93.7 | 96 | 790 | 94.5 | 93.6 | 0.48 |

## Current 7 + one more LED

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425 | 85.4 | 99.0 | 1078 | 98.5 | 91 | 647 | 98.5 | 97.8 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425 | 85.4 | 99.0 | 1146 | 98.1 | 94 | 687 | 98.7 | 97.0 | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue | 87.0 | 99.0 | 827 | 98.1 | 90 | 516 | 98.3 | 92.3 | 0.39 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue | 87.0 | 99.0 | 896 | 97.8 | 83 | 538 | 98.4 | 94.5 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425 | 87.9 | 99.0 | 828 | 97.8 | 93 | 543 | 97.1 | 92.3 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue | 89.6 | 99.0 | 895 | 97.7 | 88 | 537 | 97.1 | 94.3 | 0.40 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405 | 87.9 | 99.0 | 1144 | 97.7 | 95 | 686 | 97.8 | 96.7 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405 | 87.9 | 99.0 | 1077 | 97.7 | 91 | 646 | 97.8 | 97.4 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+deep_red_670 | 86.3 | 99.0 | 957 | 97.6 | 87 | 574 | 98.2 | 96.0 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425 | 87.9 | 99.0 | 897 | 97.6 | 88 | 538 | 98.0 | 94.5 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+deep_red_670 | 86.3 | 99.0 | 890 | 97.6 | 96 | 543 | 98.0 | 92.3 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+far_red | 88.8 | 99.0 | 828 | 97.5 | 94 | 497 | 98.2 | 92.4 | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425 | 85.3 | 99.0 | 1048 | 97.1 | 95 | 657 | 96.9 | 95.2 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+far_red | 91.4 | 99.0 | 897 | 97.0 | 87 | 538 | 95.7 | 94.5 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue | 89.6 | 99.0 | 826 | 97.0 | 90 | 519 | 97.7 | 92.3 | 0.41 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+far_red | 88.8 | 99.0 | 897 | 97.0 | 87 | 538 | 98.4 | 94.7 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+deep_red_670 | 88.9 | 99.0 | 957 | 96.8 | 86 | 574 | 95.7 | 95.8 | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+far_red | 91.4 | 99.0 | 827 | 96.8 | 94 | 496 | 97.3 | 92.3 | 0.39 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+deep_red_670 | 86.3 | 99.0 | 862 | 96.7 | 96 | 517 | 96.8 | 94.0 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+far_red | 88.8 | 99.0 | 793 | 96.7 | 89 | 476 | 95.8 | nan | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+far_red | 91.4 | 99.0 | 792 | 96.6 | 90 | 475 | 95.7 | nan | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+deep_red_670 | 88.9 | 99.0 | 861 | 96.5 | 92 | 517 | 96.7 | 93.9 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue | 87.0 | 99.0 | 791 | 96.5 | 87 | 475 | 95.4 | nan | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425 | 87.9 | 99.0 | 792 | 96.5 | 87 | 475 | 95.4 | nan | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue | 89.6 | 99.0 | 790 | 96.5 | 89 | 474 | 95.4 | nan | 0.39 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405 | 87.9 | 99.0 | 1048 | 96.3 | 95 | 629 | 96.0 | 95.1 | 0.40 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+deep_red_670 | 88.9 | 99.0 | 889 | 96.1 | 87 | 546 | 96.6 | 92.3 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+sky_blue+deep_red_670 | 80.3 | 99.0 | 857 | 94.9 | 95 | 514 | 94.5 | 93.2 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+sky_blue+far_red | 82.6 | 99.0 | 788 | 94.8 | 93 | 473 | 94.8 | nan | 0.39 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_425+sky_blue+far_red | 90.5 | 99.0 | 518 | 94.8 | 95 | 311 | 78.3 | nan | 0.46 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue | 89.6 | 99.0 | 519 | 94.8 | 95 | 311 | 76.9 | nan | 0.47 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+far_red | 91.4 | 99.0 | 522 | 94.8 | 94 | 313 | 78.3 | nan | 0.45 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 520 | 94.7 | 94 | 312 | 78.3 | nan | 0.49 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+deep_red_670+far_red | 80.9 | 99.0 | 858 | 94.5 | 94 | 515 | 94.3 | 93.3 | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_425+sky_blue+deep_red_670 | 88.0 | 99.0 | 599 | 94.5 | 93 | 360 | 93.9 | nan | 0.46 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+deep_red_670 | 88.9 | 99.0 | 601 | 94.5 | 89 | 360 | 93.9 | nan | 0.45 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_425+deep_red_670+far_red | 88.8 | 99.0 | 601 | 94.5 | 90 | 361 | 93.9 | nan | 0.44 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+far_red | 80.9 | 99.0 | 1143 | 94.5 | 92 | 686 | 93.2 | 93.8 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+sky_blue+deep_red_670 | 90.6 | 99.0 | 600 | 94.5 | 92 | 360 | 93.9 | nan | 0.48 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+deep_red_670+far_red | 91.4 | 99.0 | 601 | 94.4 | 87 | 361 | 93.8 | nan | 0.47 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+deep_red_670 | 78.6 | 99.0 | 1135 | 94.3 | 95 | 681 | 94.6 | 93.7 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+sky_blue+far_red | 82.6 | 99.0 | 823 | 94.2 | 92 | 494 | 93.0 | 91.9 | 0.41 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+far_red | 80.9 | 99.0 | 1075 | 94.1 | 93 | 645 | 93.7 | 94.4 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue | 79.3 | 99.0 | 1074 | 94.0 | 92 | 645 | 94.5 | 94.2 | 0.40 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+sky_blue+deep_red_670 | 80.2 | 99.0 | 887 | 94.0 | 91 | 536 | 93.9 | 91.9 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue | 79.3 | 99.0 | 1149 | 94.0 | 94 | 690 | 94.4 | 94.0 | 0.41 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue | 79.3 | 99.0 | 1141 | 93.8 | 93 | 685 | 93.9 | 94.1 | 0.40 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+sky_blue+deep_red_670+far_red | 82.6 | 99.0 | 597 | 93.7 | 89 | 358 | 93.2 | nan | 0.48 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+deep_red_670+far_red | 80.9 | 99.0 | 888 | 93.5 | 95 | 533 | 92.9 | 91.9 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+far_red | 80.9 | 99.0 | 1048 | 93.4 | 87 | 657 | 94.4 | 93.5 | 0.39 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+deep_red_670 | 78.6 | 99.0 | 1169 | 93.3 | 79 | 722 | 94.3 | 93.3 | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+deep_red_670+far_red | 80.9 | 99.0 | 955 | 93.2 | 75 | 573 | 92.6 | 93.1 | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+sky_blue+far_red | 82.6 | 99.0 | 894 | 93.2 | 76 | 536 | 94.7 | 93.3 | 0.40 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+deep_red_670 | 78.6 | 99.0 | 1048 | 93.1 | 87 | 629 | 92.1 | 93.5 | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red | 77.7 | 99.0 | 1169 | 93.0 | 96 | 751 | 94.0 | 93.7 | 0.40 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+sky_blue+deep_red_670 | 80.2 | 99.0 | 954 | 92.8 | 85 | 572 | 94.5 | 93.4 | 0.38 |

## Bin spread (20 random draws within each LED's wavelength bins, 5th-95th percentile)

| board | visible % | max lm | Rf min | R9 min |
|---|---|---|---|---|
| best fidelity | 89.7–91.2 | 822–866 | 95.4–98.6 | 63–94 |
| brightest | 69.8–79.4 | 1228–1310 | 91.0–95.7 | 74–96 |
| best gamut | 91.5–93.1 | 603–633 | 84.9–93.6 | 19–67 |
| balanced | 91.3–92.4 | 892–993 | 97.1–98.5 | 85–96 |
| best smooth | 86.5–90.2 | 706–795 | 95.3–98.7 | 74–96 |
| current7 plus one | 81.8–86.9 | 1048–1137 | 95.4–98.0 | 80–94 |
