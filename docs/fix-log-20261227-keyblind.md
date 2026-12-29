# fix/key-blind — key0-audit §4-G 非零錯 key 13 站（2026-12-27）

- base `17585db`（integration/w3-20261224），branch `fix/key-blind`，worktree `~/rea-work/tx2-go-re-wt-keyblind`
- 依據：`/home/vincent/rea-work/tx2/reports/obs-v3.2/key0-audit.md` §4-G（L75）「非零錯 key（GATE 盲區）13 站」
- 範圍：13 站參數語義修正＋`BuildForcedPosition` builder 參數拆分＋回歸測試。不改 protocol.json／golden、不 push、不重啟。

## 根因

1. **`BuildEntityProperty`（第4參 flags）**：flags 直通 `BuildClientInterface` 的 a5 槽（`builders_a.go` 內 `BuildClientInterface(msgID, body, len, len, flags, a7)`），即 b8/9c/bc 信封 key 槽 `pkt[2:6]`。8 站把 flags 槽填 `1` → 幀帶 key=1 出閘；keystamp「只蓋零槽」（`server_core.go` rawSend，Manager 2026-12-27 裁定）對非零槽不動 → 錯 key 直達客端。
2. **`BuildForcedPosition`（a5）**：go-re 把 ORIG 三個尾參併成兩個。ORIG `protocol.BuildForcedPosition__7fe9e0.c`：幀 a5 槽＝param_7、幀 a6 槽＝param_8、**methodID 選擇器＝param_9**（`stack+0x58`，`u8(param_9)` 或 ciID 預設 0x34）。17585db 的 `(a5, a6)` 讓同一參數既選 methodID 又落 key 槽 → 5 站傳 `s.forcedPosID`（0x34）或 `-1`（0xFFFFFFFF）→ 幀 key 槽＝0x34／0xFFFFFFFF。
3. **golden 導向**：`data/wire/golden_shapes.json` 內 `inner_op=0x0034`（forcedPosition）只有 b8／9c 兩形，key 槽樣本皆為 `0x8a3d85ba`（session channel key）；golden-1222 全 40,967 下行幀 key 槽非零（questAccept 註記，`server_quest.go:98-104`）。故正確值＝`sess.ChannelKey`，與已修 keyed 家族（quest/npcKey 12 站）一致。

## 修法

- **builder**（`src/internal/protocol/builders_a.go`）：`BuildForcedPosition(..., a5, a6)` → `(..., key, a6, methodSel)`，methodID 只由 methodSel 推導，key 槽原樣入幀。既有序列化行為不變：`(0,0)`→裸 `[00][msgID][36B]`、`(0xffffffff,0)`→`[b8 01][ffffffff][34]…`（golden169/wire_spec 原斷言 hex 逐一保留通過）。
- **EntityProperty 8 站**：key 槽 `1` → `sessKeyOf(...)`（單收端站，`server_core.go` 新增 nil-safe helper 回 `uint64(sess.ChannelKey)`）：
  - `server_corpse.go:64` pushCorpsePickable（killer.Sess）
  - `server_corpse.go:156` onCorpseGetItem 空屍推播（sess）
  - `server_gameplay.go:1705` pushCombatOff、`1775` pushCombatOffIdle（e.Sess，原站已有 Sess nil guard）
  - `server_c2r3.go:54` pushCorpseIsEmpty（e.Sess）
  - **`server_monsterai.go:731` monsterSendCombat、`781` pushMonsterCombatOn、`794` pushMonsterCombatOff**：單一 pkt 廣播給多 viewer，嵌入任一 viewer 的 key 都會洩給其他人 → key 槽改 `0`，交 rawSend keystamp 逐 viewer 蓋章（與同檔 `broadcastMonsterSp` flags=0 同形）
