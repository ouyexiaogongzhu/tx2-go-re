# fix-log 2026-12-26 entryreplay-head9（G5 覆核最小修法：資產側＋replayOnly 短路）

票面：依 `tx2/reports/golden-g5-worldentry.md` 補 entryReplay 資產入口 bundle 頭 9 幀＋資產斷言；不動 protocol.json。同票 amend 補上 doc-present 時的 `replayOnly` 合成頭短路（見下節），解硝原記錄的 flag=6 ×2 雙送風險。

## 邏輯

- **根因**：`golden1222-entry.json` 窗口 C2-rel `(1390,25000]` 起點晚於進世界入口 bundle 頭（ORIG `world-entry-sequence.md` #426-#435，t≈361.662–361.905），entryReplay 資產缺 9 幀；報告的「窗口起點 at≈1000（t≈361.594）」若直接起算會多含創角尾 ack c9（#423，C2-rel 1076、at=1004），故實際窗口開在 **(1078,25000]**（at 起點 1006≈1000，恰位於 c9 與 bundle 首 ack ca@1140 之間）——恰補報告所列 9 幀。
- **時間公式**：`at = round(C2rel)−72`（C2=360.522）與報告指定實擬合 `at = 1000.000×(t−360.594)` **數值等價**（整數 72ms 平移對 round 可交換）；既有 720 幀逐位不變。note 與產生器註解改以實擬合表述。
- **15B ack 規則**：entry-bundle 頭區（rel≤1390，即舊窗口起點之前）的 15B `[9c01][key][seq][echo][01]` ack（恰 #426/#427 兩幀，client-echo ca/cb）以 `ch=1` 空 body（`d=""`）入表——Go 端逐幀回放以 `9c01+key+nextSeq()+b8echo+01` 重建 15B 信封（`hexDecodeString("")→nil body`，server_login.go 回放迴圈）；風暴區 15B ack 維持略過（Go 自身 seq bookkeeping；ORIG/重放兩側比較器皆排除 <17B，parity 不受影響）。
- **bare 幀**：以 `ch=0` 存 raw（既有格式，先例 13 幀 @at=3100）；`SKIP_BARE`（9801/0081/0082）不變——0x81/0x82（選角族）因此不入 entry replay（斷言②）。
- **live 發送邏輯 0 修改**（原補丁範圍）：資產＋測試＋產生器＋文檔；replayOnly 短路為同票後續 amend，見下節。

## 數據

- 資產：720→**729** 幀（`space=0`、`count=729`；**既有 720 幀逐位不變**——結構比對 `new[9:]==old`）。頭 9 幀：

  | # | at | ch | len(B) | 身分（ORIG #） |
  |---|----|----|--------|----------------|
  | 1 | 1068 | 1 | 0（bodyless ack） | 15B ack，client-echo 0xca（#426） |
  | 2 | 1131 | 1 | 0 | 15B ack，client-echo 0xcb（#427） |
  | 3 | 1146 | 0 | 10 | bare 0006 createBasePlayer（#429） |
  | 4 | 1146 | 0 | 97 | bare 0008 spaceData 幾何（#430） |
  | 5 | 1146 | 0 | 26 | bare 0008 spaceData ToD（#431） |
  | 6 | 1160 | 0 | 625 | bare 0007 createCellPlayer（#432） |
  | 7 | 1160 | 0 | 10 | bare 0080 loginReply flag=6（#433） |
  | 8 | 1161 | 1 | 29 | 9c 33 self mover（#434） |
  | 9 | 1311 | 1 | 14 | 9c ed self shapeshift（#435） |

  第 10 幀＝既有風暴首幀（at=1391 `0c010040000a`）不變；順序＝報告斷言 `0006→0008×2→0007→0080→9c AoI`。
- 產生器 `tools/frame_audit/gen_golden_entry_replay.py`：WLO 1390→1078、9c ack 頭區收錄規則、窗口註解與 note；**重生成輸出與 committed 資產 `cmp` 逐位一致**（可重現）。
- 新測試 `src/internal/server/golden1222_entry_head9_test.go`：資產鎖——729 幀、恰 1 幀 `ch=0` 且 raw==`00800006010000000600`、無 0x81/0x82、頭 9 幀逐欄釘死（d 字面量直接取自資產檔）、第 10 幀/末幀不變、at 單調。

## 影響與風險（entryReplay 用於 live 重放：server_login.go:2639）

- 資產僅在 runtime 有 doc 時生效；本票**無 push/merge/rebuild/restart** → 今日 live 行為不變。
- **doc-present runtime 雙送風險（原記錄，已解硝）**：`aoiStorm` 同一 steps 串列會含「合成頭（autoEnterAfterCreate 內，pre-amend 行 2435-2562，**無條件**發）＋ doc 頭 9 幀」→ 0006/0008×2/0007/0080/33/ed 各雙送（同槽 1146/1160/1161/1311），其中 **flag=6 ×2 違反「進世界僅 1 次」禁項**（重送會重置 client loading，server_login.go:2222）；另 2×15B ack 為純增量幀。→ 已由下方 replayOnly 短路解硝。
- **測試為何未抓到雙送**：c3 dedupe 三測的 drain 在 ~250ms 即 break（合成 flag6@resetAt+222ms，server_c3_dedupe_test.go:80-86），doc 頭幀（≥1006ms）落在斷言窗後——結構性不觸發，非運氣。
- 基線既有紅：`TestCheckBoatsLoopBodyGolden`（empty_npcs sort 斷言）於 e8cd465 即失敗，與本票無關。

