# fix-log 2026-12-26 — OBS-L1 日誌降噪及執行識別

- 票: MAP task-518cfe28-0eeb-4174-89ca-af7d3f92b067（OPB-OBS Lean v3.2 五包之 L1，P0）
- 分支: `obs/l1-logging`（worktree `tx2-go-re-wt-obs-l1`），基線 `931351d`
- 約束遵守: 只改 235 本 worktree；不 push／merge／rebuild live；不動 protocol.json／golden／測試標答

## 邏輯（做了什麼、為什麼）

1. **主誌與 framelog 回顯分離**（logg/impl.go、server_core.go）
   - 新增 `logg.NewFrame(file)`：framelog 專用建構子，echo 只由 `TW2_FRAMELOG_ECHO` 控制；
     `New()` 主誌行為不變（`TW2_LOG_ECHO` 設定時覆寫 caller 預設）。
   - server_core.go 的 framelog 初始化改用 `NewFrame`——不再讓「TW2_LOG_ECHO 開 → 主誌逐幀回顯」
     的隱式行為（舊 impl.go:26 覆寫 server_core.go:130）再延一層。hex/raw 取證開關不動。
   - framelog 檔案本就獨立存在（TW2_FRAMELOG=1 時），回顯分離後主誌不再混入幀行。

2. **高頻初始化事件聚合**（framelog.go、server_entity.go、types.go、server_core.go）
   - Server 新增 boot 聚合器（`bootAgg`/`muBoot`/`booted`）。`registerMonster` 在 boot window 內
     記入 `bootEvent("registerMonster")`；`Start()` 結尾關窗並 `flushBootAgg()`，
     每個事件輸出一行：`bootAgg event=registerMonster count=N first=… last=… service=… maps=…`。
   - 異常不聚合：重複 eid（覆寫既有怪物）逐行 `registerMonster DUP eid=… overwrites existing entry`。
   - boot 之後的註冊（GM spawn／quest）維持逐行完整細節。

3. **方向／來源／模式分欄**（framelog.go）
   - `framePrefix(sess, dir, origin, mode, pkt, dup)`：`dir=tx|rx`、
     `origin=replay|synth|live|unknown`、`mode=gate|off|-`。
   - origin 由發射點參數傳入：TX 站點結構上都是伺服器合成 → `synth`；RX 對端可能是 live client
     或 replay driver，UDP 層無法區分 → 一律 `unknown`，絕不由方向推測。`live` 枚舉保留給 L2/L3。
   - mode 來自 `protocol.DefaultGate().Enabled()`（Start() 時蓋章）。
   - 舊固定標籤 `src=replay`／`src=synth`（framelog.go:535,543）刪除，既有測試同步更新。