- **ForcedPosition 5 站**：改傳 `sessKeyOf(sess/e.Sess), 0, method`：
  - `server_space.go:236` sendForcedPositionSelfID；`782`、`797` portal burst（afterFunc closure）
  - `server_core.go:1584` afterEnterForcedPosition
  - `server_gm3.go:766` gmPushForcedPosition
  - keyless session（ChannelKey=0）→ 裸 fixed 幀（golden 允許的非 b8 形，login 4 站同類）；keyed session → b8 槽＝ChannelKey，golden 0x34 形一致
- **回歸**：`src/internal/server/keyblind_test.go`（新檔）。

## 證據

- ORIG 尾參拆分：`re/decomp/tw2server/protocol.BuildForcedPosition__7fe9e0.c`（methodSel 讀 `stack+0x58`，幀槽取 `stack-0x18/-0x10` → `func_7fe440(methodID, body, 0x24, 0x24, param_7, param_8)`）
- golden 幀形：`data/wire/golden_shapes.json` `inner_op=0x0034` b8/9c 樣本 key 槽 `ba853d8a`（0x8a3d85ba）
- 正確形基準：`server_quest.go:98-104`（questAccept key 槽註記）、`server_sync.go:774`、`server_dialog.go:141`
- keystamp 邊界：`server_core.go:471-495`（只蓋零槽，非零槽不動＝本票盲區）
- audit：`key0-audit.md` §4-G L75、§5 優先序第 4 條（「另票（非 key0 但錯 key）」＝本票）

## 測試

- `go build ./...`（src/）→ PASS
- `go test ./internal/server -run 'Key|Forced|Property' -count=1` → `ok tx2/internal/server`
- `go test ./internal/protocol -count=1` → ok（golden169/wire_spec/reverse_gate 簽名變更全綠）
- 新增 `TestKeyblind*` 13 條：builder 槽位語義 2＋站級 UDP 捕包斷言 11（EntityProperty 直接 7 站＋ForcedPosition 直接 3 站；`TestKeyblindPortalForcedPosMethod` 蓋 space:782/797 knob，corpse:156 間接——8 EntityProperty 站＝7 直接＋1 間接；capture 斷言 b8 槽==`0x5bec55ec`、msgID 正確）〔2026-12-27 stub05 勘誤：原記 12 條、「8 站全蓋」與覆蓋表 7 直接＋1 間接矛盾；實數 keyblind_test.go = 13 func Test〕
- 全包 `go test ./internal/server -count=1`：見 commit 前回報（既有紅 boats 為已知，不算）

### 覆蓋度（13 站）

| 站 | 直接捕包測試 |
|---|---|
| corpse:64、c2r3:54、gameplay:1705、1775、monsterai:731/781/794 | ✅ 7 站 |
| space:236、core:1584、gm3:766 | ✅ 3 站 |
| space:782/797（portal burst，afterFunc 非同步閉包牽涉全家桶）、corpse:156（onCorpseGetItem 需完整 loot parse 環境） | 間接：`TestKeyblindPortalForcedPosMethod` 錨 knob 語義＋builder 測試蓋參數序；兩處與已蓋站用完全相同的 `sessKeyOf(sess), 0, s.portalForcedPosMethod()` 表達式，編譯期已驗 |

## 風險

- monsterai 廣播 3 站改依賴 keystamp 逐 viewer 蓋章；keyless viewer（ChannelKey=0）收 key0 幀——與既有 `broadcastMonsterSp`（flags=0）同形，gate 未 armed 時放行，行為不變。
- ForcedPosition keyed 站的幀 key 由 0x34/0xFFFFFFFF 變為 ChannelKey：live 端未驗（需登入 run 實證，audit §6 模式），golden 幀形斷言已過。
- `BuildForcedPosition` 簽名變更：全庫 caller 已掃（wire_spec_test/golden169/reverse_gate + 5 server 站），均已更新。

## 回滾

`git revert` 單 commit，或 worktree 內 `git checkout 17585db -- src/` 還原。