## replayOnly 短路（2026-12-26 同票 amend 補上）

- **偵測**：`docHasHead`＝doc 內存在 `ch=0` 且 `d` 以 `00800006` 開頭的幀（0080 loginReply flag=6，head9 產生器資產的結構標記）。doc 含頭 → 整段合成頭跳過（0006、0008×2、0007、0080 flag6、selfPos 33、selfEd ed）；doc 無頭（舊 720 資產／fallback）→ 合成頭照舊。0005 RESET 維持無條件（在 doc 窗外、非雙送清單成員、為 bundle epoch 錨點）。selfPos/selfEd 連建構一起閘——否則白燒 2 個 channel seq slot，令 doc ch=1 重建的 seq 整體前移。維護段既有 `replayOnly` 閘（server_login.go:2821）不變。
- **改動範圍**：`autoEnterAfterCreate` 共 6 處（1 偵測塊＋5 guard，約 +37/−14 行）；資產、產生器、protocol.json、發送時序零改動。
- **紅→綠證據**：新測試 `TestGolden1222EntryReplayHeadLiveWindow`（loopback 以真 729 幀 doc 跑進世界，drain 3200ms 全窗）：
  - 紅（補丁前）doc-present 子測：`06=2、08=4、07=2、80=2、flag6=2、33=2、ed=2`——合成頭＋doc 頭同槽雙送實錘（33/ed 連 synth@1161/@1311 都準點在場）；
  - 綠（補丁後）兩子測皆 PASS：doc-present 頭窗每族恰 1 次（06×1、08×2、07×1、80×1 且 flag=6 全窗恰 1、33×1、ed×1）；doc 無頭子測補丁前後皆 PASS（fallback 不變證明）；
  - 既有 720 幀不被丢：head 窗後 `0x0c` 風暴幀 ≥1（實測 doc 風暴首幀 +1391ms 準點，86 幀 0x0c 進窗）。
- **為何本測能抓到而舊 dedupe 測不能**：舊三測 ~250ms 即 break；本測全窗 drain＋里程碑頭窗切割（首幀 → 首個 `0xed` +30ms；風暴首幀在 ed+80ms 後）。程序第一個 entry 有 ~0.4-0.7s 惰性起步延遲（實測 epoch 441/663ms，paced 間距本身不變）——固定壁鐘窗會誤切，里程碑窗對 epoch 穩健。
- **doc 快取控制**：`entryReplayFrames()` 快取永不重置 → 測試以 `entryReplayTestReset`（同 package 直改 `entryReplayFound/Cached`，零產品碼）＋ `t.Setenv("TW2_ROOT", …)` 釘死各子測的 doc 狀態；收尾清回未載入＝今日首次 probe 行為，其他測試不受影響。

## 驗證（實跑）

- `go build ./...` → OK
- `go test ./internal/server/... ./internal/protocol/... -count=1` → protocol ok；server 僅 `TestCheckBoatsLoopBodyGolden`（e8cd465 既有紅）
- `go test -run TestC3Dedupe -count=3` → ok（穩定）
- `TestGolden1222EntryReplayHead9Asset` → PASS
- `python3 tools/golden_registry_gate.py capture/golden-session-1222/analysis/frames.json`（主 repo，frames.json 未動）→ `OK: 181 families … (sha d8c16d73…, 72054 frames)`，exit 0；worktree 內該檔 untracked → `SKIP` exit 0
- 產生器重生成 → `cmp` 與資產逐位一致

replayOnly amend 後複跑：

- `go build ./...` → OK
- `go test ./internal/server/... ./internal/protocol/... -count=1` → 僅基線既有紅 `TestCheckBoatsLoopBodyGolden`（與原驗證同一條，無新增紅）
- `TestGolden1222EntryReplayHeadLiveWindow` → 紅→綠（見上節）；`TestGolden1222EntryReplayHead9Asset` + live window 同跑 → ok
- `go test -run TestC3Dedupe -count=3` → ok（合成頭閘不影響 dedupe 路徑）
- `golden_registry_gate`：worktree `SKIP`（frames.json untracked）exit 0；主 repo `OK: 181 families … (sha d8c16d73…, 72054 frames)` exit 0（frames.json 未動）

## 回滾

- `git revert` 本單 commit（worktree `fix/entryreplay-head9`）。
- 資產可用舊參數產生器重生回 720 幀形：`git show e8cd465:tools/frame_audit/gen_golden_entry_replay.py`。
