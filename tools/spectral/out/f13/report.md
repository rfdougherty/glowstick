# 13-LED selection

2380 combinations of 13 from: royal_blue, blue, cyan, green, lime, amber, pc_amber, red_orange, red, deep_red, violet_405, violet_425, sky_blue, deep_red_670, white_2700, white_4000, white_5700. Drive 700 mA each. White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least 60% of the brightest white the board can make at each; the *≥500/800 lm* columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, *lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of the best such board, then the largest gamut.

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
| white_2700 | SST-20-WH27-A2-B4272 | 205 | 792 | Luminus SST-20-WH Gen 2 PDS-003367 Rev 06 (p2, p6, p8) |
| white_4000 | SST-20-WH40-A2-B7402 | 243 | 887 | Luminus SST-20-WH Gen 2 PDS-003367 Rev 06 (p2, p6, p8) |
| white_5700 | NVSW519A-V1 (R9080, sm573) | 276 | 1033 | Nichia STS-DA1-6597E (p2 table, p25 spectrum) |

Gamut corners made by LEDs with almost no lumens (violet, far-red) are real but dim colours.

## Picks

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
| current 7 | current7: royal_blue+blue+cyan+green+lime+amber+deep_red | 77.7 | 99.0 | 503 | 93.5 | 86 | 307 | 76.8 | nan | 0.54 |
| best fidelity | royal_blue+blue+cyan+green+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1225 | 99.0 | 98 | 735 | 99.0 | 98.9 | 0.19 |
| brightest | blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue+white_2700+white_4000+white_5700 | 79.8 | 98.8 | 1940 | 96.9 | 92 | 1164 | 97.4 | 97.2 | 0.28 |
| best gamut | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1298 | 98.9 | 95 | 779 | 98.9 | 98.7 | 0.20 |
| balanced | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1312 | 98.1 | 97 | 811 | 98.8 | 97.8 | 0.26 |
| best smooth | blue+cyan+green+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.3 | 98.9 | 1353 | 98.4 | 91 | 812 | 98.8 | 97.8 | 0.19 |
| current7 plus one | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+white_4000 | 89.6 | 99.0 | 1286 | 98.8 | 94 | 772 | 98.7 | 98.4 | 0.27 |

## Pareto front: gamut vs Rf

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1225 | 99.0 | 98 | 735 | 99.0 | 98.9 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1298 | 98.9 | 95 | 779 | 98.9 | 98.7 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1182 | 98.8 | 97 | 762 | 98.9 | 98.4 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1268 | 98.8 | 96 | 765 | 99.0 | 98.6 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1140 | 98.7 | 93 | 684 | 98.9 | 98.0 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1312 | 98.1 | 97 | 811 | 98.8 | 97.8 | 0.26 |
|  | royal_blue+blue+cyan+green+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 926 | 94.3 | 71 | 556 | 95.9 | 79.3 | 0.31 |

## Pareto front: brightness vs Rf (≥500 lm)

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | blue+cyan+green+lime+amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 90.3 | 98.9 | 1534 | 98.5 | 99 | 920 | 99.1 | 97.9 | 0.22 |
|  | blue+cyan+lime+amber+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 88.4 | 96.3 | 1562 | 98.6 | 94 | 937 | 99.0 | 98.8 | 0.19 |
|  | blue+cyan+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 85.8 | 96.3 | 1614 | 98.7 | 96 | 968 | 98.9 | 98.8 | 0.22 |
|  | blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 87.7 | 98.9 | 1619 | 97.8 | 97 | 974 | 98.9 | 97.5 | 0.23 |
|  | blue+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000+white_5700 | 87.1 | 98.9 | 1696 | 98.0 | 93 | 1019 | 98.9 | 98.1 | 0.23 |
|  | blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 87.7 | 98.9 | 1735 | 98.4 | 97 | 1077 | 98.9 | 97.9 | 0.22 |
|  | blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 87.7 | 98.9 | 1792 | 97.9 | 92 | 1075 | 98.8 | 98.3 | 0.24 |
|  | blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_4000+white_5700 | 86.8 | 98.9 | 1795 | 98.4 | 97 | 1087 | 98.8 | 98.4 | 0.28 |
|  | blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue+white_2700+white_4000+white_5700 | 79.8 | 98.8 | 1940 | 96.9 | 92 | 1164 | 97.4 | 97.2 | 0.28 |

