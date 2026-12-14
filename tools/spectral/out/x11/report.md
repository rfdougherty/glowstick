# 11-LED selection

1365 combinations of 11 from: royal_blue, blue, cyan, green, lime, amber, pc_amber, red_orange, red, deep_red, violet_405, violet_425, sky_blue, deep_red_670, far_red. Drive 700 mA each. White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least 60% of the brightest white the board can make at each; the *≥500/800 lm* columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, *lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of the best such board, then the largest gamut.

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
| best fidelity | royal_blue+cyan+green+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 92.4 | 98.7 | 836 | 98.9 | 95 | 502 | 98.8 | 90.3 | 0.24 |
| brightest | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue | 80.1 | 98.8 | 1312 | 96.2 | 91 | 791 | 96.7 | 96.2 | 0.44 |
| best gamut | royal_blue+blue+cyan+green+amber+pc_amber+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 570 | 96.6 | 78 | 342 | 90.7 | nan | 0.38 |
| balanced | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 926 | 98.3 | 98 | 556 | 98.1 | 95.3 | 0.35 |
| best smooth | royal_blue+blue+cyan+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 91.2 | 96.3 | 801 | 98.7 | 91 | 481 | 98.7 | 76.0 | 0.22 |
| current7 plus one | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue | 87.0 | 99.0 | 1146 | 98.6 | 95 | 687 | 98.7 | 97.3 | 0.35 |

## Pareto front: gamut vs Rf

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+cyan+green+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 92.4 | 98.7 | 836 | 98.9 | 95 | 502 | 98.8 | 90.3 | 0.24 |
|  | royal_blue+cyan+green+lime+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+far_red | 92.4 | 98.7 | 860 | 98.8 | 91 | 516 | 98.7 | 90.5 | 0.31 |
|  | royal_blue+cyan+green+lime+pc_amber+red_orange+violet_405+violet_425+sky_blue+deep_red_670+far_red | 92.4 | 98.7 | 908 | 98.8 | 94 | 595 | 98.7 | 95.3 | 0.27 |
|  | royal_blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red | 92.4 | 98.7 | 928 | 98.7 | 98 | 557 | 98.1 | 94.9 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 926 | 98.3 | 98 | 556 | 98.1 | 95.3 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 557 | 98.0 | 92 | 334 | 93.1 | nan | 0.32 |
|  | royal_blue+blue+cyan+green+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 431 | 97.6 | 87 | 312 | nan | nan | nan |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 765 | 97.1 | 79 | 459 | 97.1 | nan | 0.40 |
|  | royal_blue+blue+cyan+green+amber+pc_amber+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 570 | 96.6 | 78 | 342 | 90.7 | nan | 0.38 |
|  | royal_blue+blue+cyan+green+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 592 | 95.9 | 84 | 355 | 94.4 | nan | 0.40 |
|  | royal_blue+blue+cyan+green+amber+pc_amber+red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 770 | 92.4 | 54 | 462 | 93.6 | nan | 0.45 |

## Pareto front: brightness vs Rf (≥500 lm)

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_425+sky_blue+far_red | 90.5 | 99.0 | 927 | 98.5 | 97 | 556 | 98.9 | 95.4 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+violet_425+sky_blue+deep_red_670 | 88.0 | 99.0 | 1163 | 97.8 | 89 | 698 | 98.9 | 95.7 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+deep_red+violet_425+sky_blue | 87.0 | 99.0 | 1180 | 97.5 | 95 | 708 | 98.7 | 95.3 | 0.34 |
|  | royal_blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670 | 87.3 | 98.7 | 1205 | 98.5 | 95 | 724 | 98.7 | 98.5 | 0.31 |
|  | blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue+deep_red_670 | 87.7 | 98.9 | 1305 | 97.1 | 98 | 783 | 97.2 | 97.2 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue | 80.1 | 98.8 | 1312 | 96.2 | 91 | 791 | 96.7 | 96.2 | 0.44 |

