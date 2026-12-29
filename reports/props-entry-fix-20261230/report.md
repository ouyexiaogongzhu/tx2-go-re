# Lane ⑪ props-entry-fix：入口接通 flushInventoryPend→0xBB 包序（proposal P1 最小補丁）

CF gate: props-entry-fix count=0 opposing=false（無前例，屬新問題；manager 代提）
台帳：pk-2ed6f5d3（ORIG 93,737 包標準答案）＋ lane ⑧ props-rca（commit f519616e，`reports/props-rca-20261230/`）
base：proto/props-rca tip f519616（worktree wt-fix）

## 1. diff 摘要（file:line＋行數）

| 檔 | 位置 | 內容 |
|---|---|---|
| `src/internal/server/server_login.go` | :2584-2587（`s.aoiEnter(e)` 後 +4 行） | 入口路徑接通 `s.flushInventoryPend(e)`——ORIG aoiEnter.func9 @0x977400 尾調 flushInventoryPend，Go 原本冇接 |
| `src/internal/server/server_sync.go` | :303-317（flushInventoryPend 空殼 → 實作，+15/-4） | 簽名改 `flushInventoryPend(e *aoiEntry)`：迭代 `e.Inventory` 逐格送 0xBB；空背包發 0 幀（ORIG 錨0 實測 bb=0） |
| `src/internal/server/server_sync.go` | :319-325（新增 sendResInsertRow，+7） | 0xBB 幀裝 helper：eid u32LE ＋ `BuildResInsertBBBody(...)[4:]`（builder 已含前導 eid，同 sendExchangeItemRows 嘅 [4:] 剝法），經 `chanSeqSend/chanMethodFrame` 發 |
| `src/internal/server/server_sync.go` | :1550-1561（sendResInsert 修正 0x12 錯位，+12/-9） | 簽名改 `sendResInsert(e *aoiEntry, slot store.InvSlot)`：由 placeholder `BuildUpdateEntity(...,0x12,...)` 改送真 0xBB 物品卡（kind=0/page/pos） |
| `src/internal/server/server_gameplay.go` | :3164-3171（tradeGrant caller 適配，+5/-5） | 唯一 caller：append 後送 `(recv, slot)`，語義不變 |
| `src/internal/server/props_entry_flush_test.go` | 新檔 +103 行 | 單元測試 ×3（見 §2） |

Ponytail 最小 diff：4 檔淨 +36/-15（src）＋1 測試檔；冇新增選項／抽象層；P2（c7/bd）P3（bd 多形／c1／cdur pickle）全部冇做。

## 2. 測試（命令＋退出碼）

| 測試 | 命令 | 結果 |
|---|---|---|
| (a) src 全套 | `cd src && GOWORK=off go test ./...` | **exit 0**（全 ok，server 60.4s；補丁後重跑，0 退化） |
| 新單測 | `GOWORK=off go test ./internal/server/ -run "TestEntryFlush\|TestSendResInsert" -v` | **3/3 PASS**：①空背包 0 幀＋雙格逐幀 byte-exact vs `BuildResInsertBBBody`；②`sendResInsert` msgID=0xbb（0x12 placeholder 釘死回歸） |
| Golden 對照 | `TestEntryFlushGoldenAnchor1Fields`（ORIG 錨1 pkt85 fixture，props_ops.csv 逐欄） | **PASS**：木弓 1104 page0/pos1 kind0 → len 67、pres1、nameLen4 木弓 GBK c4beb9ad、type1/stype10、pr250、rpr62、wt50、lv5、mwrap1、cwrap1、other0、str2len0、pad30 全 0 |
| (b) probe schema-check（73 case 庫） | `python3 tools/probe/orig_prober.py schema-check` | **exit 0**：`schemas=19 roundtrip_ok=9 failed=0 not_run=10`，GATE failed=0——與補丁前基線全同，0 退化 |
| (c) m1_check.py | `python3 tools/capture/m1_check.py --dir capture/golden` | `M1=FAIL sessions=0`——M1 需 ≥3 個 session-v2 實機 world capture（golden 庫只有 v1 37 檔），屬 live 驗證工具，離線無輸入 → **NOT_RUN（待 live）**；cross_check.py 同理需雙側 live capture → **NOT_RUN** |

## 3. live 驗證（NOT_RUN——由 manager 安排 A/B）

本 lane 唔掂 VM／唔重啟叢集。待 live 清單：

1. 補丁版本 live 登錄入世界：入口窗（up 08 enableEntities 前後）應出現 bb 族（背包每格 1 幀 0xBB，空背包 0 幀）；對照補丁前 6/6 session 同窗全 0。
2. 判決門檻（lane ⑧ 證偽條款）：≥1 個 session 收齊 props 族且 client 持續 ack >60s（對照凍結窗 5m13s 斷線基準）→ 因果成立；全部仍凍結 → props 族缺失非根因，回滾本補丁並記 CORRECTION。
3. tradeGrant（交易給物）路徑回歸：0xBB 應取代舊 0x12 placeholder（server log `sendResInsert: eid=… item=…`）。
4. m1_check.py／cross_check.py Golden 對照（需 live capture 後跑）。

## 4. 證據鏈（契約⑮合規）

- ORIG 偽代碼：`aoiEnter.func9` @0x977400 → `flushInventoryPend` @0xa23d80（+0x2f8 pend、+0x2e0 slice、0x58 stride、空 slice 0 發）；`BuildResInsert` @0x7eca20 尾調 BuildEntityClientMethod(0xffffffbb)；`sendResInsert` @0xa22860（lane ⑧ report §3 表）。
- Go 源碼：`server_login.go:2583`（aoiEnter 落點）、`server_sync.go:303`（空殼 stub 全庫無 caller）、`server_sync.go:1550`（0x12 錯位）、`build_stall.go:251`（真 builder，原只掛 0x99 換裝路徑 `sendExchangeItemRows`）。
- ORIG 實測：bb 4/4 有背包錨 +0.0s 跟隨 up 08；錨0 空背包 bb=0；Go 6 停滯 session 同窗 bb/bd/c7/c1 全 0（pk-2ed6f5d3＋lane ⑧ §2）。

## 5. 矛盾／風險

- lane ⑧ 僅證 correlation（ORIG 5/5 有 props 族 vs Go 6/6 全 0），未證因果；§3.2 證偽條款生效前唔算根因定案。
- ORIG bb 由 client up 08 後 +0.0s 觸發；本補丁喺 `s.aoiEnter(e)` 後同步發，時序係「server 入口窗即發」而非「client up 08 驅動」——位元形一致，時序近似（ORIG func9 亦係入口 closure，非 up-link handler）。
- P2 未做（c7 空手 0.0、bd 0x06 入口推一次）：若 live 驗證顯示 bb 補上後仍缺 c7/bd 才凍結，另開 lane 按 P2 擴。
