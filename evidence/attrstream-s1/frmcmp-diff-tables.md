# S1 attrstream — frmcmp 三格式逐字節對拍（2026-12-20）

ORIG 實發 = tw2106serverc v1.0.106 實捕（capture/t10/t10_origF.txt frame 020，char 甲乙，lv1 school9）。
Go 實發 = S3 重建 cluster 實捕（235，probe_g5 live，TW2_CCP_MODE=orig155，char S1a155c，lv1 school9）。


## 格式 1/3：orig155 — ORIG frame 020 (617B) vs Go live (620B)

- A (ORIG) len=617 name@191 (4B GBK)
- B (Go)   len=620 name@191 (7B GBK)
- name-dependent body-len field [2:4] BE16: ORIG=0x0265 Go=0x0268（隨 name 長度 4B→7B 合法變化，非 divergence）
- attr blob 155B (both @36..190, after [00 07][len2]+32B header): 0 byte diff(s)
- outside name node: 0 byte diff(s)
- **verdict: BYTE-EXACT（除 name node 外逐字節一致）**

補充：同名（甲乙）builder-level 對拍由 `go test -run TestCCPOrig155JiaYiFrame020Parity` 鎖死（full-frame 617B 逐 byte 比對，含 155B attr blob）——見 wire_spec_test.go。


## 格式 2/3：plain32 — Go live (36B frame / 32B body)

- frame len=36 body len=32
- [spaceID u32]=(1,) [field2 vehicleID]=(0,) 6×f32 pos=(1582.0, 1.0, -302.0, 0.0, 0.0, 0.0)
- ORIG 實發對照：**無** — ORIG binary 從不發 32B plain 形（ORIG world-entry 0007 一律 617B orig155 形）；plain32 係 dial2 世界入口形（claim gui-enters-world-20261122），唔係 ORIG 實捕形。
- 結論：plain32 無 ORIG byte-exact 憑據，**deprecated**（spec 層；ccp.go 讀碼另開 divergence ticket）。


## 格式 3/3：zword739 — Go live (811B frame / 807B body)

- frame len=811 body len=807（[00 07][BE16 0x0327] + body）
- ORIG 實發對照：**無** — 無任何 ORIG 實捕發過 zword 78-row 形（PROBLEMS.md G1：server-side proven, real-client unaccepted）。
- 對照基準降級為 zword 語料 invariant（BuildCellPlayerAttrStream @0x7fba20 decompile）：78-row attrValues + runs r1(3)/r2(8)/es/pyEs/skillMem/soul + namelen+name + 28B golden tail constants。
- golden tail constants 28B（@body 尾）：MATCH
- 結論：zword739 無 ORIG byte-exact 憑據，**deprecated**（zword 語料只作平手 tie-breaker 用——本輪無平手）。


## canonical 判定

| 格式 | ORIG byte-exact | 憑據 | 判定 |
|---|---|---|---|
| orig155 | YES（除 name node 外 0 diff；同名 full-frame 逐 byte 一致） | t10_origF frame 020 + UX1 616B + golden #013 + TestCCPOrig155JiaYiFrame020Parity | **canonical** |
| plain32 | NO（ORIG 無此形） | dial2 claim gui-enters-world-20261122（非 ORIG） | deprecated |
| zword739 | NO（無 ORIG 實捕） | zword decompile invariant（tx2-decompile） | deprecated |

平手裁決未觸發（orig155 直接勝）；R.2 attrstream_table.json 66/78 行有源表僅作參照（行身份/寬度語料，非 final ORIG bytes）。