4. **啟動 Manifest**（internal/obs/manifest.go 新套件、svclib.EmitManifest、各 cmd main）
   - 每服務啟動印一行結構化 JSON，鍵名與順序固定：
     `run_id, build_id, git_commit, dirty_state, service_name, instance_id, config_digest,
     protocol_digest, data_revision, store_backend, schema, wire_gate_enabled, wire_gate_rules_version`。
   - `run_id` ← `TW2_RUN_ID`（缺省 unknown）；`build_id` ← ldflags `-X tx2/internal/obs.buildID`，
     fallback 為 VCS 身分的 SHA256 前 12 hex（確定性）；git_commit/dirty_state 來自
     `debug.ReadBuildInfo()`（go build 即嵌入，無需起子程序）。
   - digest 一律現有檔案內容計算，採樣式（size＋head/tail 各 4KB）——6.3MB 形庫與 DB 不拖慢啟動；
     小設定檔（cluster.ini、ports.xml）與 data/wire/*.json 逐檔（排序後）混合。
   - `wire_gate_enabled` ← golden_shapes.json 存在性；`wire_gate_rules_version` ← 該檔採樣 digest。
   - 敏感值不進 manifest：builder 輸入只有 id、backend 名與「檔案內容 → digest」；schema 只出 12 hex。
   - 接線：tw2map/tw2gate/tw2server（store backend 判定後）、tw2dbmgr/tw2actcode（sqlite）、
     tw2game/tw2chat/tw2gm/mini/native/cluster（none）。

5. **事件關聯欄位**（internal/obs/event.go 新套件）
   - `obs.Tracker`：`BeginSession(key) → (session_id, epoch)`（epoch 為程序內單調 session 序號）、
     `CharRef(name)`（固定鹽 SHA256 前 12 hex，跨重登／重啟穩定的匿名 ref，絕不帶原名）、
     `Event(...) → EventCtx{session_id, session_epoch, character_ref, action_id, attempt_id, event_seq}`。
   - 固定 JSON 鍵、`event_seq` 程序內單調。本票只交 API＋測試（規格允許不改全部呼叫點），L2/L3 直接用。

## 數據（實測證據）

- 基線事實（pk-dc662e87-ff6d-4484-a614-7dcd748dadc8）：235 run/cluster-manual-5089628.log 前 80536 行，
  registerMonster 39036 行＋framelog 40665 行＝98.96%；action_id/run_id/trace_id 出現 0 次。
- TDD：先寫 3 個測試檔（logg/echo_test.go、obs/obs_test.go、server/obs_l1_test.go），實作前紅
  （undefined: NewFrame／Build／Tracker／bootAgg）；實作後綠。
- 實跑（235 worktree，go1.25，`-count=1`）：
  - `go build ./...` → exit 0。
  - `go test ./internal/logg/ ./internal/obs/` → ok / ok。
  - 新 server 測試 3/3 PASS（echo 分離＋rx origin=unknown、boot 聚合＋DUP 逐行、boot 後逐行）。
  - `go test ./internal/server/... ./internal/logg/... ./internal/obs/ -count=1` →
    server 僅 `TestCheckBoatsLoopBodyGolden` 紅（基線既有紅；已在乾淨 931351d 一次性 worktree
    重現同一斷言 `empty_npcs: insertion-sort branch = false, want true`，驗證與本票無關），logg/obs ok。
  - `python3 tools/golden_registry_gate.py <主 repo>/capture/golden-session-1222/analysis/frames.json`
    → `OK: 181 families match … (sha d8c16d73…, 72054 frames)`，exit 0。
- 變更量：19 個既有檔修改（+188/−41）＋5 個新檔（2 原始碼＋3 測試＋本文件）。

## 假設與風險

- **併行推進**：實作期間主 repo 被併行 OBS-L4（`6aeaf23`，blackbox）合入，HEAD 已至 `fd1e094`；
  本票按任務釘 931351d。L4 是全新檔案（blackbox_hooks.go 等），與本票改動面不重疊，
  合併/rebase 預期無衝突；基線紅驗證已在 931351d 乾淨 worktree 完成，不受主 repo 漂移影響。
- **origin=live 暫無產生路徑**：UDP 對端身分不可辨，RX 恆 unknown——這是規格要求的保守值，
  不是遺漏；等 L2/L3 提供真實來源訊號才有 live/replay 判別。
- **wire_gate_enabled** 以 golden_shapes.json 存在性近似 DefaultGate 探測主路徑；TW2_WIRE_GATE_DATA
  指到別處的極端部署下 manifest 可能與 gate 實態有差（記錄為已知限制）。
- **instance_id** = hostname-pid（`TW2_INSTANCE_ID` 可覆寫），跨重啟不同是預期語義（識別「這一次程序」）。
- **gofmt**：repo 基線本就非 gofmt-clean（約 50 檔）。本票只保證新增檔 clean、既有檔只動必要行
  （最小 diff），不做全檔重排。
- **回滾**：分支隔離，`git revert <本 commit>` 或刪除分支即完全還原；無資料／協議／golden 變更。
