# 14-LED selection

680 combinations of 14 from: royal_blue, blue, cyan, green, lime, amber, pc_amber, red_orange, red, deep_red, violet_405, violet_425, sky_blue, deep_red_670, white_2700, white_4000, white_5700. Drive 700 mA each. White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least 60% of the brightest white the board can make at each; the *≥500/800 lm* columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, *lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of the best such board, then the largest gamut.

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
| best fidelity | royal_blue+blue+cyan+green+lime+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1049 | 99.0 | 99 | 630 | 98.8 | 98.5 | 0.19 |
| brightest | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+white_2700+white_4000+white_5700 | 79.3 | 99.0 | 1968 | 94.0 | 90 | 1181 | 94.9 | 94.8 | 0.31 |
| best gamut | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1430 | 98.9 | 99 | 859 | 98.6 | 98.2 | 0.21 |
| balanced | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1312 | 98.6 | 97 | 790 | 98.9 | 98.6 | 0.26 |
| best smooth | blue+cyan+green+lime+amber+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.3 | 98.9 | 1645 | 98.8 | 96 | 987 | 99.0 | 98.9 | 0.19 |
| current7 plus one | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 88.0 | 99.0 | 1611 | 98.9 | 97 | 967 | 98.9 | 98.3 | 0.24 |

## Pareto front: gamut vs Rf

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1049 | 99.0 | 99 | 630 | 98.8 | 98.5 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1430 | 98.9 | 99 | 859 | 98.6 | 98.2 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1442 | 98.9 | 95 | 870 | 99.0 | 98.9 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1533 | 98.9 | 97 | 921 | 98.2 | 98.6 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1312 | 98.6 | 97 | 790 | 98.9 | 98.6 | 0.26 |

## Pareto front: brightness vs Rf (≥500 lm)

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | blue+cyan+green+lime+amber+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.3 | 98.9 | 1645 | 98.8 | 96 | 987 | 99.0 | 98.9 | 0.19 |
|  | blue+cyan+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 88.4 | 96.3 | 1658 | 98.6 | 93 | 997 | 99.0 | 98.9 | 0.19 |
|  | blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_4000+white_5700 | 86.8 | 98.9 | 1952 | 98.2 | 94 | 1198 | 99.0 | 98.2 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+white_2700+white_4000+white_5700 | 79.3 | 99.0 | 1968 | 94.0 | 90 | 1181 | 94.9 | 94.8 | 0.31 |

