# 15-LED selection

136 combinations of 15 from: royal_blue, blue, cyan, green, lime, amber, pc_amber, red_orange, red, deep_red, violet_405, violet_425, sky_blue, deep_red_670, far_red, white_2700, white_4000. Drive 700 mA each. White mixes maximize TM-30 Rf on the Planckian locus at 2700/4000/6500 K, keeping at least 60% of the brightest white the board can make at each; the *≥500/800 lm* columns instead require that absolute brightness (nan: the board can't reach it). *max lm*: that brightest white, worst of the three CCTs. *Rf min*, *R9 min*, *lm*: the fidelity whites (worst CCT). *smooth*: mean relative RMS difference from the reference illuminant (400-700 nm) of the smoothest white of at least 500 lm (lower = more like daylight/incandescent). Balanced = at least as bright as the current board, within 1 Rf (≥500 lm) of the best such board, then the largest gamut.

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
| best fidelity | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1476 | 98.9 | 97 | 886 | 98.8 | 97.9 | 0.16 |
| brightest | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1695 | 98.0 | 96 | 1068 | 98.9 | 98.0 | 0.19 |
| best gamut | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1405 | 98.9 | 99 | 843 | 98.4 | 98.8 | 0.16 |
| balanced | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1312 | 98.5 | 98 | 799 | 98.6 | 98.4 | 0.22 |
| best smooth | royal_blue+blue+cyan+green+lime+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1338 | 98.3 | 96 | 803 | 98.6 | 98.9 | 0.16 |
| current7 plus one | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1348 | 98.8 | 95 | 809 | 98.4 | 98.1 | 0.18 |

## Pareto front: gamut vs Rf

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1405 | 98.9 | 99 | 843 | 98.4 | 98.8 | 0.16 |
|  | royal_blue+blue+cyan+green+lime+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1583 | 98.9 | 99 | 950 | 98.9 | 98.8 | 0.16 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1476 | 98.9 | 97 | 886 | 98.8 | 97.9 | 0.16 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1474 | 98.8 | 98 | 915 | 98.5 | 98.2 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_4000 | 93.1 | 99.0 | 1533 | 98.7 | 97 | 920 | 98.4 | 98.2 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1312 | 98.5 | 98 | 799 | 98.6 | 98.4 | 0.22 |

## Pareto front: brightness vs Rf (≥500 lm)

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 91.2 | 96.3 | 1301 | 98.7 | 99 | 781 | 99.0 | 98.6 | 0.16 |
|  | royal_blue+blue+cyan+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 91.2 | 96.3 | 1397 | 98.4 | 96 | 838 | 99.0 | 98.7 | 0.16 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1474 | 98.2 | 97 | 923 | 99.0 | 98.5 | 0.22 |
|  | royal_blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 92.4 | 98.7 | 1587 | 98.8 | 98 | 952 | 98.9 | 98.9 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1695 | 98.0 | 96 | 1068 | 98.9 | 98.0 | 0.19 |

## Current 7 + one more LED

| board | LEDs | visible % | Rec.2020 % | max lm | Rf min | R9 min | lm | Rf min ≥500 lm | Rf min ≥800 lm | smooth |
|---|---|---|---|---|---|---|---|---|---|---|
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1348 | 98.8 | 95 | 809 | 98.4 | 98.1 | 0.18 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1556 | 98.7 | 97 | 934 | 98.9 | 98.3 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1573 | 98.7 | 98 | 944 | 98.8 | 97.6 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1557 | 98.7 | 96 | 934 | 98.4 | 98.3 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_4000 | 93.1 | 99.0 | 1533 | 98.7 | 97 | 920 | 98.4 | 98.2 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1272 | 98.7 | 98 | 763 | 98.5 | 98.5 | 0.16 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1624 | 98.6 | 97 | 974 | 98.2 | 98.2 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700 | 90.6 | 99.0 | 1474 | 98.6 | 97 | 884 | 98.9 | 98.7 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 90.5 | 99.0 | 1474 | 98.6 | 97 | 902 | 98.7 | 98.6 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1351 | 98.6 | 96 | 810 | 98.3 | 98.6 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 90.5 | 99.0 | 1533 | 98.5 | 98 | 955 | 98.0 | 98.7 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+far_red+white_2700+white_4000 | 91.5 | 99.0 | 1539 | 98.5 | 96 | 923 | 98.8 | 97.6 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red | 93.1 | 99.0 | 1312 | 98.5 | 98 | 799 | 98.6 | 98.4 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1695 | 98.5 | 93 | 1017 | 98.6 | 98.6 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1496 | 98.5 | 94 | 898 | 98.6 | 98.8 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1416 | 98.5 | 96 | 849 | 98.1 | 98.8 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1623 | 98.5 | 97 | 974 | 98.3 | 98.8 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1418 | 98.4 | 97 | 851 | 98.5 | 98.4 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700 | 91.5 | 99.0 | 1331 | 98.4 | 98 | 799 | 98.6 | 98.0 | 0.18 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+white_2700+white_4000 | 88.9 | 99.0 | 1539 | 98.3 | 98 | 923 | 97.2 | 98.4 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1308 | 98.3 | 97 | 785 | 98.0 | 98.9 | 0.16 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1557 | 98.3 | 96 | 934 | 97.1 | 97.7 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+far_red+white_4000 | 91.5 | 99.0 | 1390 | 98.2 | 97 | 895 | 98.3 | 98.2 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+white_2700+white_4000 | 89.6 | 99.0 | 1695 | 98.2 | 93 | 1017 | 98.6 | 98.1 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_4000 | 90.6 | 99.0 | 1533 | 98.2 | 98 | 920 | 98.1 | 98.5 | 0.21 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 90.5 | 99.0 | 1573 | 98.2 | 99 | 944 | 98.7 | 98.4 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700 | 93.1 | 99.0 | 1474 | 98.2 | 97 | 923 | 99.0 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1409 | 98.2 | 96 | 852 | 98.6 | 98.3 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 88.0 | 99.0 | 1695 | 98.1 | 95 | 1038 | 98.5 | 98.5 | 0.22 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700+white_4000 | 91.5 | 99.0 | 1539 | 98.1 | 96 | 924 | 97.0 | 98.3 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1573 | 98.1 | 98 | 958 | 98.6 | 98.2 | 0.19 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+white_2700+white_4000 | 90.6 | 99.0 | 1695 | 98.1 | 98 | 1017 | 98.5 | 97.8 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1375 | 98.1 | 96 | 825 | 97.9 | 98.4 | 0.16 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1573 | 98.1 | 94 | 944 | 98.1 | 98.1 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700+white_4000 | 91.5 | 99.0 | 1539 | 98.0 | 97 | 968 | 98.1 | 98.3 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1624 | 97.9 | 94 | 974 | 98.1 | 98.0 | 0.23 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1352 | 97.9 | 92 | 825 | 98.5 | 98.7 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_4000 | 93.1 | 99.0 | 1533 | 97.9 | 96 | 921 | 98.1 | 97.8 | 0.25 |
|  | royal_blue+blue+cyan+green+lime+amber+red_orange+red+deep_red+violet_405+violet_425+deep_red_670+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1430 | 97.9 | 95 | 858 | 96.9 | 97.4 | 0.17 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1695 | 97.9 | 96 | 1017 | 98.1 | 98.3 | 0.26 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+sky_blue+deep_red_670+far_red+white_2700 | 93.1 | 99.0 | 1474 | 97.8 | 98 | 923 | 98.0 | 97.8 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+deep_red+violet_405+violet_425+sky_blue+far_red+white_2700+white_4000 | 93.1 | 99.0 | 1564 | 97.7 | 83 | 938 | 98.9 | 98.9 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_425+deep_red_670+far_red+white_2700+white_4000 | 88.8 | 99.0 | 1539 | 97.7 | 94 | 1005 | 98.0 | 97.9 | 0.20 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+violet_405+deep_red_670+far_red+white_2700+white_4000 | 91.4 | 99.0 | 1539 | 97.0 | 91 | 1005 | 96.7 | 97.9 | 0.24 |
|  | royal_blue+blue+cyan+green+lime+amber+pc_amber+red_orange+red+deep_red+sky_blue+deep_red_670+far_red+white_2700+white_4000 | 82.6 | 99.0 | 1695 | 94.3 | 93 | 1017 | 94.1 | 94.1 | 0.26 |

## Bin spread (20 random draws within each LED's wavelength bins, 5th-95th percentile)

| board | visible % | max lm | Rf min | R9 min |
|---|---|---|---|---|
| best fidelity | 92.1–93.1 | 1456–1519 | 97.5–98.7 | 91–98 |
| brightest | 89.6–90.9 | 1603–1719 | 97.3–98.6 | 91–98 |
| best gamut | 92.0–93.1 | 1359–1466 | 97.1–98.4 | 89–98 |
| balanced | 91.8–93.1 | 1243–1312 | 97.5–98.6 | 91–98 |
| best smooth | 92.0–93.1 | 1296–1407 | 96.9–98.6 | 81–98 |
| current7 plus one | 91.7–93.0 | 1319–1399 | 97.0–98.7 | 86–97 |
