# probe-expand 20261230 coverage map (case -> wire family)

Registry: protocol.json v2 (181 = up 36 + down 145); frozen frames sha256 d8c16d73686a41b97b656434cdbac51528784f4ca982284ea2ca7d145aaa47ad
Cases total: 97 (14 baseline + 59 probe-expand + 24 probe-expand2). Registry families with a case: 64/181 envelope-level; probe-expand2 adds content-layout roundtrip for the 12 ledger families (pk-a03df28d envelopes 6-13, pk-9eca2ba0 bd 14 forms) that had 0 schema cases — see reports/probe-expand2-20261230/report.md.

Uncovered registry families (117): all 9c01|<op>|<len> dispatch variants except 0a|48 and 0c|21 (mechanism already cased); plus 8 cheatsheet ids with no golden sample (w5p01/03..10 stay NOT_RUN). probe-expand2 note: 0x33 golden frames are 44B with NO len field (correction to the ch9c01-data envelope claim for 0x33); bd|30 lead 0x2c content 12B is an extra registry lead outside the 14-form library.

| case | registry family | dir | evidence |
|---|---|---|---|
| w5e01_b801_token | b801|48 | - | baseline (commit 9021ee3) |
| w5e02_space_data | 0008 | - | baseline (commit 9021ee3) |
| w5e03_create_entity | 9c01|0a|48 | - | baseline (commit 9021ee3) |
| w5e04_enter_aoi | 9c01|0c|21 | - | baseline (commit 9021ee3) |
| w5p01_property_lv | (tolerance probe; 0x41 prop frame, no registry key) | - | baseline (commit 9021ee3) |
| w5p02_reply_envelope | 00ff | - | baseline (commit 9021ee3) |
| w5p03_version_point_identity | (cheatsheet 0x39; no golden registry key) | - | baseline (commit 9021ee3) |
| w5p04_version_point_summary | (cheatsheet 0x3a; no golden registry key) | - | baseline (commit 9021ee3) |
| w5p05_resource_fragment | (cheatsheet 0x3b; no golden registry key) | - | baseline (commit 9021ee3) |
| w5p06_set_game_time | (cheatsheet 0x04; no golden registry key) | - | baseline (commit 9021ee3) |
| w5p07_control_entity | (cheatsheet 0x35; no golden registry key) | - | baseline (commit 9021ee3) |
| w5p08_voice_data | (cheatsheet 0x36; no golden registry key) | - | baseline (commit 9021ee3) |
| w5p09_restore_client | (cheatsheet 0x37; no golden registry key) | - | baseline (commit 9021ee3) |
| w5p10_restore_baseapp | (cheatsheet 0x38; no golden registry key) | - | baseline (commit 9021ee3) |
| w5p11_probe_expand | 0001|6 | up | frames.json:frame417 |
| w5p12_probe_expand | 0100|20 | up | frames.json:frame413 |
| w5p13_probe_expand | 0401|6 | up | frames.json:frame412 |
| w5p14_probe_expand | a100|163 | up | frames.json:frame410 |
| w5p15_probe_expand | b801|10 | up | frames.json:frame419 |
| w5p16_probe_expand | b801|19 | up | frames.json:frame422 |
| w5p17_probe_expand | b801|31 | up | frames.json:frame1783 |
| w5p18_probe_expand | b801|35 | up | frames.json:frame1204 |
| w5p19_probe_expand | b801|39 | up | frames.json:frame8403 |
| w5p20_probe_expand | b801|40 | up | frames.json:frame4679 |
| w5p21_probe_expand | b801|41 | up | frames.json:frame4970 |
| w5p22_probe_expand | b801|410 | up | frames.json:frame40096 |
| w5p23_probe_expand | b801|44 | up | frames.json:frame10663 |
| w5p24_probe_expand | b801|46 | up | frames.json:frame8443 |
| w5p25_probe_expand | b801|479 | up | frames.json:frame2056 |
| w5p26_probe_expand | b801|487 | up | frames.json:frame38976 |
| w5p27_probe_expand | b801|49 | up | frames.json:frame15370 |
| w5p28_probe_expand | b801|50 | up | frames.json:frame4363 |
| w5p29_probe_expand | b801|51 | up | frames.json:frame8586 |
| w5p30_probe_expand | b801|55 | up | frames.json:frame8451 |
| w5p31_probe_expand | b801|58 | up | frames.json:frame8399 |
| w5p32_probe_expand | b801|65 | up | frames.json:frame37790 |
| w5p33_probe_expand | b801|68 | up | frames.json:frame8768 |
| w5p34_probe_expand | b801|688 | up | frames.json:frame1762 |
| w5p35_probe_expand | b801|69 | up | frames.json:frame3870 |
| w5p36_probe_expand | b801|72 | up | frames.json:frame50312 |
| w5p37_probe_expand | b801|745 | up | frames.json:frame38562 |
| w5p38_probe_expand | b801|75 | up | frames.json:frame15338 |
| w5p39_probe_expand | b801|77 | up | frames.json:frame8969 |
| w5p40_probe_expand | b801|81 | up | frames.json:frame49768 |
| w5p41_probe_expand | b801|84 | up | frames.json:frame16178 |
| w5p42_probe_expand | b801|86 | up | frames.json:frame48741 |
| w5p43_probe_expand | b801|88 | up | frames.json:frame13465 |
| w5p44_probe_expand | b801|94 | up | frames.json:frame2538 |
| w5p45_probe_expand | f754|8 | up | frames.json:frame0 |
| w5e05_probe_expand | 0005 | down | frames.json:frame1279 |
| w5e06_probe_expand | 0006 | down | frames.json:frame427 |
| w5e07_probe_expand | 0007 | down | frames.json:frame1311 |
| w5e08_probe_expand | 000f | down | frames.json:frame38150 |
| w5e09_probe_expand | 0080 | down | frames.json:frame448 |
| w5e10_probe_expand | 0081 | down | frames.json:frame449 |
| w5e11_probe_expand | 0082 | down | frames.json:frame438 |
| w5e12_probe_expand | 00c1 | down | frames.json:frame2562 |
| w5e13_probe_expand | 00c3 | down | frames.json:frame2564 |
| w5e14_probe_expand | 00c4 | down | frames.json:frame2566 |
| w5e15_probe_expand | 00cb | down | frames.json:frame2576 |
| w5e16_probe_expand | 00cc | down | frames.json:frame2577 |
| w5e17_probe_expand | 00cd | down | frames.json:frame2578 |
| w5e18_probe_expand | 00d3 | down | frames.json:frame2560 |
| w5e19_probe_expand | 00d6 | down | frames.json:frame2558 |
| w5e20_probe_expand | 00d7 | down | frames.json:frame2556 |
| w5e21_probe_expand | 00e3 | down | frames.json:frame2572 |
| w5e22_probe_expand | 00e4 | down | frames.json:frame2574 |
| w5e23_probe_expand | 00e5 | down | frames.json:frame2568 |
| w5e24_probe_expand | 00e6 | down | frames.json:frame2570 |
| w5e25_probe_expand | 9801|10 | down | frames.json:frame498 |
| w5e26_probe_expand | 9801|39 | down | frames.json:frame38147 |
| w5e27_probe_expand | 9c01|ack | down | frames.json:frame424 |
| w5e28_probe_expand | a4ff | down | frames.json:frame411 |