## Current 7 + one more LED

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 88.0 | 99.0 | 1611 | 98.9 | 97 | 967 | 98.9 | 98.3 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1347 | 98.8 | 95 | 808 | 98.7 | 98.5 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1227 | 98.8 | 95 | 760 | 98.8 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+white_4000+white_5700 | 89.6 | 99.0 | 1468 | 98.8 | 93 | 881 | 98.8 | 98.9 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_4000 | 89.6 | 99.0 | 1533 | 98.8 | 96 | 920 | 98.6 | 98.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 88.0 | 99.0 | 1616 | 98.7 | 98 | 970 | 98.8 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1241 | 98.7 | 98 | 745 | 99.0 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 88.0 | 99.0 | 1549 | 98.7 | 95 | 930 | 98.9 | 98.7 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1555 | 98.7 | 96 | 933 | 98.5 | 97.7 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_5700 | 88.9 | 99.0 | 1604 | 98.7 | 98 | 970 | 98.8 | 98.3 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1271 | 98.6 | 99 | 763 | 98.8 | 98.5 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670 | 90.6 | 99.0 | 1312 | 98.6 | 97 | 790 | 98.9 | 98.6 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+white_2700+white_4000+white_5700 | 87.0 | 99.0 | 1673 | 98.6 | 95 | 1004 | 98.7 | 98.0 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_5700 | 89.6 | 99.0 | 1585 | 98.6 | 95 | 953 | 98.4 | 98.7 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 88.0 | 99.0 | 1539 | 98.6 | 94 | 923 | 98.9 | 98.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1352 | 98.6 | 96 | 817 | 98.9 | 98.2 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 86.3 | 99.0 | 1749 | 98.6 | 96 | 1049 | 98.8 | 98.2 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1408 | 98.6 | 96 | 845 | 98.3 | 98.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1289 | 98.6 | 96 | 773 | 98.9 | 98.7 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1572 | 98.6 | 97 | 943 | 97.8 | 97.9 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1433 | 98.6 | 94 | 860 | 99.0 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1349 | 98.6 | 95 | 810 | 99.0 | 98.8 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+white_2700+white_5700 | 86.3 | 99.0 | 1604 | 98.5 | 97 | 989 | 98.5 | 98.1 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_4000+white_5700 | 88.9 | 99.0 | 1612 | 98.5 | 97 | 967 | 98.6 | 98.1 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_5700 | 89.6 | 99.0 | 1481 | 98.5 | 95 | 889 | 98.9 | 98.4 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+white_4000+white_5700 | 88.9 | 99.0 | 1539 | 98.5 | 96 | 923 | 98.5 | 98.6 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_5700 | 88.0 | 99.0 | 1585 | 98.5 | 94 | 980 | 98.7 | 98.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1417 | 98.5 | 90 | 850 | 98.9 | 98.5 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1550 | 98.5 | 96 | 930 | 98.0 | 97.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 88.0 | 99.0 | 1626 | 98.4 | 97 | 976 | 98.9 | 98.6 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_2700+white_5700 | 89.6 | 99.0 | 1554 | 98.4 | 95 | 933 | 98.7 | 98.8 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1343 | 98.4 | 95 | 806 | 98.8 | 98.8 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_5700 | 88.9 | 99.0 | 1442 | 98.4 | 97 | 865 | 98.0 | 97.8 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1317 | 98.4 | 95 | 790 | 99.0 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1374 | 98.4 | 96 | 824 | 98.2 | 98.5 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+white_2700+white_4000+white_5700 | 87.0 | 99.0 | 1750 | 98.4 | 91 | 1050 | 98.7 | 98.8 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700 | 88.0 | 99.0 | 1474 | 98.4 | 96 | 884 | 98.8 | 98.3 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1390 | 98.4 | 99 | 834 | 98.4 | 98.5 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_4000+white_5700 | 89.6 | 99.0 | 1540 | 98.4 | 91 | 924 | 98.9 | 98.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+white_4000+white_5700 | 86.3 | 99.0 | 1663 | 98.4 | 98 | 998 | 98.9 | 98.5 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_4000 | 87.0 | 99.0 | 1695 | 98.4 | 97 | 1049 | 98.7 | 98.7 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1623 | 98.4 | 91 | 982 | 98.8 | 98.7 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1495 | 98.3 | 96 | 897 | 98.3 | 98.8 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1519 | 98.3 | 95 | 912 | 98.5 | 97.8 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 86.3 | 99.0 | 1806 | 98.3 | 97 | 1085 | 98.7 | 98.7 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_4000+white_5700 | 87.0 | 99.0 | 1746 | 98.3 | 98 | 1048 | 98.9 | 98.6 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+white_2700+white_5700 | 87.9 | 99.0 | 1604 | 98.3 | 97 | 962 | 98.5 | 98.2 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+white_2700+white_5700 | 89.6 | 99.0 | 1747 | 98.3 | 96 | 1048 | 97.5 | 98.0 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+white_2700+white_4000+white_5700 | 87.9 | 99.0 | 1673 | 98.3 | 93 | 1004 | 98.7 | 98.2 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_4000 | 88.9 | 99.0 | 1390 | 98.2 | 97 | 839 | 98.3 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1430 | 98.2 | 96 | 858 | 96.9 | 98.3 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_4000 | 88.0 | 99.0 | 1533 | 98.2 | 93 | 920 | 98.6 | 98.1 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 88.0 | 99.0 | 1519 | 98.2 | 94 | 912 | 98.9 | 98.0 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 88.0 | 99.0 | 1390 | 98.2 | 97 | 834 | 98.9 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1539 | 98.2 | 97 | 928 | 98.5 | 98.5 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1362 | 98.2 | 96 | 817 | 98.9 | 98.7 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1306 | 98.2 | 97 | 784 | 97.6 | 98.2 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1539 | 98.2 | 94 | 923 | 97.9 | 98.4 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_4000+white_5700 | 89.6 | 99.0 | 1551 | 98.2 | 98 | 931 | 98.8 | 98.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1253 | 98.2 | 98 | 752 | 98.9 | 97.9 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1390 | 98.1 | 99 | 834 | 98.8 | 98.3 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 88.0 | 99.0 | 1603 | 98.1 | 96 | 962 | 98.9 | 98.0 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1409 | 98.1 | 95 | 851 | 97.6 | 98.4 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 88.0 | 99.0 | 1429 | 98.1 | 96 | 857 | 98.9 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1751 | 98.1 | 94 | 1050 | 97.9 | 98.0 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_2700 | 88.9 | 99.0 | 1331 | 98.1 | 98 | 799 | 98.4 | 98.1 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1418 | 98.1 | 97 | 851 | 98.2 | 98.4 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1673 | 98.1 | 95 | 1004 | 98.4 | 98.2 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1585 | 98.1 | 95 | 951 | 97.7 | 98.1 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_2700 | 89.6 | 99.0 | 1474 | 98.1 | 97 | 923 | 98.6 | 98.5 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_5700 | 89.6 | 99.0 | 1566 | 98.1 | 95 | 939 | 98.9 | 98.4 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1341 | 98.1 | 94 | 804 | 98.7 | 98.7 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+white_4000+white_5700 | 87.9 | 99.0 | 1663 | 98.1 | 97 | 1041 | 98.6 | 98.2 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_5700 | 88.9 | 99.0 | 1483 | 98.1 | 98 | 937 | 98.8 | 97.8 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1555 | 98.1 | 96 | 933 | 98.5 | 98.0 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+white_2700+white_4000+white_5700 | 87.9 | 99.0 | 1751 | 98.1 | 92 | 1050 | 98.9 | 98.6 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+white_2700+white_4000+white_5700 | 87.9 | 99.0 | 1703 | 98.1 | 98 | 1022 | 98.6 | 97.6 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_5700 | 88.9 | 99.0 | 1550 | 98.1 | 96 | 930 | 98.8 | 98.2 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+white_4000+white_5700 | 89.6 | 99.0 | 1806 | 98.0 | 94 | 1084 | 98.1 | 97.4 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+white_2700+white_4000+white_5700 | 85.4 | 99.0 | 1806 | 98.0 | 98 | 1086 | 98.6 | 98.5 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1617 | 98.0 | 98 | 970 | 98.5 | 97.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1562 | 98.0 | 89 | 937 | 98.7 | 98.8 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1414 | 98.0 | 93 | 849 | 97.6 | 98.2 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1429 | 98.0 | 98 | 857 | 98.8 | 98.5 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1429 | 98.0 | 97 | 857 | 98.1 | 97.0 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1533 | 98.0 | 98 | 920 | 97.8 | 97.4 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1612 | 98.0 | 91 | 967 | 98.3 | 98.1 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_4000+white_5700 | 87.0 | 99.0 | 1806 | 98.0 | 94 | 1087 | 98.7 | 98.2 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1622 | 97.9 | 95 | 973 | 98.3 | 97.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_4000+white_5700 | 88.9 | 99.0 | 1542 | 97.9 | 97 | 962 | 98.6 | 98.2 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1749 | 97.9 | 97 | 1049 | 97.9 | 97.8 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 86.3 | 99.0 | 1703 | 97.9 | 96 | 1079 | 98.7 | 97.9 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1695 | 97.9 | 96 | 1017 | 98.1 | 97.6 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1746 | 97.9 | 96 | 1048 | 98.2 | 97.9 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+white_2700+white_4000 | 86.3 | 99.0 | 1539 | 97.9 | 97 | 952 | 98.6 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1573 | 97.9 | 97 | 965 | 97.4 | 98.6 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1519 | 97.8 | 94 | 912 | 98.3 | 97.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1474 | 97.8 | 95 | 884 | 98.3 | 97.4 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1806 | 97.8 | 97 | 1084 | 97.9 | 98.0 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+white_2700+white_4000+white_5700 | 87.9 | 99.0 | 1806 | 97.8 | 95 | 1095 | 98.0 | 97.9 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_5700 | 87.0 | 99.0 | 1747 | 97.8 | 89 | 1048 | 98.8 | 98.5 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1626 | 97.7 | 96 | 976 | 97.1 | 97.8 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+white_4000+white_5700 | 88.9 | 99.0 | 1663 | 97.7 | 98 | 1000 | 97.9 | 97.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1603 | 97.7 | 97 | 962 | 98.5 | 97.6 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+white_2700+white_5700 | 88.9 | 99.0 | 1604 | 97.6 | 94 | 965 | 97.7 | 98.0 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1539 | 97.6 | 87 | 934 | 98.2 | 98.3 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1703 | 97.6 | 95 | 1079 | 97.8 | 97.3 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+white_2700+white_4000 | 87.9 | 99.0 | 1539 | 97.6 | 95 | 1005 | 97.0 | 98.3 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1013 | 97.6 | 97 | 608 | 97.9 | 97.0 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1173 | 97.5 | 98 | 704 | 98.3 | 97.1 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1573 | 97.5 | 96 | 965 | 98.3 | 97.7 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1539 | 97.4 | 98 | 985 | 97.9 | 97.2 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_2700+white_5700 | 80.3 | 99.0 | 1747 | 94.6 | 96 | 1092 | 94.9 | 93.3 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 80.2 | 99.0 | 1798 | 94.2 | 96 | 1079 | 94.5 | 94.0 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+deep_red_670+white_2700+white_4000+white_5700 | 78.6 | 99.0 | 1806 | 94.1 | 98 | 1129 | 92.5 | 94.2 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 80.3 | 99.0 | 1749 | 94.0 | 90 | 1049 | 94.8 | 94.3 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+white_2700+white_4000+white_5700 | 79.3 | 99.0 | 1968 | 94.0 | 90 | 1181 | 94.9 | 94.8 | 0.31 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_2700+white_4000 | 80.3 | 99.0 | 1695 | 93.8 | 94 | 1017 | 93.7 | 94.6 | 0.29 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_4000+white_5700 | 80.3 | 99.0 | 1806 | 93.6 | 92 | 1085 | 93.9 | 94.0 | 0.30 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 80.3 | 99.0 | 1821 | 93.6 | 94 | 1092 | 94.6 | 93.2 | 0.29 |

## Bin spread (20 random draws within each LED's wavelength bins, 5th-95th percentile)

| board | visible % | max lm | Rf min | R9 min |
|---|---|---|---|---|
| best fidelity | 89.6–91.0 | 964–1142 | 98.3–98.9 | 93–98 |
| brightest | 75.7–81.4 | 1880–1991 | 91.7–95.8 | 80–96 |
| best gamut | 89.6–90.9 | 1337–1439 | 97.2–98.5 | 83–98 |
| balanced | 89.5–90.8 | 1246–1341 | 97.4–98.4 | 88–97 |
| best smooth | 89.0–90.9 | 1618–1713 | 97.5–98.6 | 92–98 |
| current7 plus one | 86.0–88.3 | 1565–1689 | 98.0–98.7 | 89–99 |
