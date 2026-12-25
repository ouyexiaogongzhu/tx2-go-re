# fix-log 2026-12-25 — AOI 0x0a runs 形（eid 族 0x50/0x70）定案與 builder

任務：fix-log-20261224-aoi-storm-seq.md §6.2 開口（0x50/0x70 族 runs 形與生成實體）。
分支：`fix/aoi-runs5070`（基底 integration/w3-20261224 @ 29fb79e；worktree /tmp/wt-runs5070）。
gate：`CF gate: s1run5070 count=1 opposing=true`（override：pk-0619f1e3 只裁 marker，runs 形仍開）。

## 1. 判定（雙雙定案）

- **族 0x50＝屍體 corpse**（eid=0x500000+idx）。`extract/decompiled/server--__*Server.onBaseAppPacketLocked.c`：`v342-0x500000<0x100000` → `monsterGet` → `onCorpseGetItem`／`onCorpseUse`／`onCorpseCancelUse`。golden 名：蜜蜂／李木精／醉草人＝可採集屍體。
- **族 0x70＝寵物 pet（召喚獸）**（eid=遞增 counter+0x700000）。`server--__*Server.startPet.c`：`*(uint32_t*)v71 = *(uint32_t*)v68 + 0x700000`（counter g_19d6cb8，0xffff 回繞→首隻 0x700001）；`server--petCreditEID.c` 同族判定→`petRecordByEID`。golden：0x700001 小型邪影、0x700002 中型仙鹤，主人「顶顶顶顶地方」。
- ORIG tw2106serverc 本身為 Go binary（`tx2/internal/server.*` 符號，GoReSym＋Ghidra 語料），故函數名可直接對 Go repo 呼名。

## 2. runs 形（KV tagged props；反編譯逐欄位核對＋golden 對账）

生成器（`extract/decompiled/protocol--BuildMonsterTaggedPropsFull.c`、`protocol--BuildSummonedBeastTaggedProps.c`）：

- 屍體＝`BuildMonsterTaggedPropsFull`：
  `<count=9+[k04!=0]+[k1d!=0]+[k1e!=0]> 01 <variant> 03 <u32 k03> [04 <u32 k04>] 13 <u16 k13> 14 <u16 k14> 15 01 16 <u32 k16> 17 <u32 k17> 18 <u8len> <GBK名> 19 <u8len> <GBK稱號> [1d <u32>] [1e <u32>]`
- 寵物＝`BuildSummonedBeastTaggedProps`（count 恆 0x0a、key17 恆零）：
  `0a 01 <variant> 03 <u32 k03> 13 <u16 k13> 14 <u16 k14> 15 01 16 <u32 k16> 17 00000000 18 <u32 k18> 19 <u8len> <GBK名> 1a <u8len> <GBK主人>`

組裝契約（ORIG `protocol--BuildCreateEntity.c`）：pos 後寫 3 個方向角 byte 再接完整 tagged →
0x0a body[20..23]（Go 讀成 u20 u32）＝`[ang0 ang1 ang2 tagged[0]]`、body[24]＝tagged[1]=0x01
（即 chanRunMarker 已修的 01）、runs 槽 body[25:]＝tagged[2:]。**先前視為「u20 variant id」的
高位其實是角度 byte；marker 01 是 tagged[1]，非 runs 內容。** golden u20（3 個測試樣本）：
屍體 0x0a230000/0x0a580000/0x0ab20000（第三角 0x23/0x58/0xb2）、寵物 0x0a000000（角全零）。
全量 20 唯一實體（18 屍＋2 寵）：18 屍第三角 byte 互不相同（0x61/0x2d/0x5d/0xa1/0x5c/0x79/0xef/
0x5b/0x23/0x7c/0xe9/0x58/0xb2/0x09/0x97/0x92/0xf2/0xc2），2 寵全 0x00；上面 3 個只是樣本。

golden 對账（capture/golden-session-1222/analysis/frames.json；18 屍＋2 寵＝20 唯一實體）：

| eid | variant | k03/k04 | k13/k14 | k16/k17 | 名 |
|---|---|---|---|---|---|
| 0x00500cb7..cc2（×11） | 02 | 140/120 | 10021/3178 | 140/120 | 蜜蜂 |
| 0x00500cc3 | 06 | 420/160 | 10003/3040 | 420/160 | 李木精 |
| 0x00500cc4..cc9（×6） | 07 | 490/170 | 10201/3002 | 490/170 | 醉草人 |
| 0x00700001 | 46 | 3200/— | 2321/2321 | 3200/0 | 小型邪影 |
| 0x00700002 | 46 | 3200/— | 2302/2302 | 3200/0 | 中型仙鹤 |

寵物 k18＝2（兩隻皆同；語意未定，ORIG 由呼叫端傳入）。

## 3. 修法（有改碼）

新檔 `src/internal/protocol/aoi_runs5070.go`：

- `ChanAvRunMonsterTaggedFull(variant, k03, k04, k1d, k1e, k16, k17 uint32, k13, k14 uint16, cname, title string) []byte` — 輸出 ORIG 完整 tagged（k04/k1d/k1e=0 整鍵省略，count 公式同步；名／稱號 GBK 編碼、u8 長度截 255）。
- `ChanAvRunSummonedBeastTagged(variant, k03, k16, k18 uint32, k13, k14 uint16, pname, owner string) []byte` — 同上（key17 恆零、count 恆 0x0a）。
- 不與既有 `protocol.BuildMonsterTaggedPropsFull`／`BuildSummonedBeastTaggedProps`（tagged.go，0x35/0x41 prop-update 語意）撞名——那兩個是別 op 的部分重建，0x0a runs 版此前缺。

## 4. 測試（新檔 src/internal/protocol/aoi_runs5070_test.go，4 案）

- `TestChanAvRunMonsterTaggedFullGolden`：蜜蜂／李木精／醉草人 tagged 逐 byte。
- `TestChanAvRunSummonedBeastTaggedGolden`：小型邪影／中型仙鹤 tagged 逐 byte。
- `TestChanAvatarUpdateRuns5070FullFrameGolden`：5 幀**全幀**（9c01 envelope 至 01 尾）byte-exact 重現 wire bytes。
- `TestChanAvRunMonsterTaggedFullOptionalKeys`：k04=0 略鍵、count 回落 9；非空稱號 19 長度前綴；k1d/k1e 尾綴（golden 未覆蓋組合，按反編譯分支固定行為）。
- 結果：`go test ./internal/protocol/ -count=1` → ok（既有全套不變）；`go build ./...` OK；`go vet ./internal/protocol/` OK。

## 5. 殘餘（開口）

1. **呼叫端接線**：Go 的 0x50/0x70 實體生成樹（屍體 spawn／startPet 對應路徑）仍未接 BuildChanAvatarUpdate＋本 builder＋u20 合成（`u20 = tagged[0]<<24 | 角度`）；本次只定 runs 形與 builder。
2. k18（寵物 u32）語意未定；variant byte（02/06/07/46）語意未定（ORIG 參數直傳）。
3. 方向角 3 byte 的編碼（ciDirOrderLegacy→AngleToInt8）未逆向；golden 座標非零（例：蜜蜂 0x500cbf pos=(1211.04,18.92,-306.19)、寵 0x700001 pos=(707.46,138.94,2329.78)）；第三角 byte 逐屍體而異（18 屍 18 個值）、寵物全 0x00，但與朝向的對應未反推。
4. u6 來源：屍體 0x5a／寵物 0x78 由 env key 查表（startPet `g_19d6cb8` 附近的 `g_197e640["cda128"]` 13 字鍵），Go 側對應 config 鍵未接。