## probe-expand2 additions (20261230, branch proto/probe-expand2)

| case | fid | dir | evidence |
|---|---|---|---|
| w5e29_ch9c01_33_position|msg_ch9c01_33_position|s2c|protocol.json:9c01|33|44 (golden) |

| w5e30_ch9c01_props_bb|msg_ch9c01_props_bb|s2c|protocol.json:9c01|bb|85 (golden) |

| w5e31_ch9c01_props_c7|msg_ch9c01_props_c7|s2c|protocol.json:9c01|c7|26 (golden) |

| w5e32_ch9c01_props_c1|msg_ch9c01_props_c1|s2c|protocol.json:9c01|c1|23 (golden) |

| w5e33_bd_06_14|msg_ch9c01_props_bd|s2c|protocol.json:9c01|bd|32 (golden) |

| w5e34_bd_07_9|msg_ch9c01_props_bd|s2c|props-deep (synthetic) |

| w5e35_bd_1d_39|msg_ch9c01_props_bd|s2c|protocol.json:9c01|bd|57 (golden) |

| w5e36_bd_1d_42|msg_ch9c01_props_bd|s2c|protocol.json:9c01|bd|60 (golden) |

| w5e37_bd_20_9|msg_ch9c01_props_bd|s2c|protocol.json:9c01|bd|27 (golden) |

| w5e38_bd_21_5|msg_ch9c01_props_bd|s2c|props-deep (synthetic) |

| w5e39_bd_2a_15|msg_ch9c01_props_bd|s2c|protocol.json:9c01|bd|33 (golden) |

| w5e40_bd_2b_6|msg_ch9c01_props_bd|s2c|protocol.json:9c01|bd|24 (golden) |

| w5e41_bd_2d_5|msg_ch9c01_props_bd|s2c|protocol.json:9c01|bd|23 (golden) |

| w5e42_bd_5a_5|msg_ch9c01_props_bd|s2c|props-deep (synthetic) |

| w5e43_bd_5b_5|msg_ch9c01_props_bd|s2c|props-deep (synthetic) |

| w5e44_bd_5d_37|msg_ch9c01_props_bd|s2c|protocol.json:9c01|bd|55 (golden) |

| w5e45_bd_5e_37|msg_ch9c01_props_bd|s2c|props-deep (synthetic) |

| w5e46_bd_6c_9|msg_ch9c01_props_bd|s2c|props-deep (synthetic) |

| w5p46_bc01_uplink|msg_bc01_uplink|c2s|src/internal/server/bc01_seq_ack_golden_test.go (golden) |

| w5p47_b801_move02|msg_b801_move02|c2s|protocol.json:b801|31 (golden) |

| w5p48_b801_move03|msg_b801_move03|c2s|protocol.json:b801|39 (golden) |

| w5p49_b801_83_summoncast|msg_b801_83_summoncast|c2s|movecap.pcap (synthetic) |

| w5p50_b801_bd_petcmd|msg_b801_bd_petcmd|c2s|movecap.pcap (synthetic) |

| w5p51_b801_bd_emote|msg_b801_bd_emote|c2s|movecap.pcap (synthetic) |
