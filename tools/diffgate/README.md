# diffgate — 雙錄 gate.log 字節級對照閘

對比 ORIG（`tw2106serverc.exe`）與 Go 重寫兩側的 `gate.log` 幀序列，按方向 + 首 2 字節 opcode 對齊，輸出 Markdown 報告。

## 構建

在 repo 根目錄（需 `go.work`）：

```bash
/home/vincent/go/bin/go build -o diffgate ./tools/diffgate/cmd/diffgate
```

## 用法

```bash
diffgate --orig /path/to/orig-gate.log --go /path/to/go-gate.log --out report.md
```

## 退出碼

| code | 含義 |
| ---: | --- |
| 0 | 全部幀 OK |
| 1 | 存在 DIFF 或 MISSING |
| 2 | 參數錯誤、讀寫失敗或 log 解析錯誤 |

## Log 規則

- `发` = server→client，`收` = client→server
- 以 4 空格縮進的 hex 續行屬上一幀
- 重複的標題行（`→ peer` / `(NB)`）合併為一幀

## 驗收（repo 根目錄，依賴 `go.work`）

```bash
cd /home/vincent/rea-work/wt-diffgate
export GO=/home/vincent/go/bin/go
$GO build ./src/...
$GO build ./tools/diffgate/...
$GO test ./tools/diffgate/... -count=1
```

主模塊 `go.mod` 在 `src/`；本工具為 `tx2/tools/diffgate` 子模塊，根目錄 `go.work` 將兩者並入同一 workspace。