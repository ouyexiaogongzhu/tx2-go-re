# P1 五條主線判定案例（tools/p1_mainline.py）

判定器讀 `run/framelog-<RUNID>.log`（重用 `tools/family_parity.py` 的
`TRIGGER`/`HEXLINE` 行格式與 `golden_census.down_group` R2 v1.1 family keying）、
`run/cluster-manual-<RUNID>.log` 的 `key0-drop` 行、`run/facts-ent-<RUNID>.jsonl`。

## 判定定義（downlink family key）

| # | 主線 | PASS 條件 | FAIL reason 範例 |
|---|---|---|---|
| M1 | 登入→選角→進世界 | tx 族 `0080`/`0081`/`0082`/`0005`/`0006`/`0007`/`0008` 全出現，且 ≥1 個 `9c01|0a|*` 族 | `missing:0080,0081,...` |
| M2 | NPC 對話 0xA6 | tx 族 `a600` 出現，且同 run 有 keyed（ChannelKey≠0，pkt[2..5]）tx `b801` companion 幀 | `missing:a600,keyed-b801` |
| M3 | 場景物件 full spawn | 相異 `9c01|0a|<len>` 族 ≥2 | `missing:aoi-families>=2` |
| M4 | 移動／過圖 | tx 族 `9801|33`（33B chan98）、`0008`、`000f` 全出現 | `missing:9801|33,000f` |
| M5 | 重新登入（二次 enterWorld） | ≥2 個 framelog session（`sid=` 欄）各出現 `9c01|0a|*` tx；否則 facts `entry_requested` ≥2；否則（無 sid 欄時）tx `9c01|0a|*` 幀 ≥2 | `missing:second-enterWorld` |
| key0-drop | 幽靈幀閘 | cluster log `key0-drop` 行，排除 ghost（14B `hex[12:14]==05`／18B `==0b`）後 ==0 | `non-ghost:5` |

輸出：全過 → 一行 `P1 MAINLINE: PASS M1..M5`；任一敗 → 每個敗判定一行
`P1 MAINLINE: FAIL <judge> reason=<...>`；另印 `key0-drop total=N ghost=N non-ghost=N`。
exit code：全過 0，任一敗 1（可當閘）。

## 假設（工單文字 vs 實測差異，寫明以避免誤讀）

1. **M1「上行」**：計劃表寫「0080/0081/0082 uplink 決策有」，但實測
   framelog 中 0080/0081/0082 只以 **tx（下行回應族）** 出現
   （30b456d：`0080`×6／`0081`×3／`0082`×6，rx 端只有 a1/0001/b8 形），
   rx 端無此 prefix。判定以 tx 族出現為準。
2. **M5 session 定義**：framelog 有 `sid=` 欄，故主定義為「同 run 兩個
   session 各有 enterWorld（`9c01|0a|*` tx）」；若行內無 `sid=` 欄
   （未來格式變更），退化為「enterWorld 幀出現 ≥2 次」（`9c01|0a|*` tx 計數）；
   facts `entry_requested` ≥2 亦可當第二段證據。
3. **M4 key 形**：`9801|33` 是 down_group 的**長度變體** key
   （`9801|%d` % 幀長 → 33B chan98 幀），非 hex op；計劃表另處寫 `9801|39`
   屬不同長度變體，本判定器按工單只認 `9801|33`。
4. **ghost 定義**：14B 且 `hex[12:14]=="05"`、18B 且 `hex[12:14]=="0b"`
   的 key0-drop 視為 ghost 排除；其餘 drop 皆計 non-ghost，要求 ==0。
5. **判定簡化（計劃表偏離披露）**：M3 只驗相異 `9c01|0a|*` 族 ≥2，
   未實作「數量與 golden 範圍一致」（任何長度皆收，自測自身用
   49/82B）；M4 只驗 `9801|33`/`0008`/`000f` 出現，未查幀是否
   keyed；M5 只數 facts `entry_requested`，未查幀仍 keyed／
   extra=0／facts 有實體決策。緩解：key0-drop non-ghost==0 閘
   間接保證送達幀帶 key（推論）；extra=0 屬 parity_gate 職責，
   不在本工具。

## 實跑證據（2026-12-27，base 1f135c9）

```
$ python3 tools/p1_mainline.py --run obs-6bb39c6c
M1 FAIL missing:0080,0081,0082,0005,0006,0007,0008,9c01|0a
M2 FAIL missing:a600,keyed-b801
M3 FAIL missing:aoi-families>=2
M4 FAIL missing:9801|33,0008,000f
M5 FAIL missing:second-enterWorld
key0-drop total=0 ghost=0 non-ghost=0
P1 MAINLINE: FAIL M1 reason=missing:0080,0081,0082,0005,0006,0007,0008,9c01|0a
（M2..M5 同形 FAIL 行；exit 1）

$ python3 tools/p1_mainline.py --run 30b456d
M1 PASS
M2 PASS
M3 PASS
M4 FAIL missing:9801|33,000f
M5 PASS
key0-drop total=8 ghost=3 non-ghost=5
P1 MAINLINE: FAIL M4 reason=missing:9801|33,000f
P1 MAINLINE: FAIL key0-drop reason=non-ghost:5
（exit 1）
```

`obs-6bb39c6c`：登入在選角前中斷（facts 1 筆 entry_requested 後
`entry_decision deny no_char`），無任何主線 tx → M1–M5 全敗。
`30b456d`：M1/M2/M3/M5 有完整證據（3 個 session 進世界、a600+keyed b801、
15 個 `9c01|0a|*` 族），敗在 M4（無 33B chan98 幀、無 `000f`）與
key0-drop（8 drop 中 3 ghost，5 筆 non-ghost：44B×2、49B×3）。

自測：`python3 tools/p1_mainline_test.py` →
`p1_mainline_test OK: M1..M5 judges + key0-drop ghost exclusion`。
