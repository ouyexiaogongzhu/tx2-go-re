# fix-log 2026-12-26 入世界自身模型「角色界面男、入世界女」（doc 重放自身屬性帳改寫 live 身分）

- 分支：`fix/aspect-live`（worktree `/home/vincent/rea-work/tx2-go-re-wt-aspect-live`，
  base `432eb55`；commit 見 git log，**不 push、不合併、不重建、不重啟**）
- CF gate: aspect-live-fix count=0 opposing=false（無前例，屬新問題）；
  支持 `pk-c7a53382-02e0-4f12-b2f3-ac280a4638cb`＋
  `/home/vincent/rea-work/tx2/reports/obs-v3.2/aspect-live-path-analysis.md`（Qwen4 唯讀審計）
- 症狀：acct v 角色界面卡片為男（charlist 0x82 內嵌 aspect `940895089608…`、
  physique `0901000000803f0000` sex=01，`run/cluster-manual-30b456d.log:22837` wire-gate
  hex 可證），進世界後自身模型變女、頭上名字顯示「顶顶顶顶地方」。

## 根因（沿用 obs-v3.2 審計 §1-§3，本票只實作）

- 進世界屬性流走 `data/statics/golden1222-entry.json` 逐帳重放
  （`server_login.go` docHasHead=true 短路 synth；ch=0 帳以 `s.rawSend(sess, data)`
  **原樣位元組**送出，無任何替換）。
- doc 的自身屬性帳（ch=0，#586-#588）承載 golden 擷取角身分，而非 live 玩家
  G2P678625（男、裝備 2196/2197/2198/1089）：
  - #586 `00d7000d020000000902010000803f0002` — d7 physique sex=**02 女**；
  - #587 `00d6001302000000` + 15×00 — d6 aspect 全零（擷取角無裝備）；
  - #588 `00d30011020000000cb6a5b6a5b6a5b6a5b5d8b7bd` — d3 名「顶顶顶顶地方」。
  客戶端模型組裝以此帳為準 → 覆寫成女／他人名字。
- 附加缺陷 F5：第二次登入 live eid=3（`playerEidSeq`），但重放帳 eid 欄硬編
  `02000000` → 屬性流指向不存在／舊玩家。
- 8b3c407 的 d6 修法在 `sendOrigWorldAttrPush`（死碼，無呼叫者），live 路徑繞過。

## 修法（最小切片＝obs §5 方案 A；file:line 見 git show）

1. `server_login.go:2441` 新增 `replaySelfIdentityRewrite(doc []byte, e *aoiEntry) []byte`：
   幀形 `[00][op][len u16be][eid u32le][payload]`；僅當 op∈{0xd3,0xd6,0xd7} 且
   帳內 eid==2（擷取角，doc #586-#588）且長度嚴格吻合才重建，否則 return nil
   （逐位元組原樣）。payload 語義＝charlist 卡片同源：
   - d6 = `entryAspect15B(e.AppearanceHex, e.Equipment)`（既有函式）；
   - d7 = 儲存 PhysiqueHex 覆寫、byte0 強制 live `e.School`
     （`charlistPhysiqueBytes` 語義；空儲存回落 D15 go.exe 預設 9B）；
   - d3 = `protocol.NameBytes` GBK＋長度前綴。
   幀頭 op/通道不動，eid 改寫為 live `e.WireEID`（同點覆蓋 F5）。
2. `server_login.go:2817-2821`：重放迴圈 ch=0 分支送出前掛上述遮罩；
   ch=1 通道幀、其餘 726 帳、doc 檔本身（執行時動態改寫，不落盤）、
   charlist、0x07 全部不動（方案 A' 0x07 內嵌欄位僅在實機驗收仍錯時升級，
   見 obs §5 風險）。

## 測試（先紅後綠）

- 新 `server_login_aspect_livepath_test.go`：走生產路徑（c3 harness select →
  `autoEnterAfterCreate` → paced rawSend → UDP 攔截），doc 輸入幀與真 doc
  #586-#590 逐位元組相同（at 壓小加速），另加 eid=5 假想他人 d7 帳鎖「eid≠2 不遮罩」：
  - `firstLoginEID2`：live=G2P678625（男裝/physique sex=01）→ 斷言 d6
    payload==`940895089608000041040000000000`、d7 [1]==0x01、d3==GBK("G2P678625")、
    三帳 eid==live WireEID（自 0006 createBasePlayer 幀提取）、旁觀者 c1/c3 逐位元組
    原樣恰 1 次、eid=5 d7 原樣恰 1 次。
  - `secondLoginEID3RepointsEID`：同 server 第二 session（live WireEID==3）→
    三帳 eid 改指 3 且 payload 同為 live 身分（F5）。
  - **紅**（修復前，3 連跑穩定）：subtest① `0xd6 帳應為 live 身分
    got 00d6001302000000+15×00 want …+940895089608000041040000000000`；
    subtest② `缺自身屬性帳 d3=[] d6=[] d7=[]`（doc eid=2 無法對上 live 3）。
  - **綠**（修復後 3 連跑 `ok`）。
- 既有回歸：`golden1222_entry_head9_test.go`（資產頭 9 幀鎖）、
  `TestGolden1222EntryReplayHeadLiveWindow`（doc 有頭 replayOnly 全窗恰 1 次＋
  風暴不丟）、`TestGolden1222EntryReplayNoSessionKey`、
  `TestEntryReplayPacerStopsOnTeardown`、`TestEntryAspect15BMatchesCharlistCard`
  全 PASS。
- 全套：`cd src && go build ./... && go test ./internal/server/... -count=1`
  → 唯一紅＝既有基線紅 `TestCheckBoatsLoopBodyGolden`
  （HEAD 432eb55 未改碼即紅，與本票無關）；`tools/golden_registry_gate.py`
  EXIT=0（frames.json 未入 worktree 走 SKIP 路徑）；gofmt clean。

## 回滾

整個 worktree 未合併未 push：
`git -C /home/vincent/rea-work/tx2-go-re worktree remove ../tx2-go-re-wt-aspect-live && git -C /home/vincent/rea-work/tx2-go-re branch -D fix/aspect-live`
即完全回滾；或保留 worktree 用
`git -C /home/vincent/rea-work/tx2-go-re-wt-aspect-live revert <本 commit>`。

## 實機驗收（Vincent，未含在本票）

重啟 cluster 後 acct v 選 G2P678625 入世界：模型應為男、名字 G2P678625；
framelog 驗 op=0xd6 前 15B==`940895089608000041040000000000`、0xd7[1]==01、
0xd3==GBK("G2P678625")。若頭上名字仍錯／模型仍女 → 客戶端讀 0x07 內嵌
name@191／physique@221 → 升級方案 A'（obs §5 預案）。

- 返修（Qwen4 審計 auditaspectlive.md Must-fix F-1）：`server_login.go:2480`
  `byte(len(payload)+4)>>8` 轉型先於位移致 u16 幀長高位恆 0，改為
  `byte((len(payload)+4)>>8)`（僅此一行）；`go vet ./internal/server` EXIT=0、
  `go test ./internal/server -run AspectLive -count=1` ok（10.653s）。
