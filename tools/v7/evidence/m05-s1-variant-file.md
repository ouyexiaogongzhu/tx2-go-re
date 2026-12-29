# m05-s1-variant-file ❓ — v7 marker 證據檔

- 問題：s1 變體：repo 無 s1 檔、ORIG 原文未能重引→存疑❓
- 所需證據類型：ports-s1.xml 存在性＋變體選擇機制的 file:line
- 結論：**resolved**
- corpus：tx2-go-re @ 435a070（本 worktree 唯讀掃描）
- 生成：tools/v7/resolve_m05-s1-variant-file.py（機器產生，人審以 anchor 反查）

## MCP 查詢（ContextForge，via=platform MCP）

- class0: `ports-s1`, `portsXMLFor`, `TW2_PORTS_XML` → 8 命中

## 掃描命中（源碼）

- `src/cmd/tw2cluster/main.go:83`: `portsPath = portsXMLFor(conf)`
- `src/cmd/tw2cluster/main.go:181`: `// portsXMLFor resolves the ports.xml path: --conf's directory sibling data/ports.xml,`
- `src/cmd/tw2cluster/main.go:183`: `func portsXMLFor(conf string) string {`
- `src/cmd/tw2cluster/main.go:200`: `tp := loadTopo(portsXMLFor(conf))`
- `src/cmd/tw2cluster/main.go:80`: `// --conf-sibling heuristic; children inherit it via TW2_PORTS_XML.`
- `src/cmd/tw2cluster/main.go:86`: `_ = os.Setenv("TW2_PORTS_XML", portsPath)`
- `src/cmd/tw2cluster/main.go:182`: `// else the svclib default (TW2_PORTS_XML / <root>/data/ports.xml).`
- `src/cmd/svclib/svclib.go:75`: `if p := strings.TrimSpace(os.Getenv("TW2_PORTS_XML")); p != "" {`

## 錨點（硬閘：每 marker ≥1 file:line）

- `src/cmd/svclib/svclib.go:75`
- `src/cmd/tw2cluster/main.go:83`
- `src/cmd/tw2cluster/main.go:183`

## 證據契約（OBS 3.2.2）四欄

**Proven**（逐項原位置）：
- `data/ports-s1.xml` 存在（736B；login=32600 baseapp=32601 registry=32610 db=32620 map=32701-32717）——v7「repo 無 s1 檔」被靜態核查否定。
- 變體選擇只經顯式入口：`svclib.go:71-83` PortsXML（--ports explicit → `svclib.go:75` TW2_PORTS_XML → data/ports.xml → config.PortsPath）；cluster 繼承 `main.go:85-87` os.Setenv("TW2_PORTS_XML")。
- `main.go:48-57` --ports flag（G12：曾靜默跌穿，現已 honor）。

**Inference**：
- 原標「ORIG 原文未能重引」屬語料重引問題（當時 235 SSH 進行中）；本輪以 repo 檔案存在性替代定證，ORIG 對應原文重引仍 NOT_RUN。

**Missing evidence／缺口（如實記，唔冒充覆蓋）**：
- src 內 grep `ports-s1` 命中 0 條＝無自動選擇路徑（s1 只能手動 --ports 啟用）。
- ORIG 旁證（tw2cluster.exe decompile 是否含 s1 檔名）無：NOT_RUN。

**Verification result**：
- resolve_m05-s1-variant-file.py 實跑：檔案存在 ✓（736B）；anchor 3/3。
