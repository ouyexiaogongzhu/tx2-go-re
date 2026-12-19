# tx2 Go server 數據隔離 Phase 1 報告（Hybrid scope：bug-prone 家族先行）

**日期**: 2026-12-19（UTC）／執行時間 2026-12-20 02:xx SGT
**Repo**: 235 `~/rea-work/tx2-go-re`，base `779777d`（任務書写 258f404；master 其後多了 2 個 docs commit，258f404 為祖先）
**範圍**: CCP/physique、create format、charlist wire-id 三家族 → `data/wire/` declarative spec 層 + generic validator
**紀律**: 純新增（spec + test），zero runtime blast radius；無改任何 builder logic；cluster（tw2gate 32200/32201）冇郁；編譯只用 `go test`，冇輸出去 `../bin/`；只本地 commit、禁 push（等 Vincent 批准）

## Commits

| hash | 內容 |
|---|---|
| `1249ec0` | test(protocol): data isolation phase 1 — declarative wire specs + generic validator（3 JSON spec + wire_spec_test.go，857 insertions） |
| docs commit（喺 1249ec0 之後，hash 見 git log — 報告無法定自身 hash） | 本報告 |

## 測試結果

`cd src && go test ./internal/protocol/` → **106 PASS / 0 FAIL**（原有 6 個 golden test 全部保留、全綠；新增 6 個 test 全綠）。`gofmt` 新檔干净；`go vet` 通過。

## 完成家族（3/3）

### 1. CCP/physique（`data/wire/physique9.json`）

- Layout：`[school u8][sex u8][face u8][scale f32 LE][hair u8][hairColor u8]`，9B。
- ORIG-verified fixture：`090100000000000080`（school=9 sex=1 face=0 scale=0.0 hair=0 hairColor=128）。
- Byte 源（全部 tx2-runtime）：
  - **ORIG CCP 617B capture**：`capture/t10/t10_origF.txt` frame 020（甲乙）— physique @ abs 213 = tail+17；
  - UX1 lv1 school9 capture：`capture/attr-golden/gU.out` → `lv1School9GoldenHex`（616B）— abs 212 = tail+17；
  - ORIG 0082 charDetail frame 013 — abs 29；
  - commit `fa00a4a`（clamp fix + 57 rows repaired）；ContextForge `pk-6b2b9363`（probe MATCH True）。
- Golden test：builder（`BuildCellPlayerFrame(CCPOrig155)`）輸出喺 spec offset 含呢 9 bytes、byte-exact；**新 full-frame golden** `TestCCPOrig155JiaYiFrame020Parity` — builder 對 ORIG 617B frame 020 逐 byte parity（新發現：frame 020 == UX1 golden + name node 替換 + header len，builder 兩側都 byte-exact 重現）。

### 2. Create format（`data/wire/char_create_c2.json`）

- Wire：`[b8 01][key][c2][varlen BE16?][nameLen u8][name GBK][tail 9B?]`；tail = `sex u8, face u8, rate f32 LE, hair u8, hairColor u8, birthplace u8`（Go parser `server_login.go:2287-2298` 逐 byte 印證）。
- 兩種 client form 並存（`pk-ae5230e0`）：完整 7 參數 vs name-only —— live capture 20261218 嘅 ProbeChar C2 係 name-only（17B、無 tail）；origF frame 009 係 probe form（有 tail，rate=0.0/hc=0x80/bp=0x3f）。
- 值域 `face/hair/hairColor 0..3、birthplace 1..3、sex 1/2`：**全部標 lead**（源＝client UI 選項數，`pk-b0629fbb`/779e03c4.py；wire 不強制 — probe 送 bp=0x3f，Go .raw echo「No 1..3 clamp — wire parity first」）。冇 tx2 實測印證嘅值一律唔入 fixture。
- Stored mapping（create→physique）：school=9 fixed、scale clamp 1.0→0.0、hairColor→0x80 — verified（`fa00a4a` + `pk-6b2b9363` + OGT3/甲乙）；ORIG clamp 精確邊界 = unknown（packed binary 讀唔到）。
- Golden test：spec sample 同 ORIG capture anchor byte-exact；9B tail 按 spec 欄位組裝後 match（fail 報 byte offset diff）。

### 3. Charlist wire-id table（`data/wire/charlist_wireids.json`）

12 條（源：ContextForge `pk-fa385757` minimal set + OWN_CLIENT 追加，over `exports/property_map.json`）：

| name | id | status | 源 |
|---|---|---|---|
| roleName | 19 (0x13) | **verified** | tx2-decompile 0x7e044c（builders_a.go）+ builder msgID 實測一致 |
| aspect | 22 (0x16) | lead | property_map 推導（pk-644dd083 msg 0x56）；無 tx2 capture/decompile 錨 |
| physique | 23 (0x17) | lead | 同上（msg 0x57）；blob 內容已 verified（pk-6b2b9363）但 wire-ID 本身無獨立 tx2 錨 |
| isAlive | 35 (0x23) | **verified** | tx2-decompile 0x9d2fe0（server_gameplay.go:154-164） |
| attrib | 36 (0x24) | lead | pk-fa385757 + bwpack.xml 寬度（v2.4 rule 4：bwpack provenance 未確認） |
| hp | 37 (0x25) | **verified** | pk-558c589d 裁決 + 代碼 call sites + msgID 0xE5 |
| sp | 38 (0x26) | **verified** | pk-558c589d + call sites |
| shapeshift | 45 (0x2d) | **verified** | tx2-decompile 0x7e04ee + builder msgID 實測一致 |
| cash | 24 (0x18) | lead | pk-fa385757 OWN_CLIENT；無 Go builder 用 0x18 |
| pp | 39 (0x27) | **verified** | pk-558c589d + server_gm3.go:965 |
| exp | 40 (0x28) | **verified** | tx2-decompile 0x7ef920 + builder msgID 實測一致 |
| attrib_point | 41 (0x29) | lead | pk-fa385757 OWN_CLIENT；無 Go builder 用 0x29 |

