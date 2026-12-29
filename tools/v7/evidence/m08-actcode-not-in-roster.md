# m08-actcode-not-in-roster ❌ — v7 marker 證據檔

- 問題：actcode ❌未啟動——靜態上係咪 roster 不含
- 所需證據類型：spawn roster 來源＋ini 節缺席的 file:line
- 結論：**resolved**
- corpus：tx2-go-re @ 435a070（本 worktree 唯讀掃描）
- 生成：tools/v7/resolve_m08-actcode-not-in-roster.py（機器產生，人審以 anchor 反查）

## MCP 查詢（ContextForge，via=platform MCP）

- class0: `ini.Enabled`, `kindFor`, `depsFor` → 8 命中

## 掃描命中（源碼）

- `src/cmd/tw2cluster/supervisor.go:91`: `for _, svc := range ini.Enabled() {`
- `src/cmd/tw2cluster/loop.go:150`: `fmt.Printf("\n启动顺序与依赖图（共 %d 个）：\n", len(ini.Enabled()))`
- `src/cmd/tw2cluster/loop.go:151`: `for i, svc := range ini.Enabled() {`
- `src/cmd/tw2cluster/supervisor.go:92`: `kind := kindFor(svc.Name)`
- `src/cmd/tw2cluster/supervisor.go:177`: `func kindFor(name string) cluster.Kind {`
- `src/cmd/tw2cluster/supervisor.go:93`: `add(svc.Name, kind, svc.Exe, svc.Args, depsFor(svc.Name))`
- `src/cmd/tw2cluster/supervisor.go:204`: `func depsFor(name string) []string {`
- `src/cmd/tw2cluster/loop.go:152`: `deps := depsFor(svc.Name)`

## 錨點（硬閘：每 marker ≥1 file:line）

- `src/cmd/tw2cluster/supervisor.go:91`
- `src/cmd/tw2cluster/supervisor.go:161`
- `src/cmd/tw2cluster/supervisor.go:212`
- `src/cmd/svclib/svclib.go:245`

## 證據契約（OBS 3.2.2）四欄

**Proven**（逐項原位置）：
- spawn roster 只來自兩處：ports.xml map 名冊＋cluster.ini [service] 節經 `supervisor.go:90-93` ini.Enabled()；boot order 固定 `svclib.go:245`（dbmgr, gate, maps, game, chat, team, actcode, gm——有節才 spawn）。
- repo 交付 ini 節表：`conf-test/cluster.ini`: cluster,env,dbmgr,gate,map-1,game,zone2,zone3,chat,team（actcode=False，gm=False）；`conf-test-d1/cluster.ini`: cluster,env,dbmgr,gate,map-1,game,zone2,zone3,chat,team（actcode=False，gm=False）；`conf-test-d2d3/cluster.ini`: cluster,env,dbmgr,gate,map-1,game,zone2,zone3,chat,team（actcode=False，gm=False）。
- rank/deps 表雖含 actcode（supervisor.go:161/212），但只係「若有節」嘅排序——唔係 spawn 來源。
- tw2actcodeq/mini/native/server monolith 同理無節（dorm ❌類全部同因）。

**Inference**：
- 「❌未啟動」的靜態成因＝roster 缺節；唔排除運行時有人手起 actcode（design doc 有 P3 加裝說法）——靜態結論限定於「預設交付配置唔會自動起」。

**Missing evidence／缺口（如實記，唔冒充覆蓋）**：
- 235 live 機 cluster.ini（deploy 面，非 repo 面）無核：NOT_RUN（禁動 live，讀檔屬 T10 運維面）。

**Verification result**：
- resolve_m08-actcode-not-in-roster.py 實跑：三份 ini 節表核對完成；anchor 4/4。