## Current 7 + one more LED

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+white_4000 | 89.6 | 99.0 | 1286 | 98.8 | 94 | 772 | 98.7 | 98.4 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1200 | 98.8 | 98 | 720 | 98.9 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 88.0 | 99.0 | 1227 | 98.7 | 95 | 746 | 98.7 | 98.4 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1140 | 98.7 | 93 | 684 | 98.9 | 98.0 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+white_2700+white_4000 | 87.0 | 99.0 | 1494 | 98.7 | 95 | 897 | 98.2 | 98.9 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_4000 | 87.0 | 99.0 | 1533 | 98.7 | 96 | 925 | 98.5 | 98.4 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+white_2700 | 89.6 | 99.0 | 1288 | 98.7 | 95 | 773 | 98.3 | 98.6 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+deep_red_670+white_2700+white_5700 | 86.3 | 99.0 | 1549 | 98.7 | 97 | 930 | 98.6 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+white_4000+white_5700 | 89.6 | 99.0 | 1140 | 98.7 | 93 | 762 | 98.7 | 98.5 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1373 | 98.6 | 96 | 824 | 98.5 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_2700 | 88.0 | 99.0 | 1416 | 98.6 | 97 | 849 | 98.9 | 98.2 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_4000 | 88.0 | 99.0 | 1409 | 98.6 | 96 | 845 | 98.5 | 97.8 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700 | 87.0 | 99.0 | 1474 | 98.6 | 97 | 895 | 98.3 | 98.7 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+deep_red_670+white_2700+white_4000 | 86.3 | 99.0 | 1539 | 98.6 | 98 | 933 | 97.9 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1074 | 98.6 | 98 | 644 | 99.0 | 97.6 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_5700 | 89.6 | 99.0 | 1344 | 98.6 | 94 | 807 | 98.9 | 98.5 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+white_2700+white_5700 | 87.0 | 99.0 | 1553 | 98.6 | 94 | 932 | 98.7 | 98.1 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+white_2700+white_5700 | 87.0 | 99.0 | 1481 | 98.6 | 94 | 888 | 98.9 | 98.8 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+white_2700+white_5700 | 89.6 | 99.0 | 1130 | 98.6 | 99 | 678 | 99.0 | 95.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 86.3 | 99.0 | 1429 | 98.5 | 97 | 857 | 98.4 | 98.1 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1305 | 98.5 | 97 | 783 | 98.6 | 98.4 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1341 | 98.5 | 94 | 804 | 98.2 | 98.5 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1308 | 98.5 | 96 | 785 | 98.3 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1289 | 98.5 | 97 | 773 | 97.6 | 97.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+white_5700 | 89.6 | 99.0 | 1271 | 98.5 | 92 | 773 | 97.9 | 98.4 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+white_2700+white_4000+white_5700 | 85.4 | 99.0 | 1673 | 98.5 | 96 | 1004 | 98.8 | 98.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1270 | 98.5 | 97 | 762 | 98.8 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+white_2700+white_4000 | 85.4 | 99.0 | 1539 | 98.5 | 97 | 924 | 98.4 | 98.1 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+white_2700+white_4000+white_5700 | 87.0 | 99.0 | 1433 | 98.5 | 93 | 860 | 98.8 | 98.5 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+white_4000+white_5700 | 87.0 | 99.0 | 1468 | 98.5 | 93 | 881 | 98.7 | 98.5 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670 | 88.9 | 99.0 | 1169 | 98.5 | 98 | 702 | 98.7 | 97.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue | 89.6 | 99.0 | 1312 | 98.5 | 97 | 791 | 98.8 | 98.2 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_4000 | 88.9 | 99.0 | 1390 | 98.5 | 98 | 849 | 98.0 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 88.0 | 99.0 | 1317 | 98.4 | 93 | 790 | 98.9 | 97.7 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_5700 | 88.0 | 99.0 | 1340 | 98.4 | 93 | 804 | 98.1 | 98.5 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+white_2700+white_4000+white_5700 | 87.9 | 99.0 | 1241 | 98.4 | 98 | 745 | 98.6 | 98.0 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1271 | 98.4 | 99 | 763 | 98.8 | 98.4 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+deep_red_670+white_2700+white_5700 | 86.3 | 99.0 | 1604 | 98.4 | 97 | 970 | 98.5 | 98.2 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1241 | 98.4 | 99 | 745 | 98.3 | 98.3 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+white_2700+white_4000+white_5700 | 87.0 | 99.0 | 1241 | 98.4 | 99 | 745 | 98.9 | 97.7 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_2700 | 89.6 | 99.0 | 1355 | 98.4 | 98 | 813 | 98.3 | 98.4 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_4000 | 87.0 | 99.0 | 1572 | 98.4 | 97 | 943 | 98.5 | 98.2 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+white_2700+white_5700 | 87.9 | 99.0 | 1554 | 98.4 | 93 | 933 | 98.7 | 98.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_4000 | 88.0 | 99.0 | 1413 | 98.3 | 97 | 863 | 98.5 | 98.3 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_5700 | 88.9 | 99.0 | 1289 | 98.3 | 96 | 773 | 98.7 | 98.0 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+white_2700+white_4000 | 87.9 | 99.0 | 1539 | 98.3 | 96 | 923 | 98.5 | 98.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_5700 | 88.9 | 99.0 | 1408 | 98.3 | 94 | 845 | 97.7 | 98.0 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+white_4000+white_5700 | 87.0 | 99.0 | 1540 | 98.3 | 91 | 924 | 98.5 | 98.8 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1207 | 98.3 | 94 | 724 | 98.9 | 98.5 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1096 | 98.3 | 95 | 758 | 98.6 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_2700+white_5700 | 89.6 | 99.0 | 1290 | 98.3 | 94 | 774 | 98.8 | 98.6 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700 | 88.0 | 99.0 | 1349 | 98.3 | 96 | 809 | 98.9 | 98.2 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_2700 | 89.6 | 99.0 | 1352 | 98.3 | 95 | 811 | 98.4 | 97.8 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+white_2700+white_5700 | 89.6 | 99.0 | 1554 | 98.3 | 95 | 933 | 98.2 | 98.1 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1306 | 98.3 | 97 | 784 | 98.5 | 97.6 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+white_2700+white_5700 | 87.9 | 99.0 | 1481 | 98.3 | 94 | 889 | 98.8 | 98.2 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_4000 | 89.6 | 99.0 | 1353 | 98.3 | 95 | 812 | 98.7 | 98.7 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+deep_red_670+white_4000+white_5700 | 86.3 | 99.0 | 1611 | 98.3 | 94 | 967 | 98.7 | 98.5 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+white_2700+white_4000 | 87.0 | 99.0 | 1561 | 98.3 | 96 | 937 | 98.5 | 98.4 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_4000 | 88.0 | 99.0 | 1346 | 98.3 | 95 | 808 | 98.1 | 98.4 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1346 | 98.3 | 95 | 808 | 97.5 | 97.9 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_5700 | 88.0 | 99.0 | 1407 | 98.3 | 91 | 844 | 97.7 | 98.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+white_2700+white_5700 | 89.6 | 99.0 | 1566 | 98.3 | 98 | 939 | 97.4 | 97.7 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_5700 | 87.0 | 99.0 | 1565 | 98.3 | 98 | 939 | 98.8 | 98.5 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+white_4000 | 86.3 | 99.0 | 1390 | 98.2 | 98 | 895 | 98.2 | 97.8 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_5700 | 88.9 | 99.0 | 1362 | 98.2 | 95 | 817 | 98.7 | 97.7 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+white_5700 | 86.3 | 99.0 | 1442 | 98.2 | 97 | 920 | 98.2 | 97.6 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+white_4000+white_5700 | 87.9 | 99.0 | 1468 | 98.2 | 93 | 881 | 98.6 | 98.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_4000+white_5700 | 89.6 | 99.0 | 1231 | 98.2 | 91 | 738 | 98.8 | 97.9 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 86.3 | 99.0 | 1519 | 98.2 | 93 | 912 | 98.7 | 97.5 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 88.0 | 99.0 | 1361 | 98.2 | 91 | 817 | 98.9 | 97.6 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1270 | 98.2 | 98 | 762 | 98.5 | 98.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_4000 | 89.6 | 99.0 | 1363 | 98.2 | 96 | 818 | 98.4 | 98.1 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1343 | 98.2 | 95 | 806 | 97.7 | 97.9 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+white_2700+white_5700 | 85.4 | 99.0 | 1604 | 98.2 | 99 | 962 | 98.3 | 98.0 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1408 | 98.2 | 93 | 845 | 98.3 | 98.1 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1561 | 98.1 | 98 | 937 | 98.1 | 98.1 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+white_2700 | 88.9 | 99.0 | 1328 | 98.1 | 93 | 797 | 98.7 | 97.8 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+white_4000+white_5700 | 89.6 | 99.0 | 1468 | 98.1 | 93 | 881 | 98.3 | 98.1 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+white_5700 | 88.9 | 99.0 | 1341 | 98.1 | 95 | 804 | 98.2 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1152 | 98.1 | 93 | 691 | 98.1 | 98.1 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+deep_red_670+white_2700+white_4000 | 86.3 | 99.0 | 1539 | 98.1 | 96 | 924 | 98.1 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1165 | 98.1 | 94 | 699 | 98.0 | 98.6 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_2700 | 88.9 | 99.0 | 1331 | 98.1 | 92 | 811 | 98.7 | 98.1 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1409 | 98.1 | 97 | 851 | 98.1 | 97.7 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1253 | 98.1 | 98 | 752 | 98.5 | 97.9 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+white_2700 | 86.3 | 99.0 | 1331 | 98.1 | 95 | 798 | 98.7 | 98.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+white_4000+white_5700 | 89.6 | 99.0 | 1540 | 98.1 | 93 | 924 | 98.0 | 98.1 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670 | 90.6 | 99.0 | 1312 | 98.1 | 98 | 807 | 98.5 | 98.1 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1413 | 98.1 | 91 | 848 | 98.2 | 98.0 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+white_2700+white_4000+white_5700 | 87.0 | 99.0 | 1343 | 98.1 | 95 | 806 | 98.9 | 98.3 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_5700 | 87.0 | 99.0 | 1585 | 98.1 | 93 | 963 | 97.9 | 98.6 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 88.0 | 99.0 | 1253 | 98.1 | 98 | 752 | 98.9 | 97.8 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+white_5700 | 89.6 | 99.0 | 1585 | 98.1 | 94 | 964 | 97.1 | 97.9 | 0.33 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1100 | 98.1 | 97 | 660 | 98.9 | 98.2 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+deep_red_670+white_2700+white_4000 | 86.3 | 99.0 | 1430 | 98.1 | 98 | 858 | 98.5 | 97.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+white_5700 | 87.9 | 99.0 | 1442 | 98.1 | 96 | 919 | 97.2 | 98.1 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+white_2700 | 89.6 | 99.0 | 1474 | 98.1 | 97 | 888 | 98.4 | 98.2 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1079 | 98.0 | 94 | 654 | 98.6 | 98.2 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1390 | 98.0 | 98 | 834 | 97.2 | 98.0 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1415 | 98.0 | 97 | 849 | 98.3 | 97.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_5700 | 88.9 | 99.0 | 1253 | 98.0 | 94 | 752 | 98.8 | 97.8 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700 | 88.0 | 99.0 | 1352 | 98.0 | 96 | 811 | 98.9 | 98.0 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+deep_red_670+white_4000+white_5700 | 86.3 | 99.0 | 1539 | 98.0 | 95 | 923 | 98.7 | 97.9 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 86.3 | 99.0 | 1390 | 98.0 | 99 | 834 | 98.8 | 98.1 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_5700 | 89.6 | 99.0 | 1357 | 98.0 | 97 | 814 | 98.7 | 97.9 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+white_2700+white_5700 | 89.6 | 99.0 | 1481 | 98.0 | 94 | 889 | 97.4 | 97.9 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 88.0 | 99.0 | 1289 | 98.0 | 94 | 773 | 98.9 | 98.9 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+white_2700+white_4000 | 87.9 | 99.0 | 1495 | 98.0 | 95 | 897 | 98.4 | 98.0 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+white_4000+white_5700 | 87.0 | 99.0 | 1551 | 98.0 | 97 | 931 | 98.9 | 97.5 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+white_4000+white_5700 | 87.9 | 99.0 | 1540 | 98.0 | 91 | 924 | 98.8 | 97.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+white_4000+white_5700 | 85.4 | 99.0 | 1663 | 98.0 | 94 | 1064 | 98.5 | 98.2 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670 | 88.0 | 99.0 | 1312 | 97.9 | 97 | 811 | 98.7 | 98.6 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+white_2700+white_4000+white_5700 | 87.9 | 99.0 | 1343 | 97.9 | 97 | 806 | 98.5 | 98.1 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+white_2700+white_4000+white_5700 | 85.4 | 99.0 | 1750 | 97.9 | 90 | 1050 | 98.7 | 98.1 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+white_4000+white_5700 | 89.6 | 99.0 | 1025 | 97.9 | 98 | 615 | 98.3 | 91.8 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+white_4000 | 87.9 | 99.0 | 1390 | 97.9 | 95 | 895 | 98.2 | 98.1 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+white_4000+white_5700 | 89.6 | 99.0 | 1551 | 97.9 | 98 | 931 | 97.2 | 97.6 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1494 | 97.9 | 93 | 896 | 97.9 | 97.4 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+deep_red_670+white_2700+white_5700 | 88.9 | 99.0 | 1604 | 97.9 | 98 | 963 | 97.1 | 97.8 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1418 | 97.9 | 97 | 851 | 98.3 | 97.7 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 864 | 97.9 | 98 | 518 | 97.9 | 92.9 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1167 | 97.9 | 92 | 700 | 99.0 | 98.0 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1235 | 97.8 | 95 | 741 | 98.2 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+white_2700+white_4000+white_5700 | 87.9 | 99.0 | 1433 | 97.8 | 95 | 860 | 98.6 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1061 | 97.8 | 98 | 636 | 98.3 | 97.0 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+white_2700 | 87.9 | 99.0 | 1331 | 97.8 | 98 | 824 | 98.5 | 98.1 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+white_4000+white_5700 | 87.9 | 99.0 | 1663 | 97.8 | 97 | 1058 | 97.2 | 97.6 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1317 | 97.8 | 90 | 790 | 97.6 | 97.8 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1362 | 97.8 | 93 | 817 | 98.4 | 98.6 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_5700 | 88.0 | 99.0 | 1417 | 97.8 | 96 | 850 | 98.7 | 98.0 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1227 | 97.8 | 94 | 741 | 97.8 | 97.8 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_5700 | 89.6 | 99.0 | 1218 | 97.8 | 94 | 731 | 98.9 | 98.8 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1347 | 97.8 | 96 | 808 | 98.0 | 97.8 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+white_2700+white_4000+white_5700 | 87.9 | 99.0 | 1673 | 97.8 | 96 | 1004 | 97.5 | 97.1 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1539 | 97.7 | 96 | 923 | 97.9 | 97.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1374 | 97.7 | 96 | 824 | 98.3 | 98.3 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1352 | 97.7 | 97 | 811 | 98.3 | 97.9 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+white_4000 | 89.6 | 99.0 | 1533 | 97.7 | 95 | 920 | 98.5 | 97.5 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1519 | 97.7 | 91 | 912 | 97.2 | 96.8 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+white_2700+white_4000+white_5700 | 87.9 | 99.0 | 1703 | 97.7 | 93 | 1022 | 97.2 | 96.8 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1430 | 97.7 | 98 | 858 | 96.3 | 97.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_4000+white_5700 | 88.9 | 99.0 | 1317 | 97.7 | 94 | 790 | 98.5 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+white_2700+white_4000+white_5700 | 85.3 | 99.0 | 1703 | 97.7 | 97 | 1022 | 98.7 | 97.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+white_5700 | 88.9 | 99.0 | 1442 | 97.7 | 98 | 875 | 97.8 | 97.9 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1539 | 97.7 | 95 | 924 | 97.8 | 97.8 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+white_4000 | 88.9 | 99.0 | 1390 | 97.7 | 96 | 839 | 97.8 | 97.5 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+white_2700+white_4000+white_5700 | 87.9 | 99.0 | 1751 | 97.6 | 93 | 1050 | 97.8 | 97.5 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1433 | 97.6 | 96 | 860 | 98.0 | 98.0 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+deep_red_670+white_2700+white_5700 | 88.9 | 99.0 | 1550 | 97.6 | 96 | 930 | 97.7 | 97.3 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1005 | 97.6 | 97 | 603 | 97.9 | 97.0 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1013 | 97.6 | 97 | 608 | 97.9 | 97.0 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1184 | 97.6 | 94 | 713 | 98.4 | 96.0 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_5700 | 88.9 | 99.0 | 1321 | 97.6 | 95 | 804 | 98.1 | 97.7 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+deep_red_670+white_4000+white_5700 | 86.3 | 99.0 | 1542 | 97.5 | 95 | 962 | 98.2 | 97.7 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+white_2700+white_5700 | 87.9 | 99.0 | 1483 | 97.5 | 97 | 890 | 98.7 | 97.7 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1173 | 97.5 | 98 | 704 | 98.2 | 97.0 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+white_2700+white_5700 | 87.9 | 99.0 | 1604 | 97.5 | 97 | 998 | 98.1 | 97.7 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+white_4000+white_5700 | 87.9 | 99.0 | 1542 | 97.5 | 97 | 931 | 98.5 | 97.8 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 901 | 97.4 | 97 | 541 | 97.7 | 96.1 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+deep_red_670+white_4000+white_5700 | 88.9 | 99.0 | 1173 | 97.4 | 98 | 704 | 98.1 | 97.0 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+deep_red_670+white_2700+white_5700 | 86.3 | 99.0 | 1483 | 97.4 | 97 | 898 | 98.1 | 97.1 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1013 | 97.4 | 94 | 608 | 97.7 | 96.8 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1306 | 97.4 | 94 | 784 | 97.2 | 97.8 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_4000 | 88.9 | 99.0 | 1268 | 97.4 | 95 | 775 | 98.1 | 97.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+deep_red_670+white_4000+white_5700 | 88.9 | 99.0 | 1539 | 97.4 | 88 | 923 | 97.3 | 97.5 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_2700 | 88.9 | 99.0 | 1209 | 97.4 | 93 | 730 | 98.7 | 97.6 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+white_2700+white_4000 | 87.9 | 99.0 | 1539 | 97.4 | 96 | 1005 | 97.6 | 97.3 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+white_4000 | 88.9 | 99.0 | 1347 | 97.4 | 89 | 808 | 98.4 | 97.7 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 88.0 | 99.0 | 1013 | 97.4 | 98 | 608 | 97.8 | 96.7 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+deep_red_670+white_2700+white_5700 | 88.9 | 99.0 | 1483 | 97.3 | 97 | 890 | 97.8 | 97.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 88.0 | 99.0 | 1173 | 97.3 | 95 | 704 | 98.2 | 97.0 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+white_2700 | 88.9 | 99.0 | 1331 | 97.3 | 98 | 823 | 97.2 | 97.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1572 | 97.3 | 95 | 943 | 98.2 | 97.3 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+deep_red_670+white_4000+white_5700 | 88.9 | 99.0 | 1612 | 97.3 | 96 | 967 | 97.7 | 97.6 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1429 | 97.2 | 96 | 857 | 97.3 | 97.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+deep_red_670+white_4000+white_5700 | 88.9 | 99.0 | 1227 | 97.1 | 94 | 736 | 98.5 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1374 | 97.1 | 95 | 824 | 98.1 | 97.2 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+white_2700+white_4000 | 87.9 | 99.0 | 1430 | 97.0 | 96 | 858 | 98.1 | 97.4 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+deep_red_670+white_4000+white_5700 | 88.9 | 99.0 | 1542 | 96.8 | 91 | 946 | 97.5 | 97.9 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1043 | 96.7 | 97 | 626 | 97.4 | 95.8 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 796 | 96.1 | 95 | 478 | 96.0 | nan | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 80.3 | 99.0 | 1390 | 95.0 | 98 | 834 | 94.8 | 94.8 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+deep_red_670+white_2700+white_4000+white_5700 | 78.6 | 99.0 | 1806 | 94.6 | 97 | 1084 | 94.4 | 94.7 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+deep_red_670+white_4000+white_5700 | 78.6 | 99.0 | 1663 | 94.6 | 97 | 998 | 94.4 | 94.4 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 80.2 | 99.0 | 1519 | 94.6 | 94 | 912 | 94.2 | 94.4 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+deep_red_670+white_2700+white_4000+white_5700 | 78.6 | 99.0 | 1749 | 94.5 | 97 | 1049 | 93.8 | 94.2 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_2700+white_5700 | 80.2 | 99.0 | 1626 | 94.5 | 97 | 975 | 94.8 | 92.9 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_4000+white_5700 | 80.2 | 99.0 | 1603 | 94.4 | 97 | 962 | 94.1 | 94.2 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+deep_red_670+white_4000+white_5700 | 80.3 | 99.0 | 1538 | 94.4 | 94 | 923 | 94.5 | 94.5 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+deep_red_670+white_2700+white_4000 | 80.3 | 99.0 | 1620 | 94.4 | 83 | 972 | 94.4 | 94.5 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+deep_red_670+white_2700+white_5700 | 80.3 | 99.0 | 1548 | 94.3 | 92 | 929 | 94.9 | 94.4 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+white_4000+white_5700 | 79.3 | 99.0 | 1806 | 94.2 | 95 | 1084 | 94.1 | 94.0 | 0.34 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+deep_red_670+white_2700+white_5700 | 80.3 | 99.0 | 1615 | 94.2 | 92 | 969 | 94.8 | 94.5 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 80.2 | 99.0 | 1429 | 94.1 | 95 | 857 | 94.4 | 94.6 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+white_2700+white_5700 | 79.3 | 99.0 | 1747 | 94.1 | 95 | 1055 | 94.5 | 94.4 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_5700 | 80.3 | 99.0 | 1585 | 94.1 | 82 | 980 | 94.5 | 93.6 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+deep_red_670+white_2700+white_4000 | 78.6 | 99.0 | 1539 | 94.0 | 97 | 941 | 93.5 | 94.0 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+white_2700+white_4000 | 79.3 | 99.0 | 1695 | 94.0 | 93 | 1017 | 95.0 | 93.8 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+white_2700+white_4000+white_5700 | 77.7 | 99.0 | 1806 | 94.0 | 97 | 1084 | 94.0 | 94.4 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_2700+white_4000 | 80.2 | 99.0 | 1573 | 94.0 | 98 | 944 | 94.2 | 94.6 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+white_2700+white_4000+white_5700 | 79.3 | 99.0 | 1673 | 94.0 | 95 | 1004 | 93.4 | 93.7 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_4000 | 80.3 | 99.0 | 1533 | 94.0 | 91 | 920 | 94.9 | 93.9 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+deep_red_670+white_4000+white_5700 | 80.3 | 99.0 | 1610 | 94.0 | 86 | 966 | 93.8 | 94.1 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+deep_red_670+white_2700+white_4000 | 80.3 | 99.0 | 1553 | 93.8 | 94 | 932 | 93.3 | 94.6 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+deep_red_670+white_2700+white_5700 | 78.6 | 99.0 | 1604 | 93.8 | 86 | 1031 | 93.7 | 93.4 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+white_2700+white_4000+white_5700 | 79.3 | 99.0 | 1746 | 93.7 | 97 | 1048 | 94.3 | 94.3 | 0.32 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+white_2700+white_4000+white_5700 | 79.3 | 99.0 | 1750 | 93.7 | 93 | 1050 | 93.3 | 93.9 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_2700 | 80.3 | 99.0 | 1474 | 93.6 | 84 | 884 | 94.3 | 94.1 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+deep_red_670+white_2700+white_4000+white_5700 | 78.6 | 99.0 | 1703 | 93.0 | 91 | 1074 | 93.4 | 92.9 | 0.29 |

## Bin spread (20 random draws within each LED's wavelength bins, 5th-95th percentile)

| board | visible % | max lm | Rf min | R9 min |
|---|---|---|---|---|
| best fidelity | 89.5–91.0 | 1201–1274 | 97.7–98.6 | 79–97 |
| brightest | 77.1–85.8 | 1868–1949 | 95.8–98.4 | 85–97 |
| best gamut | 89.5–91.0 | 1262–1335 | 97.7–98.6 | 85–97 |
| balanced | 89.6–90.9 | 1210–1338 | 96.9–98.5 | 88–97 |
| best smooth | 88.4–90.7 | 1356–1387 | 97.3–98.5 | 84–95 |
| current7 plus one | 86.7–90.0 | 1232–1367 | 97.4–98.6 | 88–96 |