Golden test：table 完整性（12 條、id 唯一、0..0x3f、hex 一致）+ builder msgID 一致性（roleName/shapeshift/exp 經真實 builder 輸出 decoding；hp/sp/pp/isAlive 經 `BuildEntityProperty` formula pin）。

## verified / lead / unknown 統計

| 家族 | verified | lead | unknown |
|---|---|---|---|
| CCP/physique | 9（6 fields + 1 fixture sample + 2 embeddings）| 1（0082 final byte 語義） | 2（SeedChar region、32B vs 617B identity） |
| create format | 14（8 wire fields + 2 capture anchors + 4 mapping rules） | 7（5 range claims + 2 divergences） | 1（tail_extra 6B） |
| charlist wire-id | 7 | 5 | 0 |
| **合計** | **30** | **13** | **3**（另 1 條 hp 寬度 divergence 記喺 wireids spec） |

Quarantine 由 `TestWireSpecDirQuarantine` 機器強制：fixture bytes 只可以嚟自 tx2-*；lead/unknown 欄位唔可以 sits 喺 sample window 入面。

## 發現嘅 divergence（全部如實標註；無改 logic）

1. **SeedChar lv70 tail physique region 解唔開**（unknown）：`goldenCCPHex` tail[17..25] = `00 01 01 00 80 3f 00 00 00` 喺verified layout 下 scale window 非標準、load u16 讀 0x0100 非 0x00c8；替代對齊（physique@16..24 + load@31..32）又 gives sex=0/scale=0x3f800001。兩邊都唔干净 — 唔入任何 fixture，需要全新 lv70 ORIG capture 先至可以 pin。
2. **0082 final byte 語義**（lead）：origF 甲乙 = 0x3f（＝C2 tail byte 8 raw echo，frame 009 rest[8]=0x3f ↔ frame 013 final=0x3f，Go T10 comment 印證）；live acct v 三隻 = 0x01（birthBP=1）。「echo of C2 tail byte 8」以外嘅語義未 resolving；Go 行 stored BirthBP（raw、無 clamp）。
3. **0082 physique 形態分歧**：origF frame 013（甲乙）carry **clamped** 形態（`090100000000000080`）；live 20261218 各行（ProbeChar/T10/T11/X1）carry **unclamped stored** 形態（scale=1.0 `0000803f`、hc raw）。即係話 0082 = stored physique 直送（school force），clamp 只喺 create→store 路徑 — 同 `pk-6b2b9363`「0082 stores rate VERBATIM while CCP uses clamped」一致。Spec 喺 `fields.scale.note` 標明，防止将来 mix 兩源。
4. **C2 rate=1.0 on wire**（lead）：`pk-b0629fbb`「建角恆 1.0」係 client source 講法；repo 入面嘅 live C2 根本無 tail、origF probe 送 0.0 — 「wire 層永遠 1.0」無 tx2-runtime 錨。已 verified 嘅只係 stored clamp 1.0→0.0（OGT3）。
5. **hp/sp/pp 寬度**（unknown）：`pk-558c589d` 裁決文本話 u16，但 Go call sites hp/sp 行 u32le、pp 行 u16le。無 ORIG byte  resolves — 唔由此 table pin 寬度。
6. **0x07 32B vs CCP 617B identity**（unknown，任務書已知矛盾）：spec 只 pin orig155/embedded-9B 知識；32B plain form 無 physique，兩源不可混用。
7. **frame 009 tail_extra 6B**（unknown）：probe C2 BE16 len=20 覆蓋 nameLen+name+15B；Go 只 consume 首 9B，剩 `00 00 00 00 00 01` 無源 — 標 unknown、禁 pin。

## 冇做嘅嘢（scope 紀律）

- 無改任何 builder/logic（spec-as-validation，非 spec-as-source）— 所以無觸發 Map blast radius 流程、無需重跑 parity_diff.py。
- 無 push（等 Vincent 批准）。
- 無郁 cluster/conf-test/cluster.ini/`../bin/`。
- 家族之外的 frame（AoI storm、GM、stall…）留待 per-fix incremental（Hybrid scope 定義）。

## 知識條目引用

- ContextForge MCP `project-knowledge-search/get`：`pk-6b2b9363`（physique fix verified）、`pk-fa385757`（wire-id table）、`pk-644dd083`（propertyDataID 948 條）、`pk-b0629fbb`（V7 建角 0xC2 定讞）、`pk-ae5230e0`（createRole 閘門+兩種 wire form）、`pk-558c589d`（rounds 3-7 propType 裁決）、`pk-39e4a778`（dial2 wb_props dataID）、`pk-09bf33ee`（Hybrid scope 決定）、`pk-6f9708fd`/`pk-538f873c`（APPEARANCE/PHYSIQUE_INFO 結構）。
- Gate：`CF gate: tx2-data-isolation-hybrid count=0 opposing=false`（任務書提供；無前例，屬新問題，按 v2.4 provenance quarantine 執行）。