## Current 7 + one more LED

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue | 87.0 | 99.0 | 1146 | 98.6 | 95 | 687 | 98.7 | 97.3 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+far_red | 88.8 | 99.0 | 1080 | 98.6 | 91 | 648 | 97.7 | 98.0 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+deep_red_670 | 86.3 | 99.0 | 1139 | 98.3 | 94 | 684 | 98.4 | 97.3 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue | 89.6 | 99.0 | 828 | 98.3 | 90 | 516 | 98.5 | 92.3 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue | 87.0 | 99.0 | 1078 | 98.2 | 91 | 647 | 98.6 | 98.3 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+far_red | 90.5 | 99.0 | 828 | 98.2 | 90 | 497 | 98.2 | 92.4 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue | 89.6 | 99.0 | 897 | 98.1 | 88 | 538 | 98.4 | 94.5 | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+deep_red_670 | 88.0 | 99.0 | 890 | 98.1 | 93 | 534 | 97.8 | 92.3 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+far_red | 90.5 | 99.0 | 897 | 98.0 | 87 | 538 | 98.4 | 94.7 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425 | 87.9 | 99.0 | 1079 | 98.0 | 90 | 647 | 98.5 | 98.2 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425 | 87.9 | 99.0 | 1146 | 98.0 | 94 | 688 | 98.6 | 97.0 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425 | 85.4 | 99.0 | 1169 | 98.0 | 94 | 751 | 98.5 | 98.1 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue | 89.6 | 99.0 | 1144 | 97.9 | 95 | 686 | 97.9 | 97.2 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+deep_red_670 | 88.9 | 99.0 | 1138 | 97.8 | 95 | 683 | 97.8 | 97.0 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue | 89.6 | 99.0 | 1077 | 97.8 | 92 | 646 | 97.9 | 97.7 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue | 87.0 | 99.0 | 1151 | 97.7 | 94 | 690 | 98.3 | 95.2 | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+far_red | 91.4 | 99.0 | 898 | 97.7 | 87 | 539 | 97.8 | 94.7 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+deep_red_670+far_red | 88.8 | 99.0 | 959 | 97.7 | 86 | 575 | 97.5 | 96.0 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+far_red | 88.8 | 99.0 | 1147 | 97.7 | 95 | 688 | 96.6 | 97.2 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 827 | 97.7 | 90 | 496 | 97.5 | 92.3 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+deep_red_670 | 86.3 | 99.0 | 1048 | 97.6 | 95 | 657 | 97.6 | 96.0 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+deep_red_670 | 88.9 | 99.0 | 891 | 97.6 | 96 | 543 | 97.6 | 92.3 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+deep_red_670+far_red | 88.8 | 99.0 | 891 | 97.6 | 96 | 535 | 98.1 | 92.4 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670 | 90.6 | 99.0 | 957 | 97.5 | 86 | 574 | 97.1 | 95.8 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425 | 87.9 | 99.0 | 1048 | 97.5 | 95 | 633 | 98.4 | 95.2 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 897 | 97.5 | 88 | 538 | 97.4 | 94.5 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+deep_red_670 | 88.9 | 99.0 | 1169 | 97.4 | 95 | 702 | 97.8 | 97.0 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+far_red | 91.4 | 99.0 | 1145 | 97.4 | 95 | 687 | 97.4 | 96.9 | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+deep_red_670 | 86.3 | 99.0 | 1169 | 97.3 | 94 | 724 | 98.3 | 97.7 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+far_red | 91.4 | 99.0 | 1078 | 97.3 | 91 | 647 | 96.7 | 96.9 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+far_red | 91.4 | 99.0 | 829 | 97.3 | 94 | 498 | 98.2 | 92.4 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405 | 87.9 | 99.0 | 1169 | 97.2 | 97 | 717 | 97.7 | 97.0 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+far_red | 91.4 | 99.0 | 1048 | 97.0 | 96 | 629 | 96.2 | 95.2 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+deep_red_670 | 90.6 | 99.0 | 889 | 96.9 | 93 | 534 | 97.8 | 92.3 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue | 89.6 | 99.0 | 1151 | 96.9 | 94 | 691 | 98.0 | 95.1 | 0.39 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+deep_red_670+far_red | 91.4 | 99.0 | 958 | 96.9 | 86 | 575 | 96.3 | 95.8 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670 | 88.0 | 99.0 | 957 | 96.9 | 80 | 574 | 98.6 | 96.0 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+far_red | 88.8 | 99.0 | 1048 | 96.8 | 86 | 657 | 97.9 | 95.3 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+deep_red_670 | 88.9 | 99.0 | 958 | 96.8 | 86 | 575 | 98.2 | 96.0 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+deep_red_670 | 88.0 | 99.0 | 862 | 96.7 | 96 | 517 | 96.8 | 94.0 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+deep_red_670 | 88.9 | 99.0 | 864 | 96.7 | 96 | 518 | 96.8 | 94.0 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+deep_red_670+far_red | 88.8 | 99.0 | 864 | 96.7 | 96 | 518 | 96.8 | 94.1 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+far_red | 90.5 | 99.0 | 793 | 96.7 | 89 | 476 | 95.8 | nan | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+far_red | 91.5 | 99.0 | 794 | 96.7 | 88 | 476 | 95.8 | nan | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+deep_red_670 | 90.6 | 99.0 | 861 | 96.6 | 97 | 517 | 96.8 | 93.9 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+deep_red_670+far_red | 91.4 | 99.0 | 891 | 96.6 | 90 | 534 | 97.6 | 92.3 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 792 | 96.6 | 90 | 475 | 95.7 | nan | 0.36 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+deep_red_670+far_red | 91.4 | 99.0 | 862 | 96.5 | 96 | 517 | 96.7 | 94.0 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue | 89.6 | 99.0 | 792 | 96.5 | 87 | 475 | 95.4 | nan | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+deep_red_670 | 88.9 | 99.0 | 1048 | 96.4 | 95 | 657 | 96.1 | 95.8 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+sky_blue+deep_red_670+far_red | 82.6 | 99.0 | 858 | 94.9 | 95 | 515 | 94.8 | 93.3 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 522 | 94.8 | 95 | 313 | 78.3 | nan | 0.45 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+deep_red_670 | 80.3 | 99.0 | 1203 | 94.5 | 92 | 722 | 94.1 | 94.7 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 601 | 94.5 | 94 | 360 | 93.9 | nan | 0.45 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_425+sky_blue+deep_red_670+far_red | 90.5 | 99.0 | 601 | 94.5 | 93 | 361 | 93.9 | nan | 0.44 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+deep_red_670+far_red | 91.4 | 99.0 | 602 | 94.5 | 89 | 361 | 93.9 | nan | 0.43 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue | 79.3 | 99.0 | 1312 | 94.5 | 96 | 788 | 95.0 | 93.9 | 0.40 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 601 | 94.4 | 92 | 361 | 93.9 | nan | 0.46 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+far_red | 82.6 | 99.0 | 1151 | 94.3 | 94 | 690 | 94.5 | 93.8 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+deep_red_670+far_red | 80.9 | 99.0 | 1169 | 94.2 | 89 | 718 | 94.3 | 93.3 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+far_red | 82.6 | 99.0 | 1075 | 94.1 | 88 | 645 | 93.5 | 94.2 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+deep_red_670+far_red | 80.9 | 99.0 | 1048 | 94.1 | 93 | 630 | 94.1 | 93.5 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+far_red | 82.6 | 99.0 | 1143 | 94.0 | 87 | 686 | 94.4 | 93.5 | 0.38 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+sky_blue+deep_red_670+far_red | 82.6 | 99.0 | 888 | 94.0 | 91 | 533 | 93.9 | 91.9 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+deep_red_670 | 80.3 | 99.0 | 1135 | 94.0 | 89 | 681 | 94.5 | 94.4 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+deep_red_670 | 78.6 | 99.0 | 1169 | 93.9 | 97 | 702 | 94.0 | 93.2 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+deep_red_670 | 80.2 | 99.0 | 1184 | 93.7 | 93 | 710 | 94.8 | 94.1 | 0.35 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+deep_red_670+far_red | 80.9 | 99.0 | 1137 | 93.6 | 87 | 682 | 93.6 | 93.7 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+far_red | 80.9 | 99.0 | 1169 | 93.6 | 94 | 727 | 92.7 | 93.4 | 0.37 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+sky_blue+deep_red_670+far_red | 82.6 | 99.0 | 955 | 92.8 | 85 | 573 | 94.4 | 93.9 | 0.35 |

## Bin spread (20 random draws within each LED's wavelength bins, 5th-95th percentile)

| board | visible % | max lm | Rf min | R9 min |
|---|---|---|---|---|
| best fidelity | 91.4–92.6 | 832–883 | 96.8–98.5 | 67–97 |
| brightest | 78.3–86.4 | 1247–1329 | 95.2–98.3 | 85–97 |
| best gamut | 91.9–93.1 | 540–612 | 89.6–97.0 | 57–83 |
| balanced | 92.0–93.1 | 865–977 | 96.6–98.2 | 74–97 |
| best smooth | 87.7–91.7 | 778–835 | 96.8–98.6 | 77–97 |
| current7 plus one | 85.2–88.7 | 1098–1199 | 96.9–98.4 | 71–97 |
