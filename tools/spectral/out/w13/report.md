# 13-LED selection

2380 combinations of 13 from: royal_blue, blue, cyan, green, lime, amber, pc_amber, red_orange, red, deep_red, violet_405, violet_425, sky_blue, deep_red_670, far_red, white_2700, white_4000. Drive 700 mA each. White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least 60% of the brightest white the board can make at each; the *≥500/800 lm* columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, *lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of the best such board, then the largest gamut.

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
| white_2700 | SST-20-WH27-A2-B4272 | 205 | 792 | Luminus SST-20-WH Gen 2 PDS-003367 Rev 06 (p2, p6, p8) |
| white_4000 | SST-20-WH40-A2-B7402 | 243 | 887 | Luminus SST-20-WH Gen 2 PDS-003367 Rev 06 (p2, p6, p8) |

Gamut corners made by LEDs with almost no lumens (violet, far-red) are real but dim colours.

## Picks

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
| current 7 | current7: royal_blue+blue+cyan+green+lime+amber+deep_red | 77.7 | 99.0 | 503 | 93.5 | 86 | 307 | 76.8 | nan | 0.54 |
| best fidelity | royal_blue+blue+cyan+green+lime+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 842 | 99.0 | 98 | 505 | 98.7 | 96.2 | 0.17 |
| brightest | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue+white_2700+white_4000 | 80.1 | 98.8 | 1695 | 97.1 | 97 | 1018 | 97.4 | 97.2 | 0.28 |
| best gamut | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1004 | 98.9 | 97 | 602 | 99.0 | 93.5 | 0.22 |
| balanced | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 1080 | 98.5 | 91 | 648 | 98.6 | 98.5 | 0.29 |
| best smooth | royal_blue+blue+cyan+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 91.2 | 96.3 | 1217 | 98.7 | 96 | 730 | 98.7 | 98.8 | 0.16 |
| current7 plus one | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1004 | 98.9 | 97 | 602 | 99.0 | 93.5 | 0.22 |

## Pareto front: gamut vs Rf

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 899 | 99.0 | 98 | 540 | 99.0 | 98.5 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 842 | 99.0 | 98 | 505 | 98.7 | 96.2 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1004 | 98.9 | 97 | 602 | 99.0 | 93.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 1148 | 98.7 | 95 | 689 | 98.4 | 97.5 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 1080 | 98.5 | 91 | 648 | 98.6 | 98.5 | 0.29 |
|  | royal_blue+blue+cyan+green+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 900 | 94.6 | 72 | 540 | 95.9 | 78.9 | 0.29 |
|  | royal_blue+blue+cyan+green+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 926 | 94.3 | 66 | 556 | 95.9 | 79.3 | 0.29 |
|  | royal_blue+blue+cyan+green+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 926 | 94.3 | 71 | 556 | 95.9 | 79.1 | 0.34 |

## Pareto front: brightness vs Rf (≥500 lm)

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700+white_4000 | 91.2 | 96.3 | 1274 | 98.7 | 97 | 765 | 99.0 | 98.7 | 0.20 |
|  | royal_blue+blue+cyan+lime+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.7 | 96.3 | 1325 | 98.8 | 98 | 795 | 99.0 | 98.8 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1342 | 98.2 | 96 | 805 | 98.9 | 97.8 | 0.21 |
|  | royal_blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 89.9 | 98.7 | 1425 | 98.6 | 97 | 855 | 98.9 | 98.5 | 0.22 |
|  | royal_blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 88.9 | 98.7 | 1495 | 98.7 | 96 | 897 | 98.9 | 98.9 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1581 | 98.2 | 97 | 949 | 98.8 | 98.3 | 0.22 |
|  | royal_blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_4000 | 86.3 | 98.7 | 1587 | 98.4 | 96 | 952 | 98.6 | 98.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_4000 | 87.0 | 99.0 | 1593 | 98.7 | 98 | 960 | 98.6 | 97.6 | 0.25 |
|  | blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_4000 | 86.8 | 98.9 | 1680 | 97.6 | 97 | 1068 | 98.2 | 98.0 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue+white_2700+white_4000 | 80.1 | 98.8 | 1695 | 97.1 | 97 | 1018 | 97.4 | 97.2 | 0.28 |

