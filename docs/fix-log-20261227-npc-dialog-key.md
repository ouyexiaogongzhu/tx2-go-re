# fix-log 2026-12-27：NPC dialog companion push 漏傳 ChannelKey（KEY0 GATE 丟幀）

- worktree：`/home/vincent/rea-work/tx2-go-re-wt-npckey`（branch `fix/npckey`，base `e1fa094`）
- 類別：dial2 下行 key 槽回歸（與 server_quest.go:103/107/276/280 同一 gate 規則）

## 根因

`src/internal/server/server_dialog.go:141` 的 `sendNpcDialogOpen` 以
`protocol.BuildNpcDialog(entityID, uint32(spawnID), opts, 0, 0)` 建 companion
NpcDialog push（b801 envelope），a6（key 槽）寫 0。`server_core.go:471` 的
KEY0 GATE（`dropKeyZeroEnvelope`：`b8/9c/bc 01` 且 bytes[2:6] 全 0）對持有
ChannelKey 的 session 靜默丟幀 → client 只收到前一幀 0xA6 文字頻道
（varlen `[mid][len BE16][body]`，非 b801、gate 不碰），companion push 永遠
不到。cluster log 32050 實錄 `key0-drop ... b801 00000000 51 0024`，三次 0xA6
後 1 秒內斷流。golden-1222 downlink 40,967 幀全帶非零 key；key0 envelope 對
keyed session 會 crasher client（C0000005@0x460CB3）。

## 修正（最小 diff，1 行）

```diff
-s.rawSend(sess, protocol.BuildNpcDialog(entityID, uint32(spawnID), opts, 0, 0))
+s.rawSend(sess, protocol.BuildNpcDialog(entityID, uint32(spawnID), opts, 0, uint64(sess.ChannelKey)))
```

## 同病普查（src/internal/server，非測試碼全部呼叫點）

| 位置 | 呼叫 | key 槽 |
|---|---|---|
| server_quest.go:103 | BuildAcceptQuest | `uint64(e.Sess.ChannelKey)` ✓ |
| server_quest.go:107 | BuildQuestDataUpdate(accept) | 同上 ✓ |
| server_quest.go:276 | BuildQuestDataUpdate(complete) | 同上 ✓ |
| server_quest.go:280 | BuildNpcDialog(chain-next) | 同上 ✓ |
| server_d2d3_questkill.go:208 | BuildQuestDataUpdate(kill) | 同上 ✓ |
| server_dialog.go:141 | BuildNpcDialog | **本修** ✓ |
| server_corpse.go:29 / server_quest.go:13 / server_d2d3_questkill.go:189 / server_dialog.go:9 | 註解 | — |

結論：**僅 server_dialog.go:141 一處漏傳 key**；BuildNpcDialog2（loot 變體）
與 entClientMethod 在 server 層無其他非測試呼叫點。

## 回歸測試（紅→綠，新檔 `src/internal/server/npc_dialog_key_test.go`）

`go test ./internal/server -run "NpcDialogKey|Keyed|ReqLvGate" -count=1 -v`

- 紅（修前）：`TestNpcDialogKeyedPushReachesLoopback` FAIL —
  `want 2 frames (0xA6 text + keyed b801 push), captured 1 — companion push
  key=00000000 dropped by the KEY0 GATE`（captured 幀 `a6002e…` 即 0xA6 文字幀）；
  金絲雀 `TestNpcDialogKey0CanaryDropped` PASS（故意 key0 被 gate 丟，證明測試能失敗）。
- 綠（修後）：6/6 PASS（含既有 quest key0 三測 + ReqLvGate，無回歸）。
- 整包 `go build ./...` BUILD_OK；`go test ./internal/server -count=1` 僅 1 失敗
  `TestCheckBoatsLoopBodyGolden`（empty_npcs: insertion-sort branch = false, want true），
  stash 後在乾淨 base e1fa094 同樣 FAIL——既有問題，與本修無關。

## 風險與回滾

- 無 keyless session 行為變化：gate 只在 `ChannelKey != 0` 時武裝（server_core.go:470），
  direct-dispatch 測試路徑的 key0 幀不受影響（既有 audit_c3r2 測試仍 PASS）。
- 未動 protocol builder、protocol.json、golden。
- 回滾：`git revert <commit>` 或 `git checkout e1fa094 -- src/internal/server/server_dialog.go`。

## 未驗證項

- 修改後未實機測試（實機 NPC 對話開啟待 Vincent 上機驗證）。
- 家族外 key0 發送點另有普查票：`reports/obs-v3.2/key0-audit.md`。
