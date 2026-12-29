# m03-gm-server-construct ❓ — v7 marker 證據檔

- 問題：tw2gm 有冇構建 Server❓（grep 零命中）
- 所需證據類型：gm HTTP server 構建/listen/serve 的 file:line
- 結論：**resolved**
- corpus：tx2-go-re @ 435a070（本 worktree 唯讀掃描）
- 生成：tools/v7/resolve_m03-gm-server-construct.py（機器產生，人審以 anchor 反查）

## MCP 查詢（ContextForge，via=platform MCP）

- class0: `NewServer`, `CreateServer` → 2 命中

## 掃描命中（源碼）

- `src/cmd/tw2gm/proxy_routes_test.go:37`: `backend := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {`
- `src/cmd/tw2gm/proxy_routes_test.go:54`: `front := httptest.NewServer(gms.mux())`

## 錨點（硬閘：每 marker ≥1 file:line）

- `src/cmd/tw2gm/main.go:46`
- `src/cmd/tw2gm/main.go:76`
- `src/cmd/tw2gm/main.go:83`
- `src/cmd/tw2gm/main.go:89`

## 證據契約（OBS 3.2.2）四欄

**Proven**（逐項原位置）：
- gm HTTP server 有構建：`main.go:46` newGmServer(targets)、`main.go:72` gms := newGmServer(...)、`main.go:76` net.Listen(tcp, *addr)、`main.go:83` http.Serve(ln, gms.accessLog(mux))。
- ready 收據：`main.go:89` `[gm] ready http=%s targets=%v`。
- targets 來源：`main.go:59` -targets flag / TW2_GM_TARGETS / ports roster。

**Inference**：
- 「grep 零命中」成因：原查詞揀咗症狀/命名詞（Server 構建函數實名 newGmServer）；屬查詢方法論問題，唔係代碼缺構建。

**Missing evidence／缺口（如實記，唔冒充覆蓋）**：
無（源碼定位已齊；8081 實際監聽屬運行時，NOT_RUN）。

**Verification result**：
- resolve_m03-gm-server-construct.py 實跑：class0 零命中→換 class1 命中；anchor 4/4。
