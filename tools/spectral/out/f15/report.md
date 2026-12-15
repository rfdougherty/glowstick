# 15-LED selection

136 combinations of 15 from: royal_blue, blue, cyan, green, lime, amber, pc_amber, red_orange, red, deep_red, violet_405, violet_425, sky_blue, deep_red_670, white_2700, white_4000, white_5700. Drive 700 mA each. White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least 60% of the brightest white the board can make at each; the *≥500/800 lm* columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, *lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of the best such board, then the largest gamut.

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
| best fidelity | royal_blue+blue+cyan+green+lime+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1467 | 99.0 | 96 | 880 | 98.7 | 98.4 | 0.19 |
| brightest | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 88.0 | 99.0 | 1968 | 98.7 | 98 | 1189 | 98.9 | 98.6 | 0.22 |
| best gamut | royal_blue+blue+cyan+green+lime+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1467 | 99.0 | 96 | 880 | 98.7 | 98.4 | 0.19 |
| balanced | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1474 | 98.6 | 97 | 884 | 98.9 | 98.7 | 0.20 |
| best smooth | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1645 | 98.6 | 96 | 987 | 98.7 | 99.0 | 0.19 |
| current7 plus one | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1429 | 98.8 | 97 | 857 | 98.9 | 98.9 | 0.19 |

## Pareto front: gamut vs Rf

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1467 | 99.0 | 96 | 880 | 98.7 | 98.4 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1558 | 98.9 | 98 | 963 | 98.6 | 98.1 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1793 | 98.9 | 97 | 1076 | 98.9 | 98.9 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1585 | 98.7 | 98 | 980 | 98.8 | 98.6 | 0.23 |

## Pareto front: brightness vs Rf (≥500 lm)

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1728 | 98.1 | 98 | 1037 | 99.0 | 97.6 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1747 | 98.5 | 97 | 1053 | 99.0 | 98.6 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 88.0 | 99.0 | 1798 | 98.1 | 96 | 1079 | 99.0 | 98.3 | 0.22 |
|  | royal_blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 89.9 | 98.7 | 1822 | 98.7 | 96 | 1093 | 98.9 | 98.4 | 0.20 |
|  | royal_blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 89.9 | 98.7 | 1858 | 98.9 | 98 | 1201 | 98.9 | 98.8 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 88.0 | 99.0 | 1968 | 98.7 | 98 | 1189 | 98.9 | 98.6 | 0.22 |

## Current 7 + one more LED

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1429 | 98.8 | 97 | 857 | 98.9 | 98.9 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1539 | 98.8 | 94 | 923 | 99.0 | 98.7 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 88.0 | 99.0 | 1749 | 98.7 | 96 | 1049 | 98.9 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1556 | 98.7 | 97 | 934 | 98.8 | 98.3 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1673 | 98.7 | 95 | 1004 | 98.8 | 98.6 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_5700 | 90.6 | 99.0 | 1585 | 98.7 | 98 | 980 | 98.8 | 98.6 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 88.0 | 99.0 | 1747 | 98.7 | 98 | 1092 | 98.9 | 98.8 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+white_2700+white_4000+white_5700 | 87.0 | 99.0 | 1968 | 98.7 | 98 | 1181 | 98.8 | 98.8 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 88.0 | 99.0 | 1822 | 98.6 | 98 | 1093 | 98.8 | 98.6 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1519 | 98.6 | 95 | 912 | 99.0 | 98.5 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1550 | 98.6 | 96 | 930 | 99.0 | 98.0 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1626 | 98.6 | 97 | 976 | 99.0 | 98.6 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_4000+white_5700 | 89.6 | 99.0 | 1806 | 98.6 | 96 | 1085 | 98.9 | 98.9 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1474 | 98.6 | 97 | 884 | 98.9 | 98.7 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1612 | 98.6 | 98 | 967 | 99.0 | 98.2 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1751 | 98.5 | 92 | 1050 | 98.9 | 98.7 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 86.3 | 99.0 | 1806 | 98.5 | 98 | 1084 | 98.6 | 98.2 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 88.0 | 99.0 | 1806 | 98.4 | 92 | 1084 | 98.9 | 98.2 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1390 | 98.4 | 99 | 834 | 98.8 | 98.5 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1749 | 98.4 | 96 | 1049 | 98.8 | 98.2 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1695 | 98.3 | 95 | 1030 | 98.4 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_5700 | 89.6 | 99.0 | 1747 | 98.3 | 96 | 1089 | 98.9 | 98.1 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1617 | 98.3 | 97 | 973 | 99.0 | 98.8 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1746 | 98.3 | 98 | 1048 | 98.8 | 98.9 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_5700 | 88.9 | 99.0 | 1604 | 98.3 | 98 | 963 | 98.8 | 97.8 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+white_2700+white_4000+white_5700 | 87.9 | 99.0 | 1806 | 98.3 | 98 | 1085 | 98.7 | 98.1 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1539 | 98.2 | 98 | 938 | 97.2 | 98.3 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1695 | 98.2 | 93 | 1017 | 98.7 | 98.1 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1798 | 98.2 | 95 | 1079 | 98.1 | 97.7 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1533 | 98.2 | 98 | 920 | 98.1 | 98.7 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1623 | 98.2 | 97 | 974 | 98.5 | 98.8 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1573 | 98.1 | 98 | 959 | 98.6 | 98.2 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 88.0 | 99.0 | 1798 | 98.1 | 96 | 1079 | 99.0 | 98.3 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1695 | 98.1 | 98 | 1017 | 98.5 | 97.7 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1806 | 98.1 | 96 | 1093 | 98.5 | 98.4 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1822 | 98.1 | 96 | 1093 | 98.1 | 97.8 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_4000+white_5700 | 88.9 | 99.0 | 1663 | 98.0 | 96 | 1064 | 98.8 | 98.3 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 90.6 | 99.0 | 1749 | 98.0 | 95 | 1049 | 98.1 | 98.0 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1603 | 98.0 | 92 | 962 | 99.0 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_5700 | 90.6 | 99.0 | 1747 | 98.0 | 98 | 1074 | 98.3 | 98.5 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+white_2700+white_4000+white_5700 | 89.6 | 99.0 | 1968 | 97.8 | 96 | 1213 | 98.1 | 97.7 | 0.28 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1703 | 97.8 | 96 | 1052 | 98.4 | 98.1 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_4000+white_5700 | 90.6 | 99.0 | 1806 | 97.7 | 89 | 1084 | 98.4 | 98.3 | 0.27 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+white_2700+white_4000+white_5700 | 88.9 | 99.0 | 1806 | 97.7 | 97 | 1093 | 97.1 | 97.4 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+white_2700+white_4000+white_5700 | 80.3 | 99.0 | 1968 | 94.4 | 94 | 1181 | 93.6 | 94.4 | 0.28 |

## Bin spread (20 random draws within each LED's wavelength bins, 5th-95th percentile)

| board | visible % | max lm | Rf min | R9 min |
|---|---|---|---|---|
| best fidelity | 89.1–91.0 | 1407–1545 | 97.1–98.6 | 74–96 |
| brightest | 86.0–88.1 | 1864–1988 | 97.6–98.6 | 89–98 |
| best gamut | 89.1–91.0 | 1407–1545 | 97.1–98.6 | 74–96 |
| balanced | 89.5–90.8 | 1414–1503 | 97.3–98.6 | 90–98 |
| best smooth | 89.2–91.1 | 1616–1715 | 97.4–98.7 | 88–97 |
| current7 plus one | 89.1–91.0 | 1373–1511 | 97.4–98.5 | 79–96 |
