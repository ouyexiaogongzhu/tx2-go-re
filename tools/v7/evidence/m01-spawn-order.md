# m01-spawn-order ❓ — v7 marker 證據檔

- 問題：cluster spawn 各服務順序未證（圖① a4 節點「順序❓未證」）
- 所需證據類型：spawn 排序機制的 file:line（依賴 rank/deps）
- 結論：**resolved**
- corpus：tx2-go-re @ 435a070（本 worktree 唯讀掃描）
- 生成：tools/v7/resolve_m01-spawn-order.py（機器產生，人審以 anchor 反查）

## MCP 查詢（ContextForge，via=platform MCP）

- class0: `rank`, `depsFor`, `Dependency-order` → 7 命中

## 掃描命中（源碼）

- `src/cmd/tw2cluster/supervisor.go:150`: `// Dependency-order sort (newSup sort.Slice): stable by dep rank.`
- `src/cmd/tw2cluster/supervisor.go:151`: `rank := func(st *svcState) int {`
- `src/cmd/tw2cluster/supervisor.go:170`: `for j := i; j > 0 && rank(s.svcs[j]) < rank(s.svcs[j-1]); j-- {`
- `src/cmd/tw2cluster/supervisor.go:93`: `add(svc.Name, kind, svc.Exe, svc.Args, depsFor(svc.Name))`
- `src/cmd/tw2cluster/supervisor.go:204`: `func depsFor(name string) []string {`
- `src/cmd/tw2cluster/loop.go:152`: `deps := depsFor(svc.Name)`
- `src/cmd/tw2cluster/supervisor.go:150`: `// Dependency-order sort (newSup sort.Slice): stable by dep rank.`

## 錨點（硬閘：每 marker ≥1 file:line）

- `src/cmd/tw2cluster/supervisor.go:151`
- `src/cmd/tw2cluster/supervisor.go:154`
- `src/cmd/tw2cluster/supervisor.go:164`
- `src/cmd/tw2cluster/supervisor.go:169`
- `src/cmd/tw2cluster/supervisor.go:204`
- `src/cmd/svclib/svclib.go:245`

## 證據契約（OBS 3.2.2）四欄

**Proven**（逐項原位置）：
- spawn 順序由顯式依賴 rank 表定義：`supervisor.go:151-167`（dbmgr=0/gate=1/map=2/game=3/chat,team,actcode=4/gm=5）＋插入排序 `supervisor.go:169-175`。
- 依賴邊：`supervisor.go:204-219` depsFor（gate←dbmgr；map/game/chat/team/actcode←dbmgr,gate；gm←dbmgr）。
- ini roster boot order：`svclib.go:245-261`（dbmgr, gate, maps, game, chat, team, actcode, gm）。
- 順序總結：dbmgr(0) → gate/zone(1) → map-N(2) → game(3) → chat/team/actcode(4) → gm(5) → 其他(6)；bootstrap 按 svcStates 次序行（supervisor.go:25-26），spawn 間隔 START_GAP_MS=400（conf.go:83）。

**Inference**：
- 圖① a4「順序❓未證」係 v7r2 盤點時未引源碼行；rank 表本身已係 ORIG tw2cluster.exe decompile-verified（supervisor.go:3 註解 round 6B），方向無新歧義。

**Missing evidence／缺口（如實記，唔冒充覆蓋）**：
- 運行時實測（進程啟動時間戳對比）無：NOT_RUN（靜態解決範圍外，屬 T2 capture lane）。

**Verification result**：
- resolve_m01-spawn-order.py 實跑：anchor 全數命中（6/6）；keyword classes 命中見上。
