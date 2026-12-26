# fix-log：票A 通道蓋章層（fix/keystamp @ b43a2cf）

日期：2026-12-27｜實作：GLM（TEAM-A2.1）｜主機：235 worktree `../tx2-go-re-wt-keystamp`

## 根因
156 竴真 bug：keyed session 上呼叫端把 b8/9c/bc 信封 key 槽 pkt[2..5] 填 0
（`sendClientInterface`/`sendClientInterfaceFixed` wrapper 寫死 0,0），被
`server_core.go:471` KEY0 GATE 丟棄（dak 0x63、聊天 0x8c、HP 0xef 舊 run live
證實）。ORIG 是通道層蓋章（server_sync.go:42-57 註記），key 槽不是呼叫端參數。
依據：`reports/obs-v3.2/key0-audit.md` §1-2、§7 票A；pk-e69d8ab1-34b7-4b33-a891-3ab8fd41153f。

## 修法（僅改 src/internal/server/server_core.go）
- `rawSend`：ghost 黑名單丟棄之後、`CheckOutbound` 之前，對
  `sess.ChannelKey != 0` 的 b8/9c/bc 信封（len≥6、pkt[1]==0x01），若
  pkt[2..5]（LE，與 protocol builder a5/a6 槽同序——工單寫「大端」但現行
  key 位元組序是 LE，見 npc_dialog_key_test.go / core.go）不等於
  ChannelKey，先複製一份再蓋章，不污染呼叫端共享 slice。
- `dropKeyZeroEnvelope` 縮為 ghost 黑名單：14B op=0x05、18B op=0x0b 的
  key0 信封仍丟並記 `key0-drop`；其他 key0 不再丟。
- keyless（ChannelKey==0）、非 b8/9c/bc 裸幀、CheckOutbound/emitTxFrame
  次序不變；wrapper 與 `sendAccountDisconnectLocked` 走 rawSend 自動涵蓋。

## 測試（TDD 紅→綠）
新檔 `src/internal/server/key_stamp_test.go`（7 案：a-f＋caller-buffer 不變）。
紅（base b43a2cf）：
```
--- FAIL: TestKeyStampKeyedZeroKeyEnvelopeStamped ... captured 0
--- FAIL: TestKeyStampWrongKeyOverwritten ... key slot = 00000001, want 5bec55ec
```
綠（改後）：
```
go test ./internal/server -run 'KeyStamp|Key0|NpcDialogKey' -count=1 → ok  tx2/internal/server 2.000s
go build ./... → OK
```

## 需決策（阻塞點，未動 gold）
三個既有 golden 仍斷言「下行 ack 回顯上行幀的 key 槽（可≠sess.ChannelKey）」，
與票A req.2/f（錯 key 一律蓋成 ChannelKey）直接矛盾，實作後轉紅：
- `TestDropKeyZeroEnvelope`（b8_opaque_movement_test.go:175，15B ack key0 應丟——舊合約）
- `TestBc01SeqAckAndStrictSplit`（bc01_seq_ack_golden_test.go:292，foreign-key 幀 ack 應回顯）
- `TestFix9c01C0TokenAckOnce`（fix9c01_bookkeeping_golden_test.go:239，同上）
需 Manager/Qwen4 決定：更新三個 golden 至「通道蓋章」新合約，或縮限蓋章條件。
（`TestCheckBoatsLoopBodyGolden` 在 base 上本來就紅，非本票造成。）

## 修正（Manager 裁定 2026-12-27：不改 golden、不降門檻，縮限蓋章範圍為「只蓋零槽」）
裁定：三個 golden 的「ack 回顯入帧自身 key」合約保留（蓋掉會破 golden）；
`dropKeyZeroEnvelope` 還原為純零 key 信封判斷（TestDropKeyZeroEnvelope 維持原樣）。
改動（`server_core.go` + `key_stamp_test.go`，@ bbcacc7 之上）：
- `rawSend`：keyed session 且 b8/9c/bc（len≥6、pkt[1]==0x01）且 **pkt[2..5] 全零**
  時：ghost 黑名單（14B op=0x05／18B op=0x0b，新 helper
  `isGhostBlacklistEnvelope`）→ 仍丟、仍記 `key0-drop`；否則複製後蓋
  `sess.ChannelKey`。
- **pkt[2..5] 非零一律不動**：ack 回顯與既有非零 key 行為保留，三個 golden
  （`TestBc01SeqAckAndStrictSplit`、`TestFix9c01C0TokenAckOnce`、
  `TestB8OpaqueMovement*`）回綠。
- **位元序**：key 槽為 LE（`binary.LittleEndian.PutUint32(pkt[2:6])`，與
  protocol builder a5/a6 槽同序；工單首版「大端」說法不成立）。
- **ORIG 對照**：蓋章對應 ORIG 通道層蓋 key（server_sync.go:42-57 註記）——
  ORIG 在通道層填 key 槽，本實作等價於「呼叫端留零時由發送層補蓋」，非零槽
  即呼叫端已自填 key（如 ack 回顯），ORIG 同樣不覆寫。
- `key_stamp_test.go`：案 (f) 改為 `TestKeyStampNonZeroKeyKept`——非零 key
  （0x00000001）保持原值；其餘案（零槽蓋章、14B/18B ghost 丟、keyless 不變、
  裸幀不變、caller-buffer 不被改）不變。`npc_dialog_key_test.go` 蓋章期望保留。

## 修正後測試（235 實跑，PATH=/home/vincent/go/bin）
```
go build ./... → OK
go test ./internal/server -count=1 → 僅 TestCheckBoatsLoopBodyGolden FAIL
  （stash 本票修改後在 base bbcacc7 上驗證：boats 同紅，非本票造成）
go test ./internal/server -run 'TestKeyStamp|TestNpcDialog|TestDropKeyZeroEnvelope|TestRawSendKeyZeroGate' -count=1 -v
  → 11/11 PASS（含 TestDropKeyZeroEnvelope 原樣回綠）
三 golden：TestBc01SeqAckAndStrictSplit / TestFix9c01C0TokenAckOnce /
  TestB8OpaqueMovementAckOnly → PASS
```
回滾：`git revert` 本 commit 即回到 bbcacc7 行為（僅兩檔、無資料相依）。

## 未驗證項
未實機；需新 run 登入驗 key0-drop=0 且 dak/聊天/HP 幀到達。
