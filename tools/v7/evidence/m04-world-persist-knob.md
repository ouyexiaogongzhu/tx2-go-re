# m04-world-persist-knob ❓⚠️ — v7 marker 證據檔

- 問題：worldclock.json TW2_WORLD_PERSIST 代碼零命中
- 所需證據類型：真實 persist knob 名＋寫檔路徑的 file:line
- 結論：**resolved**
- corpus：tx2-go-re @ 435a070（本 worktree 唯讀掃描）
- 生成：tools/v7/resolve_m04-world-persist-knob.py（機器產生，人審以 anchor 反查）

## MCP 查詢（ContextForge，via=platform MCP）

- class0: `TW2_WORLD_PERSIST` → 0 命中（0 命中 → 換類）
- class1: `worldclock`, `ClockFile`, `savePersisted` → 59 命中

## 掃描命中（源碼）

- `src/internal/worldclock/clock.go:1`: `// worldclock is the shared game-time clock (tw2game authoritative, others follow).`
- `src/internal/worldclock/clock.go:3`: `// Core clock ported from zword worldclock--*.c (tw2server.exe, binary`
- `src/internal/worldclock/clock.go:6`: `//	ClockFile     @0x820b40  TW2_WORLD_CLOCK_FILE (TrimSpace) -> else Join(root,"worldclock.json")`
- `src/internal/worldclock/clock.go:18`: `package worldclock`
- `src/internal/worldclock/clock.go:73`: `// (TrimSpace) when set and non-empty, else filepath.Join(root, "worldclock.json").`
- `src/internal/worldclock/clock.go:78`: `return filepath.Join(root, "worldclock.json")`
- `src/internal/worldclock/clock.go:181`: `return fmt.Sprintf("worldclock start=%d rate=%.2f authoritative=%v elapsed=%.0fs",`
- `src/internal/worldclock/clock_test.go:1`: `package worldclock`
- `src/internal/worldclock/clock_test.go:20`: `// TestClockFileJoinRoot: with no override, ClockFile = Join(root, "worldclock.json").`
- `src/internal/worldclock/clock_test.go:26`: `want := filepath.Join("/var/lib/tw2", "worldclock.json")`
- `src/internal/worldclock/clock_test.go:36`: `path := filepath.Join(dir, "worldclock.json")`
- `src/internal/worldclock/Goldeninit_test.go:1`: `// Goldeninit_test.go — constant-level golden tests for worldclock.init.`

## 錨點（硬閘：每 marker ≥1 file:line）

- `src/internal/worldclock/clock.go:75`
- `src/internal/worldclock/clock.go:78`
- `src/internal/worldclock/clock.go:48`
- `src/internal/worldclock/clock.go:121`
- `src/internal/worldclock/tod.go:27`

## 證據契約（OBS 3.2.2）四欄

**Proven**（逐項原位置）：
- 真實 knob＝`clock.go:75` TW2_WORLD_CLOCK_FILE（TrimSpace 非空則用），default `clock.go:78` filepath.Join(root, "worldclock.json")；TW2_WORLD_PERSIST 呢個名喺 corpus 確實零命中（class0 0 hits）——v7 原查詞錯名。
- 讀路徑：`clock.go:43-48` package init → loadPersisted()；`clock.go:90-92` os.ReadFile(ClockFile())。
- 寫路徑：`tod.go:21-27` SetRate → savePersisted(startMs)；`clock.go:108` savePersisted → `clock.go:121` os.WriteFile(ClockFile(), JSON, 0644)。
- 觸發面：`tw2game/main.go:27` SetAuthoritative(true)（時鐘擁有者）；GM 寫入口 `tw2gm/main.go:172` /gm/api/worldclock handlePost。

**Inference**：
- 「代碼零命中」結論嘅正確表述：env 名 TW2_WORLD_PERSIST 不存在（零命中屬實），但 persist 機制存在且以 TW2_WORLD_CLOCK_FILE 命名——v7 標記嘅「機制不存在」暗示要更正為「knob 名不同」。

**Missing evidence／缺口（如實記，唔冒充覆蓋）**：
- savePersisted 嘅非 SetRate 生產呼叫者：grep 另無（寫檔只由 SetRate 觸發）；未實測寫檔內容，NOT_RUN。

**Verification result**：
- resolve_m04-world-persist-knob.py 實跑：class0 零命中→換 class1；anchor 5/5。class0（TW2_WORLD_PERSIST）零命中＝v7 原發現重現且正確；換機制詞 class1 定位真 knob
