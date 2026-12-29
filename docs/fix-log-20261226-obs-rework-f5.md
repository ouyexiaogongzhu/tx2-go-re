# fix-log：OBS F5 返工 — facts_ent 寫入爆炸（obs/rework-f5 @ 918bbff）

## 邏輯
症狀（Manager 918bbff live 實測）：未設任何 facts env 時，預設路徑 `run/facts-ent.jsonl`
被打開，~20 秒寫出 102,149 行 / ~17MB（aoi_enter 38k、dispatch_suppressed 9k、
evt_drop dropped=53248）——全部是怪 AI 移動觸發的無 session 事件（session_id="-"、
character_ref 空 / 怪物 9cfa7ba967ed），無玩家在線也在寫。

根因（src/internal/obs/facts_ent.go）：
1. `FactsPathFromEnv` 在 TW2_FACTS_B_FILE 未設/空時回傳預設路徑
   `run/facts-ent.jsonl` —— 違反 L4 黑盒（TW2_FACTS_FILE）、L5 obstrace 一律
   opt-in 的慣例，facts_ent 卻預設開。
2. `FactsWriter.Emit` 不檢查事件是否屬於真實玩家 session。怪物 AI 對在 AOI 網格
   進出時，`dispatch()`（server_grid.go:83-167）的 refSess=nil、refName=""，
   經 `entFact` → `sessTag(nil)="-"` 全數落地；`evt_drop` 也以 nil sess 發。

最小修正（不刪規則器、不改業務行為、兩處皆在寫入端）：
- `FactsPathFromEnv`：改為嚴格 opt-in —— 只有顯式 `TW2_FACTS_B_FILE=<路徑>` 才回
  路徑；未設、空字串、"off" 一律回 ""（停用）。
- `FactsWriter.Emit` 入口加一行守門：`sessKey == "" || sessKey == "-" ||
  charName == ""` 直接 return。單點覆蓋 server_grid.go / server_space.go /
  server_login.go 全部 entFact 埋點；規則器（internal/obs/rules、entrules）不動，
  條目 3 的 evt_drop（固定 nil sess）被同一守門抑制，drop 計數器本身不變。

## 數據
- live（Manager 實測，918bbff）：102,149 行 / ~17MB / ~20s；aoi_enter 38k、
  dispatch_suppressed 9k、evt_drop dropped=53248；session_id="-" 或空。
- 基線測試樹重現（修正前，`go test ./internal/obs/... ./internal/server/...`，
  未設 env）：`internal/server/run/facts-ent.jsonl` 生成，120 行 —— 116 行
  session_id=""、4 行 "-"，character_ref 全空；同一測試樹修正後 0 行、檔案不存在。

## 驗證（全部在 wt-obs-f5 實跑）
先紅後綠：
- 紅（修正前）：TestFactsPathFromEnv、TestFactsWriterSkipsSessionless、
  TestEntFactSessionlessSuppressed 三測 FAIL。
- 綠（修正後）：`go build ./...` OK；
  `go test ./internal/obs/...` → ok（obs、entrules、rules）；
  `go test ./internal/server/... -count=1` → 僅既有紅 TestCheckBoatsLoopBodyGolden
  （基線 918bbff 已存在的紅，與本票無關）。
- 實跑重現驗證（未設 env，rm -rf run 後）：
  `go test ./internal/server -run "TestD1EntryBlackHoleRepaired|TestD1HealthyPathMovementDelivers|TestD18WrappedLoginSelectEntersWorld|TestParity3C4DropsSessionAndEntry|TestD3AoiEnterSeedsClampedProgress"` →
  5/5 PASS，`internal/server/run/` 不存在、全樹 find facts-ent.jsonl = 0
  （基線同組測試會寫出 120 行檔案）。
- 測試新增/修改：internal/obs/facts_ent_test.go（TestFactsPathFromEnv 改斷言
  預設停用；新增 TestFactsWriterSkipsSessionless；保留 TestFactsWriterEmitKeys）、
  internal/server/server_entfact_test.go（新增 TestEntFactSessionlessSuppressed，
  走 entFact 漏斗 + 進程級 writer 重指測試 sink，順序無關）。

## 檔案
- src/internal/obs/facts_ent.go（+7/-6：FactsPathFromEnv 嚴格 opt-in、Emit 守門）
- src/internal/obs/facts_ent_test.go（+41/-3）
- src/internal/server/server_entfact_test.go（新增 +41）
- docs/fix-log-20261226-obs-rework-f5.md（本檔）

## 風險
- blank_name / no_char 的 entry_decision deny 事件（有 session、無名字）現在被
  過濾（spec 要求 character_ref 非空才發）；如日後要觀察拒絕原因，需在事件側補
  佔位 ref，不屬本票。
- 既有部署若依賴「不設 env 也有預設檔」需改為顯式設 TW2_FACTS_B_FILE；與
  L4/L5 的 opt-in 慣例一致，止血中的 TW2_FACTS_B_FILE=off 等效於未設。
- 未測：真實客戶端進世界的端到端（本票僅 Go 測試樹 + 既有進世界測試）；
  未 push、未 rebuild、未重啟。