## Current 7 + one more LED

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1004 | 98.9 | 97 | 602 | 99.0 | 93.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+white_4000 | 89.6 | 99.0 | 1286 | 98.8 | 94 | 772 | 98.7 | 98.4 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1200 | 98.8 | 98 | 720 | 98.9 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1140 | 98.7 | 93 | 684 | 98.9 | 98.0 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+white_2700+white_4000 | 87.0 | 99.0 | 1494 | 98.7 | 95 | 897 | 98.2 | 98.9 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_4000 | 87.0 | 99.0 | 1533 | 98.7 | 96 | 925 | 98.5 | 98.4 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+white_2700 | 89.6 | 99.0 | 1288 | 98.7 | 95 | 773 | 98.3 | 98.6 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 1148 | 98.7 | 95 | 689 | 98.4 | 97.5 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 90.5 | 99.0 | 1097 | 98.6 | 95 | 658 | 98.4 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1373 | 98.6 | 96 | 824 | 98.5 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_2700 | 88.0 | 99.0 | 1416 | 98.6 | 97 | 849 | 98.9 | 98.2 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_4000 | 93.1 | 99.0 | 1027 | 98.6 | 93 | 616 | 98.8 | 98.5 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+far_red+white_2700 | 90.5 | 99.0 | 1356 | 98.6 | 98 | 814 | 98.6 | 98.5 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+far_red | 90.5 | 99.0 | 1208 | 98.6 | 94 | 725 | 98.1 | 98.4 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_4000 | 88.0 | 99.0 | 1409 | 98.6 | 96 | 845 | 98.5 | 97.8 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700 | 87.0 | 99.0 | 1474 | 98.6 | 97 | 895 | 98.3 | 98.7 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+deep_red_670+white_2700+white_4000 | 86.3 | 99.0 | 1539 | 98.6 | 98 | 933 | 97.9 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1074 | 98.6 | 98 | 644 | 99.0 | 97.6 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+far_red+white_4000 | 88.8 | 99.0 | 1390 | 98.6 | 95 | 842 | 98.2 | 97.6 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+far_red+white_2700+white_4000 | 88.8 | 99.0 | 1496 | 98.6 | 95 | 897 | 98.7 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+far_red | 90.5 | 99.0 | 1141 | 98.6 | 92 | 684 | 98.3 | 98.5 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+far_red | 90.5 | 99.0 | 1312 | 98.6 | 97 | 787 | 98.4 | 98.7 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1308 | 98.6 | 96 | 785 | 97.8 | 98.0 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1305 | 98.5 | 97 | 783 | 98.6 | 98.4 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1308 | 98.5 | 96 | 785 | 98.3 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700 | 91.5 | 99.0 | 1075 | 98.5 | 97 | 645 | 98.3 | 97.6 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 1080 | 98.5 | 91 | 648 | 98.6 | 98.5 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 90.5 | 99.0 | 1074 | 98.5 | 97 | 644 | 97.8 | 97.6 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1270 | 98.5 | 97 | 762 | 98.8 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+far_red+white_2700 | 90.5 | 99.0 | 1289 | 98.5 | 95 | 773 | 98.6 | 98.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1200 | 98.5 | 98 | 720 | 98.8 | 97.8 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+white_2700+white_4000 | 85.4 | 99.0 | 1539 | 98.5 | 97 | 924 | 98.4 | 98.1 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670 | 88.9 | 99.0 | 1169 | 98.5 | 98 | 702 | 98.7 | 97.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue | 89.6 | 99.0 | 1312 | 98.5 | 97 | 791 | 98.8 | 98.2 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_4000 | 88.9 | 99.0 | 1390 | 98.5 | 98 | 849 | 98.0 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1271 | 98.4 | 99 | 763 | 98.8 | 98.4 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1201 | 98.4 | 99 | 721 | 98.1 | 98.5 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 892 | 98.4 | 94 | 535 | 98.0 | 92.4 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1073 | 98.4 | 97 | 644 | 98.4 | 97.4 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1040 | 98.4 | 95 | 624 | 98.5 | 97.9 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_2700 | 89.6 | 99.0 | 1355 | 98.4 | 98 | 813 | 98.3 | 98.4 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+far_red+white_4000 | 90.5 | 99.0 | 1364 | 98.4 | 95 | 818 | 98.4 | 98.1 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+far_red | 93.1 | 99.0 | 1312 | 98.4 | 98 | 787 | 97.5 | 97.9 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_4000 | 87.0 | 99.0 | 1572 | 98.4 | 97 | 943 | 98.5 | 98.2 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+far_red+white_2700 | 91.5 | 99.0 | 1290 | 98.3 | 95 | 774 | 97.9 | 97.8 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_4000 | 88.0 | 99.0 | 1413 | 98.3 | 97 | 863 | 98.5 | 98.3 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+white_2700+white_4000 | 87.9 | 99.0 | 1539 | 98.3 | 96 | 923 | 98.5 | 98.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+deep_red_670+far_red+white_2700 | 88.8 | 99.0 | 1328 | 98.3 | 96 | 797 | 98.8 | 98.5 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1207 | 98.3 | 94 | 724 | 98.9 | 98.5 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1096 | 98.3 | 95 | 758 | 98.6 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700 | 88.0 | 99.0 | 1349 | 98.3 | 96 | 809 | 98.9 | 98.2 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1288 | 98.3 | 95 | 773 | 98.5 | 98.2 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+deep_red_670+far_red+white_4000 | 88.8 | 99.0 | 1348 | 98.3 | 94 | 809 | 97.7 | 98.4 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+far_red+white_2700 | 88.8 | 99.0 | 1331 | 98.3 | 98 | 823 | 97.8 | 98.5 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_2700 | 89.6 | 99.0 | 1352 | 98.3 | 95 | 811 | 98.4 | 97.8 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1306 | 98.3 | 97 | 784 | 98.5 | 97.6 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_4000 | 89.6 | 99.0 | 1353 | 98.3 | 95 | 812 | 98.7 | 98.7 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+far_red+white_4000 | 91.4 | 99.0 | 1268 | 98.3 | 97 | 761 | 98.5 | 97.9 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+deep_red_670+far_red+white_2700+white_4000 | 88.8 | 99.0 | 1271 | 98.3 | 98 | 763 | 97.7 | 98.1 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+white_2700+white_4000 | 87.0 | 99.0 | 1561 | 98.3 | 96 | 937 | 98.5 | 98.4 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_4000 | 88.0 | 99.0 | 1346 | 98.3 | 95 | 808 | 98.1 | 98.4 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1346 | 98.3 | 95 | 808 | 97.5 | 97.9 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+white_4000 | 86.3 | 99.0 | 1390 | 98.2 | 98 | 895 | 98.2 | 97.8 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+deep_red_670+far_red+white_4000 | 88.8 | 99.0 | 1390 | 98.2 | 96 | 834 | 98.0 | 97.8 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+far_red+white_2700+white_4000 | 91.5 | 99.0 | 1201 | 98.2 | 94 | 721 | 98.6 | 98.4 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red+white_4000 | 93.1 | 99.0 | 1099 | 98.2 | 95 | 660 | 98.4 | 97.9 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+far_red+white_4000 | 93.1 | 99.0 | 1353 | 98.2 | 97 | 812 | 98.4 | 98.1 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1355 | 98.2 | 97 | 813 | 98.1 | 97.8 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1270 | 98.2 | 98 | 762 | 98.5 | 98.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_4000 | 89.6 | 99.0 | 1363 | 98.2 | 96 | 818 | 98.4 | 98.1 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+far_red+white_4000 | 90.5 | 99.0 | 1286 | 98.2 | 93 | 772 | 98.6 | 98.3 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1561 | 98.1 | 98 | 937 | 98.1 | 98.1 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+far_red+white_4000 | 93.1 | 99.0 | 1286 | 98.1 | 94 | 772 | 97.6 | 98.1 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+white_2700 | 88.9 | 99.0 | 1328 | 98.1 | 93 | 797 | 98.7 | 97.8 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+far_red+white_4000 | 90.5 | 99.0 | 1354 | 98.1 | 97 | 812 | 98.4 | 98.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1139 | 98.1 | 94 | 684 | 97.6 | 97.8 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1207 | 98.1 | 94 | 724 | 98.2 | 98.1 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+deep_red_670+far_red+white_2700 | 88.8 | 99.0 | 1331 | 98.1 | 95 | 799 | 98.7 | 98.4 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+deep_red_670+white_2700+white_4000 | 86.3 | 99.0 | 1539 | 98.1 | 96 | 924 | 98.1 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 90.5 | 99.0 | 1165 | 98.1 | 94 | 699 | 98.5 | 98.2 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1167 | 98.1 | 92 | 700 | 97.6 | 98.0 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1165 | 98.1 | 94 | 699 | 98.0 | 98.6 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_2700 | 88.9 | 99.0 | 1331 | 98.1 | 92 | 811 | 98.7 | 98.1 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1409 | 98.1 | 97 | 851 | 98.1 | 97.7 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+white_2700 | 86.3 | 99.0 | 1331 | 98.1 | 95 | 798 | 98.7 | 98.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+deep_red_670+far_red+white_2700+white_4000 | 88.8 | 99.0 | 1374 | 98.1 | 94 | 825 | 98.6 | 98.1 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670 | 90.6 | 99.0 | 1312 | 98.1 | 98 | 807 | 98.5 | 98.1 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+far_red | 91.5 | 99.0 | 1169 | 98.1 | 94 | 725 | 97.7 | 98.1 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1413 | 98.1 | 91 | 848 | 98.2 | 98.0 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1100 | 98.1 | 97 | 660 | 98.9 | 98.2 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+deep_red_670+white_2700+white_4000 | 86.3 | 99.0 | 1430 | 98.1 | 98 | 858 | 98.5 | 97.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1309 | 98.1 | 95 | 786 | 97.1 | 97.1 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1100 | 98.1 | 96 | 660 | 97.8 | 98.0 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+white_2700 | 89.6 | 99.0 | 1474 | 98.1 | 97 | 888 | 98.4 | 98.2 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 90.5 | 99.0 | 1100 | 98.0 | 95 | 660 | 98.7 | 98.0 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1352 | 98.0 | 97 | 812 | 98.3 | 97.3 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red+white_4000 | 93.1 | 99.0 | 991 | 98.0 | 96 | 595 | 98.3 | 91.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1415 | 98.0 | 97 | 849 | 98.3 | 97.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700 | 88.0 | 99.0 | 1352 | 98.0 | 96 | 811 | 98.9 | 98.0 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1107 | 98.0 | 93 | 664 | 98.9 | 97.9 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+deep_red_670+far_red+white_2700 | 88.8 | 99.0 | 1209 | 98.0 | 95 | 727 | 97.4 | 98.0 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1166 | 98.0 | 94 | 699 | 97.5 | 97.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+white_2700+white_4000 | 87.9 | 99.0 | 1495 | 98.0 | 95 | 897 | 98.4 | 98.0 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+deep_red_670+far_red+white_2700+white_4000 | 88.8 | 99.0 | 1307 | 98.0 | 98 | 784 | 98.1 | 97.7 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+far_red+white_2700+white_4000 | 88.8 | 99.0 | 1539 | 98.0 | 91 | 924 | 98.5 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1236 | 97.9 | 91 | 741 | 98.7 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+far_red | 91.5 | 99.0 | 1169 | 97.9 | 98 | 701 | 97.7 | 98.2 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670 | 88.0 | 99.0 | 1312 | 97.9 | 97 | 811 | 98.7 | 98.6 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+far_red+white_2700 | 91.5 | 99.0 | 1331 | 97.9 | 97 | 799 | 98.6 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+white_4000 | 87.9 | 99.0 | 1390 | 97.9 | 95 | 895 | 98.2 | 98.1 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+far_red+white_2700 | 90.5 | 99.0 | 1352 | 97.9 | 96 | 811 | 98.3 | 98.0 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1494 | 97.9 | 93 | 896 | 97.9 | 97.4 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1167 | 97.9 | 92 | 700 | 99.0 | 98.0 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1235 | 97.8 | 95 | 741 | 98.2 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 864 | 97.8 | 98 | 518 | 97.9 | 93.2 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+far_red+white_4000 | 93.1 | 99.0 | 1364 | 97.8 | 97 | 819 | 97.3 | 98.2 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1061 | 97.8 | 98 | 636 | 98.3 | 97.0 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+white_2700 | 87.9 | 99.0 | 1331 | 97.8 | 98 | 824 | 98.5 | 98.1 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 1152 | 97.8 | 93 | 691 | 98.3 | 95.3 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1062 | 97.8 | 96 | 637 | 98.3 | 96.9 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+far_red+white_4000 | 91.5 | 99.0 | 1354 | 97.8 | 96 | 813 | 97.9 | 98.4 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+deep_red_670+far_red+white_4000 | 91.5 | 99.0 | 1062 | 97.8 | 93 | 637 | 98.1 | 97.0 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+deep_red_670+far_red+white_4000 | 91.4 | 99.0 | 1390 | 97.8 | 98 | 849 | 97.3 | 97.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1347 | 97.8 | 96 | 808 | 98.0 | 97.8 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+deep_red_670+far_red+white_4000 | 88.8 | 99.0 | 1268 | 97.8 | 94 | 764 | 98.7 | 97.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+deep_red_670+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1272 | 97.8 | 98 | 763 | 97.4 | 97.8 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1539 | 97.7 | 96 | 923 | 97.9 | 97.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1374 | 97.7 | 96 | 824 | 98.3 | 98.3 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+deep_red_670+far_red+white_2700 | 91.4 | 99.0 | 1328 | 97.7 | 97 | 809 | 97.1 | 97.2 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1352 | 97.7 | 97 | 811 | 98.3 | 97.9 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+white_4000 | 89.6 | 99.0 | 1533 | 97.7 | 95 | 920 | 98.5 | 97.5 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+far_red | 91.5 | 99.0 | 1142 | 97.7 | 91 | 685 | 98.4 | 98.2 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1097 | 97.7 | 94 | 658 | 97.2 | 97.5 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1430 | 97.7 | 98 | 858 | 96.3 | 97.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1539 | 97.7 | 95 | 924 | 97.8 | 97.8 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+white_4000 | 88.9 | 99.0 | 1390 | 97.7 | 96 | 839 | 97.8 | 97.5 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+deep_red_670+far_red+white_2700 | 91.4 | 99.0 | 1331 | 97.6 | 97 | 798 | 97.9 | 97.7 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+far_red+white_4000 | 91.5 | 99.0 | 1287 | 97.6 | 93 | 772 | 98.7 | 98.1 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 812 | 97.6 | 97 | 487 | 97.6 | 94.1 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+far_red+white_2700 | 91.4 | 99.0 | 1331 | 97.6 | 98 | 799 | 97.1 | 97.8 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+far_red | 90.5 | 99.0 | 1184 | 97.6 | 91 | 715 | 98.5 | 96.0 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 90.5 | 99.0 | 1168 | 97.6 | 92 | 701 | 97.7 | 98.1 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1005 | 97.6 | 97 | 603 | 97.9 | 97.0 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 90.5 | 99.0 | 1061 | 97.6 | 97 | 637 | 98.2 | 97.0 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1539 | 97.6 | 98 | 924 | 97.8 | 97.7 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1008 | 97.6 | 97 | 605 | 97.9 | 97.0 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+far_red+white_2700+white_4000 | 88.8 | 99.0 | 1430 | 97.6 | 96 | 858 | 97.1 | 97.7 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1184 | 97.6 | 94 | 713 | 98.4 | 96.0 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+far_red+white_4000 | 91.4 | 99.0 | 1390 | 97.6 | 96 | 835 | 98.0 | 97.3 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+deep_red_670+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1307 | 97.6 | 98 | 784 | 98.0 | 97.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1495 | 97.5 | 97 | 897 | 97.8 | 97.5 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700 | 91.4 | 99.0 | 1168 | 97.5 | 93 | 701 | 96.8 | 97.3 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1309 | 97.5 | 93 | 785 | 96.8 | 97.8 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1237 | 97.5 | 95 | 742 | 98.2 | 97.9 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+deep_red_670+far_red+white_4000 | 91.4 | 99.0 | 1098 | 97.5 | 96 | 659 | 98.3 | 98.1 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 959 | 97.4 | 86 | 576 | 98.0 | 96.0 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1008 | 97.4 | 94 | 605 | 97.7 | 96.8 | 0.18 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+deep_red_670+far_red+white_4000 | 91.4 | 99.0 | 1347 | 97.4 | 96 | 808 | 96.9 | 97.3 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+far_red | 88.8 | 99.0 | 1169 | 97.4 | 96 | 751 | 97.5 | 97.6 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1306 | 97.4 | 94 | 784 | 97.2 | 97.8 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_4000 | 88.9 | 99.0 | 1268 | 97.4 | 95 | 775 | 98.1 | 97.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+far_red+white_4000 | 91.4 | 99.0 | 1166 | 97.4 | 94 | 700 | 97.9 | 97.1 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_2700 | 88.9 | 99.0 | 1209 | 97.4 | 93 | 730 | 98.7 | 97.6 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1184 | 97.4 | 94 | 710 | 98.2 | 95.8 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+white_2700+white_4000 | 87.9 | 99.0 | 1539 | 97.4 | 96 | 1005 | 97.6 | 97.3 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1006 | 97.4 | 98 | 604 | 97.8 | 96.7 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+white_4000 | 88.9 | 99.0 | 1347 | 97.4 | 89 | 808 | 98.4 | 97.7 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+far_red | 91.4 | 99.0 | 1169 | 97.3 | 97 | 751 | 97.5 | 96.9 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+far_red+white_2700 | 91.4 | 99.0 | 1209 | 97.3 | 92 | 764 | 98.2 | 97.7 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+white_2700 | 88.9 | 99.0 | 1331 | 97.3 | 98 | 823 | 97.2 | 97.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1572 | 97.3 | 95 | 943 | 98.2 | 97.3 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1237 | 97.3 | 96 | 742 | 98.2 | 98.0 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+far_red | 91.4 | 99.0 | 1048 | 97.2 | 95 | 657 | 97.6 | 96.0 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700 | 91.4 | 99.0 | 1101 | 97.2 | 97 | 661 | 98.0 | 97.6 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1430 | 97.2 | 96 | 858 | 97.1 | 97.0 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1374 | 97.1 | 95 | 824 | 98.1 | 97.2 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+white_2700+white_4000 | 87.9 | 99.0 | 1430 | 97.0 | 96 | 858 | 98.1 | 97.4 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+deep_red_670+far_red+white_4000 | 91.4 | 99.0 | 1268 | 97.0 | 95 | 761 | 96.8 | 97.2 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+deep_red_670+far_red+white_2700 | 91.4 | 99.0 | 1209 | 97.0 | 95 | 726 | 96.8 | 97.1 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+deep_red_670+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1375 | 96.9 | 92 | 825 | 97.4 | 96.7 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 865 | 96.7 | 96 | 519 | 96.9 | 94.1 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 791 | 96.1 | 95 | 474 | 96.0 | nan | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 82.6 | 99.0 | 1268 | 94.8 | 95 | 761 | 94.9 | 94.5 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+far_red+white_2700 | 82.6 | 99.0 | 1474 | 94.5 | 96 | 884 | 93.9 | 94.2 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+deep_red_670+far_red+white_4000 | 80.9 | 99.0 | 1390 | 94.5 | 95 | 834 | 94.0 | 93.0 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+far_red+white_2700+white_4000 | 82.6 | 99.0 | 1493 | 94.4 | 95 | 896 | 94.6 | 93.8 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+deep_red_670+far_red+white_2700 | 82.6 | 99.0 | 1346 | 94.4 | 96 | 808 | 94.9 | 94.8 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+deep_red_670+white_2700+white_4000 | 80.3 | 99.0 | 1620 | 94.4 | 83 | 972 | 94.4 | 94.5 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+far_red+white_2700+white_4000 | 82.6 | 99.0 | 1560 | 94.3 | 82 | 936 | 94.5 | 94.8 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+far_red+white_2700+white_4000 | 80.9 | 99.0 | 1539 | 94.3 | 97 | 925 | 94.2 | 93.9 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+deep_red_670+far_red+white_2700+white_4000 | 80.9 | 99.0 | 1430 | 94.2 | 96 | 858 | 93.1 | 94.4 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+deep_red_670+far_red+white_4000 | 82.6 | 99.0 | 1412 | 94.2 | 89 | 847 | 94.2 | 93.7 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+deep_red_670+far_red+white_4000 | 82.6 | 99.0 | 1409 | 94.1 | 93 | 851 | 94.2 | 93.7 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+deep_red_670+far_red+white_2700 | 82.6 | 99.0 | 1413 | 94.0 | 95 | 848 | 94.7 | 93.2 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+deep_red_670+white_2700+white_4000 | 78.6 | 99.0 | 1539 | 94.0 | 97 | 941 | 93.5 | 94.0 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+white_2700+white_4000 | 79.3 | 99.0 | 1695 | 94.0 | 93 | 1017 | 95.0 | 93.8 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+far_red+white_4000 | 82.6 | 99.0 | 1533 | 94.0 | 96 | 955 | 94.2 | 94.2 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_2700+white_4000 | 80.2 | 99.0 | 1573 | 94.0 | 98 | 944 | 94.2 | 94.6 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+far_red | 82.6 | 99.0 | 1312 | 94.0 | 95 | 811 | 94.4 | 94.0 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+far_red+white_2700+white_4000 | 82.6 | 99.0 | 1571 | 94.0 | 96 | 942 | 94.2 | 94.4 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_4000 | 80.3 | 99.0 | 1533 | 94.0 | 91 | 920 | 94.9 | 93.9 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+deep_red_670+far_red+white_2700+white_4000 | 80.9 | 99.0 | 1539 | 93.9 | 95 | 923 | 94.1 | 94.1 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+deep_red_670+far_red+white_2700+white_4000 | 80.9 | 99.0 | 1539 | 93.9 | 97 | 924 | 94.6 | 94.4 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+deep_red_670+far_red+white_2700 | 82.6 | 99.0 | 1352 | 93.9 | 93 | 811 | 94.6 | 94.0 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+deep_red_670+white_2700+white_4000 | 80.3 | 99.0 | 1553 | 93.8 | 94 | 932 | 93.3 | 94.6 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+deep_red_670+far_red+white_4000 | 82.6 | 99.0 | 1345 | 93.8 | 89 | 807 | 93.0 | 93.8 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+deep_red_670+far_red+white_2700 | 80.9 | 99.0 | 1331 | 93.7 | 96 | 800 | 94.5 | 93.3 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_2700 | 80.3 | 99.0 | 1474 | 93.6 | 84 | 884 | 94.3 | 94.1 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 82.6 | 99.0 | 1372 | 93.2 | 94 | 823 | 94.1 | 93.9 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 82.6 | 99.0 | 1303 | 93.2 | 89 | 782 | 93.1 | 93.9 | 0.27 |

## Bin spread (20 random draws within each LED's wavelength bins, 5th-95th percentile)

| board | visible % | max lm | Rf min | R9 min |
|---|---|---|---|---|
| best fidelity | 91.9–93.1 | 789–901 | 98.4–98.9 | 93–99 |
| brightest | 78.3–86.4 | 1647–1721 | 96.0–98.2 | 76–97 |
| best gamut | 91.8–93.3 | 956–1049 | 97.2–98.8 | 81–98 |
| balanced | 92.0–93.2 | 1069–1134 | 96.7–98.6 | 82–95 |
| best smooth | 87.7–91.7 | 1144–1258 | 97.7–98.7 | 90–97 |
| current7 plus one | 91.8–93.3 | 956–1049 | 97.2–98.8 | 81–98 |
