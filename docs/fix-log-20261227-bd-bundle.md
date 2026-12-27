# fix-log 2026-12-27 — b801 上行 [id][len u16BE] 雙 IE 捆包（68B 換裝包）解析修復

- 分支：`fix/bd-bundle`（worktree `tx2-go-re-wt-bdb`，基線 76d7b34）
- 依據：`reports/obs-v3.2/equip-uplink-0xbd-evidence.md`（六窗 68B 逐位元組布局）
- 樣本：`capture/golden-session-1222/analysis/frames.json` idx 55248/55304/55361/55427/55485/55542
- CF gate: bdbundle count=0 opposing=false（無前例）

## 1. 修前實測（任務 1：先證實切碎為真）

六窗真 hex 餵入現行 `onB8Channel`（235 實跑，RED 測試輸出）：**不是切碎，是整包丟棄**。
`ieRegion[0:3] == bd 00 10` 命中 `isOpaqueMovementBundle`（server_login.go isOpaqueMovementBundle
bd-arm），直接走 ack-only 分支，`SplitIEsWith` 根本沒執行、零 dispatch：

```
opaque-b801-movement: tag="" len=68 (ack-only, no IE split)   ← 六窗全數（RED 測試原文）
onExchangeInvEqu 未呼叫；onDoEmote 未呼叫
```

旁證（python 逐位元組，若 lenient u8 walk 真跑到會切成）：`IE{0xbd,len=0}` + `IE{0x10,len=0}` +
`IE{0x00,len=0}` + `IE{0x00,len=131,overrun}` —— 與票估方向一致，但實際被 opaque 分支攔在前。
→ 已有特例（opaque）在處理但行為是丟棄，0x99 永遠到不了 `onExchangeInvEqu`：缺陷為真，照修。

## 2. 修法（最小 diff）

`src/internal/server/server_login.go`：
- 新增 `bdEquipBundleIEs(region) []*protocol.IE`：辨認 `[bd][len u16BE][16B body][99][len u16BE][7B body]`
  兩 record 形（lens 從線上讀、bounds 檢查），回傳兩顆 IE；其他任何 bd compound（bd+movement、
  bd+bd，live sid=57190/45890 家族）回 nil。
- `onB8Channel` 在 `isOpaqueMovementBundle` 判定**之前**插入：非 nil 時 ack（15B 9c01，pre-inc ctr，
  同 ORIG ack-before-dispatch）→ `dispatchIE` 兩顆 IE → return。
- `dispatchIE` 既有路由不動：`0xbd → onC2SSubSlotOp`（body[4]=0x83 → onDoEmote）、
  `0x99 → onExchangeInvEqu`（stub，本票不改其行為——wt-equip 另票在寫）。
- 不動 manifest burst 07、enableEntities 08、quest-accept 0x80 rescue、movement opaque 全家族。

## 3. 先紅後綠

- RED（修前，76d7b34 + 新測試）：`TestB8BdEquipBundleDispatches` 六窗全 FAIL
  （`onExchangeInvEqu not reached`；log 顯示 opaque-b801-movement ack-only）。15B ack 線形
  斷言在 RED 時即通——證明修復不改 ack 行為。
- GREEN（修後）：六窗 PASS + `TestBdEquipBundleIEsExact` PASS
  （rec1 body `00000000830a80024b004b008671012e` 六窗全同；rec2 body 逐窗
  `00000000000103`/`…0200`/`…0300`/`…0405`/`…0501`/`…0300`，A=body[5]、B=body[6]）＋負例
  三幀 live bd-compound 維持 nil。
- 回歸：`go build ./...` OK；`go test ./internal/protocol/ -count=1` ok；
  `go test ./internal/server/ -run "TestB801|TestReplayCh0|TestReplay0007|TestExchange|TestKobold|TestNpcDialog" -count=1` ok；
  `TestB8OpaqueMovementAckOnly`、`TestB8QuestAcceptHeaderless` PASS。

## 4. 對 evidence 表的一處更正

evidence §2 表稱 rec2 body = `00 00 00 00 [A] [B] 03`（尾常數 03）。真幀逐位元組：body 七字節為
`00×5 [A] [B]`——前導零 5 個非 4 個，無尾常數；表中尾 `03` 實為 offset 35 起共用尾 record 的首字節
（`03 02 00×7`）。B（body[6]）↔ 同刻下行 kind=2 pos 6/6 全中的結論不變。本票以真幀 hex 為準。

## 5. 風險與 NOT_RUN

- rec2 欄位語義（A=來源背包槽、B=目標裝備槽）維持 inferred（evidence §二）；本票只保證 7B body
  原樣送達 dispatchIE。
- `onExchangeInvEqu` 仍為 stub（log＋Signal++）：端到端換裝下行（0xBB kind=2）仍不通，歸 wt-equip 票。
- NOT_RUN：go-re 重放對照、Unicorn 仿真 onExchangeInvEqu（沿 evidence 缺證清單）。
- 回滾：`git revert <commit>`（單 commit，含 code+tests+本檔）。
