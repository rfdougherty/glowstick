# 14-LED selection

680 combinations of 14 from: royal_blue, blue, cyan, green, lime, amber, pc_amber, red_orange, red, deep_red, violet_405, violet_425, sky_blue, deep_red_670, far_red, white_2700, white_4000. Drive 700 mA each. White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least 60% of the brightest white the board can make at each; the *≥500/800 lm* columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, *lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of the best such board, then the largest gamut.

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
| best fidelity | royal_blue+cyan+green+lime+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 92.4 | 98.7 | 1338 | 99.0 | 98 | 803 | 98.9 | 98.7 | 0.17 |
| brightest | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_4000 | 87.0 | 99.0 | 1695 | 98.4 | 97 | 1049 | 98.8 | 98.7 | 0.25 |
| best gamut | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1374 | 98.9 | 99 | 824 | 99.0 | 98.8 | 0.18 |
| balanced | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 1312 | 98.6 | 97 | 787 | 98.8 | 98.6 | 0.29 |
| best smooth | royal_blue+blue+cyan+green+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1244 | 98.1 | 98 | 746 | 98.8 | 98.7 | 0.16 |
| current7 plus one | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1209 | 98.8 | 94 | 725 | 98.8 | 98.2 | 0.24 |

## Pareto front: gamut vs Rf

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+cyan+green+lime+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 92.4 | 98.7 | 1338 | 99.0 | 98 | 803 | 98.9 | 98.7 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1374 | 98.9 | 99 | 824 | 99.0 | 98.8 | 0.18 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1209 | 98.8 | 94 | 725 | 98.8 | 98.2 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1142 | 98.8 | 93 | 685 | 98.6 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1312 | 98.6 | 99 | 811 | 99.0 | 98.0 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 1312 | 98.6 | 97 | 787 | 98.8 | 98.6 | 0.29 |
|  | royal_blue+blue+cyan+green+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 926 | 94.3 | 71 | 556 | 95.9 | 79.3 | 0.28 |

## Pareto front: brightness vs Rf (≥500 lm)

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+lime+amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 91.2 | 96.3 | 1301 | 98.7 | 95 | 781 | 99.0 | 98.6 | 0.16 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1312 | 98.6 | 99 | 811 | 99.0 | 98.0 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1349 | 98.6 | 95 | 810 | 99.0 | 98.7 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1374 | 98.9 | 99 | 824 | 99.0 | 98.8 | 0.18 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1474 | 98.8 | 98 | 884 | 98.9 | 98.7 | 0.20 |
|  | royal_blue+cyan+green+lime+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 89.9 | 98.7 | 1486 | 98.9 | 98 | 925 | 98.9 | 98.6 | 0.20 |
|  | royal_blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 89.9 | 98.7 | 1587 | 98.5 | 97 | 1019 | 98.9 | 98.9 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1623 | 98.4 | 91 | 982 | 98.8 | 98.7 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_4000 | 87.0 | 99.0 | 1695 | 98.4 | 97 | 1049 | 98.8 | 98.7 | 0.25 |

## Current 7 + one more LED

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1209 | 98.8 | 94 | 725 | 98.8 | 98.2 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red+white_4000 | 93.1 | 99.0 | 1354 | 98.8 | 97 | 813 | 98.6 | 98.6 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 90.5 | 99.0 | 1415 | 98.8 | 96 | 849 | 98.6 | 98.6 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1142 | 98.8 | 93 | 685 | 98.6 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_2700 | 89.6 | 99.0 | 1474 | 98.8 | 97 | 923 | 98.6 | 98.7 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1201 | 98.8 | 97 | 721 | 98.7 | 98.5 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_4000 | 89.6 | 99.0 | 1533 | 98.8 | 96 | 920 | 98.7 | 98.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1347 | 98.7 | 95 | 808 | 98.8 | 98.5 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1555 | 98.7 | 96 | 933 | 98.5 | 97.7 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_4000 | 93.1 | 99.0 | 1287 | 98.7 | 93 | 772 | 98.0 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1271 | 98.6 | 99 | 763 | 98.5 | 98.2 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1312 | 98.6 | 97 | 790 | 98.9 | 98.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1563 | 98.6 | 95 | 938 | 98.6 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_4000 | 93.1 | 99.0 | 1364 | 98.6 | 97 | 819 | 98.7 | 98.7 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1075 | 98.6 | 97 | 645 | 97.9 | 97.6 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red | 93.1 | 99.0 | 1312 | 98.6 | 97 | 787 | 98.8 | 98.6 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1237 | 98.6 | 96 | 742 | 98.6 | 98.2 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1572 | 98.6 | 97 | 943 | 97.8 | 97.9 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1349 | 98.6 | 95 | 810 | 99.0 | 98.7 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+far_red+white_4000 | 91.5 | 99.0 | 1390 | 98.5 | 98 | 849 | 98.5 | 97.6 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 90.5 | 99.0 | 1348 | 98.5 | 95 | 809 | 98.1 | 98.7 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+far_red+white_4000 | 90.5 | 99.0 | 1533 | 98.5 | 97 | 921 | 98.5 | 98.3 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1290 | 98.5 | 95 | 774 | 98.6 | 98.9 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1307 | 98.5 | 95 | 784 | 98.6 | 98.3 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1417 | 98.5 | 90 | 850 | 98.9 | 98.5 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+deep_red_670+far_red+white_2700+white_4000 | 88.8 | 99.0 | 1539 | 98.5 | 98 | 924 | 98.3 | 98.4 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1357 | 98.4 | 96 | 814 | 98.7 | 98.4 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700+white_4000 | 91.5 | 99.0 | 1272 | 98.4 | 97 | 763 | 98.5 | 98.4 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1374 | 98.4 | 96 | 824 | 98.2 | 98.5 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+far_red+white_2700 | 88.8 | 99.0 | 1331 | 98.4 | 97 | 861 | 98.5 | 97.8 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700 | 88.0 | 99.0 | 1474 | 98.4 | 96 | 884 | 98.8 | 97.7 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_4000 | 87.0 | 99.0 | 1695 | 98.4 | 97 | 1049 | 98.8 | 98.7 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+far_red+white_4000 | 91.5 | 99.0 | 1348 | 98.4 | 94 | 809 | 98.3 | 98.2 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1623 | 98.4 | 91 | 982 | 98.8 | 98.7 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+far_red+white_2700+white_4000 | 91.5 | 99.0 | 1496 | 98.4 | 95 | 898 | 98.6 | 98.6 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+far_red+white_2700 | 90.5 | 99.0 | 1474 | 98.4 | 97 | 897 | 98.2 | 98.2 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700 | 91.5 | 99.0 | 1328 | 98.3 | 96 | 810 | 98.7 | 98.1 | 0.18 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1496 | 98.3 | 95 | 897 | 98.7 | 98.2 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1168 | 98.3 | 92 | 701 | 98.5 | 97.9 | 0.18 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 90.5 | 99.0 | 1350 | 98.3 | 96 | 810 | 98.5 | 98.0 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 90.5 | 99.0 | 1352 | 98.3 | 96 | 829 | 98.8 | 98.0 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1101 | 98.3 | 96 | 661 | 98.0 | 98.0 | 0.18 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1533 | 98.3 | 98 | 920 | 97.9 | 97.4 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1309 | 98.3 | 92 | 786 | 98.7 | 98.5 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1474 | 98.3 | 96 | 887 | 97.3 | 97.7 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_4000 | 88.9 | 99.0 | 1390 | 98.2 | 97 | 839 | 98.3 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1430 | 98.2 | 96 | 858 | 96.8 | 98.3 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 90.5 | 99.0 | 1417 | 98.2 | 97 | 850 | 98.8 | 98.3 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_4000 | 88.0 | 99.0 | 1533 | 98.2 | 93 | 920 | 98.6 | 97.8 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1352 | 98.2 | 97 | 811 | 98.2 | 97.8 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1562 | 98.2 | 98 | 937 | 97.5 | 98.2 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1306 | 98.2 | 97 | 784 | 97.6 | 98.2 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1374 | 98.2 | 95 | 825 | 98.1 | 98.5 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+far_red+white_2700+white_4000 | 88.8 | 99.0 | 1539 | 98.2 | 97 | 971 | 98.6 | 98.6 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1414 | 98.2 | 98 | 849 | 97.6 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1271 | 98.2 | 98 | 763 | 98.7 | 98.3 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+far_red+white_2700 | 91.5 | 99.0 | 1331 | 98.2 | 99 | 842 | 98.3 | 97.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1352 | 98.1 | 96 | 811 | 98.9 | 98.2 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1409 | 98.1 | 95 | 851 | 98.4 | 98.4 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+far_red | 90.5 | 99.0 | 1312 | 98.1 | 98 | 796 | 98.6 | 98.4 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+far_red+white_4000 | 88.8 | 99.0 | 1390 | 98.1 | 98 | 834 | 98.2 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_2700 | 88.9 | 99.0 | 1331 | 98.1 | 97 | 798 | 98.6 | 98.2 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+far_red+white_4000 | 91.5 | 99.0 | 1390 | 98.1 | 96 | 895 | 98.1 | 97.8 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1555 | 98.1 | 96 | 933 | 98.5 | 98.0 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1414 | 98.1 | 98 | 849 | 98.0 | 98.3 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1562 | 98.0 | 89 | 937 | 98.7 | 98.8 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+deep_red_670+far_red+white_2700+white_4000 | 88.8 | 99.0 | 1539 | 98.0 | 97 | 934 | 98.6 | 98.3 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1622 | 98.0 | 95 | 973 | 98.3 | 97.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1573 | 97.9 | 91 | 944 | 98.6 | 98.6 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1098 | 97.9 | 92 | 659 | 98.0 | 98.1 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1539 | 97.9 | 97 | 974 | 98.6 | 98.5 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700 | 91.4 | 99.0 | 1209 | 97.9 | 96 | 726 | 97.3 | 97.7 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1272 | 97.9 | 95 | 763 | 98.3 | 98.5 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1695 | 97.9 | 96 | 1017 | 98.1 | 97.6 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1307 | 97.9 | 97 | 784 | 97.0 | 98.2 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+far_red+white_2700+white_4000 | 91.5 | 99.0 | 1539 | 97.9 | 97 | 938 | 98.0 | 98.0 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+white_2700+white_4000 | 86.3 | 99.0 | 1539 | 97.9 | 97 | 952 | 98.6 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1430 | 97.9 | 95 | 913 | 98.4 | 98.6 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1573 | 97.9 | 97 | 965 | 97.4 | 98.6 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1062 | 97.8 | 98 | 637 | 98.3 | 97.0 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 90.5 | 99.0 | 1409 | 97.8 | 97 | 852 | 98.3 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1474 | 97.8 | 95 | 884 | 98.5 | 97.5 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1352 | 97.8 | 93 | 811 | 98.3 | 98.7 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1166 | 97.8 | 94 | 700 | 98.4 | 98.3 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+deep_red_670+far_red+white_2700+white_4000 | 88.8 | 99.0 | 1430 | 97.7 | 96 | 858 | 97.9 | 97.1 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+far_red+white_4000 | 93.1 | 99.0 | 1533 | 97.7 | 95 | 947 | 98.2 | 98.1 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1416 | 97.7 | 97 | 850 | 97.6 | 97.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1347 | 97.7 | 92 | 808 | 98.3 | 98.1 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1312 | 97.7 | 93 | 787 | 97.5 | 98.2 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1409 | 97.6 | 98 | 845 | 97.2 | 98.1 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1349 | 97.6 | 87 | 809 | 97.8 | 98.3 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1375 | 97.6 | 96 | 825 | 97.7 | 97.6 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1184 | 97.6 | 94 | 710 | 97.8 | 96.0 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+white_2700+white_4000 | 87.9 | 99.0 | 1539 | 97.6 | 95 | 1005 | 97.0 | 98.3 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1008 | 97.6 | 97 | 605 | 97.9 | 97.0 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+far_red | 91.5 | 99.0 | 1169 | 97.6 | 94 | 751 | 98.6 | 97.8 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1375 | 97.6 | 94 | 825 | 97.0 | 97.2 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1495 | 97.6 | 92 | 897 | 97.7 | 97.9 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1573 | 97.6 | 97 | 944 | 97.2 | 97.1 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+far_red+white_4000 | 91.4 | 99.0 | 1268 | 97.5 | 92 | 761 | 98.3 | 97.2 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1539 | 97.5 | 96 | 958 | 97.7 | 97.8 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1308 | 97.5 | 96 | 785 | 98.4 | 97.3 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1573 | 97.5 | 96 | 965 | 98.3 | 97.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+deep_red_670+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1539 | 97.4 | 96 | 924 | 96.8 | 97.8 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1539 | 97.4 | 98 | 996 | 97.9 | 97.2 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1495 | 97.3 | 90 | 897 | 98.4 | 98.8 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1539 | 97.3 | 96 | 934 | 98.2 | 98.3 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700 | 91.5 | 99.0 | 1331 | 97.3 | 97 | 851 | 97.8 | 98.4 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+far_red+white_4000 | 91.4 | 99.0 | 1390 | 97.2 | 98 | 834 | 97.5 | 97.5 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+deep_red_670+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1430 | 97.2 | 98 | 858 | 97.5 | 96.6 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+deep_red_670+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1539 | 97.2 | 95 | 934 | 97.9 | 97.1 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+far_red+white_2700 | 91.4 | 99.0 | 1331 | 97.1 | 97 | 861 | 97.8 | 96.7 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+deep_red_670+far_red+white_2700+white_4000 | 80.9 | 99.0 | 1539 | 94.6 | 97 | 923 | 94.3 | 93.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 82.6 | 99.0 | 1573 | 94.5 | 97 | 944 | 92.3 | 94.5 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+far_red+white_2700 | 82.6 | 99.0 | 1474 | 94.3 | 93 | 888 | 94.4 | 93.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+far_red+white_2700+white_4000 | 82.6 | 99.0 | 1695 | 94.3 | 93 | 1035 | 94.8 | 94.2 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 82.6 | 99.0 | 1621 | 94.1 | 92 | 973 | 94.6 | 94.8 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 82.6 | 99.0 | 1554 | 94.1 | 91 | 932 | 94.6 | 94.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_2700+white_4000 | 80.3 | 99.0 | 1695 | 93.8 | 94 | 1017 | 93.7 | 94.6 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+far_red+white_4000 | 82.6 | 99.0 | 1533 | 93.8 | 84 | 955 | 94.4 | 94.3 | 0.28 |

## Bin spread (20 random draws within each LED's wavelength bins, 5th-95th percentile)

| board | visible % | max lm | Rf min | R9 min |
|---|---|---|---|---|
| best fidelity | 91.7–92.6 | 1294–1407 | 97.8–98.6 | 83–98 |
| brightest | 84.5–87.7 | 1627–1716 | 97.6–98.6 | 90–98 |
| best gamut | 92.0–93.1 | 1330–1402 | 97.4–98.5 | 86–98 |
| balanced | 92.0–93.0 | 1246–1340 | 97.3–98.5 | 89–97 |
| best smooth | 91.9–93.1 | 1228–1291 | 97.0–98.6 | 73–97 |
| current7 plus one | 91.7–93.0 | 1170–1252 | 97.7–98.5 | 90–96 |
