# topodiff — W3 拓撲 diff 閘（replan-20261221.md §7）

函數級 caller→callee 拓撲對比：Go 重寫源碼（`go/ast` 靜態抽取）vs ORIG binary
call edges（unstrip-xrefs／Ghidra，goresym 符號名）。輸出雙向差集：

- **ORIG-only**：ORIG 有、Go 重寫無（真缺漏 → Round3 隊列候選）
- **Go-only**：Go 重寫有、ORIG 無（多餘／改動 → 逐條核對帳本）

Join key＝完整 Go 符號名，兩邊同形：
`tx2/internal/server.(*Session).onMove`、`tx2/internal/console.Enable`。

## 用法

```sh
cd tools/topodiff
go build -o topodiff .
ORIG=~/rea-work/zword-rescue-scout/out/tw2server-v1.1-unstrip-xrefs.txt
./topodiff --src ../../src --orig-edges "$ORIG" --filter tx2/ \
    --out /tmp/topodiff-report.txt
```

報告頭會印統計：`go-funcs / go-edges / orig-edges / matched / ORIG-only / Go-only`，
兩段差集逐行 `caller -> callee`。做閘可加 `--fail-on-diff`（有差集 exit 1）。

## 參數

| flag | 說明 |
|---|---|
| `--src DIR` | Go 源碼根（含 go.mod；讀 `module` 行定 pkgpath 前綴，現為 `tx2`） |
| `--orig-edges FILE` | ORIG call edges（必填） |
| `--filter PREFIX` | 只留 caller 命中前綴的 edge（兩邊同時過濾），例如 `tx2/` |
| `--out FILE` | 報告路徑，`-`=stdout |
| `--strip-func-suffix` | 預設 on：剝 ORIG `.funcN[.funcM]*` 閉包後綴（Go 側閉包歸屬外層函數） |
| `--fail-on-diff` | 差集非空 exit 1（W3 閘用） |

## ORIG edges 格式（`--orig-edges`）

每行一條：

```
<caller> -> <callee>
tx2/internal/console.Enable -> syscall.(*LazyProc).Call
```

`#` 註解與空行忽略。現有資料源：
`~/rea-work/zword-rescue-scout/out/tw2server-v1.1-unstrip-xrefs.txt`
（61,747 edges；`tx2/` 前綴 22,757）。replan 提及的 31,999 Ghidra edges
如另有導出檔，同格式可直接餵入。

## Go 側抽取範圍（v1 已知限制）

- 純函數、package selector 呼叫、本地可推型 receiver 的 method 呼叫會解析；
  pointer/value receiver 形按宣告註冊表選。
- **不解析**（計入 `unresolved-*` 統計後跳過）：interface 呼叫、鏈式表達式、
  func-typed 變數、外部（stdlib）型別的 method、dot-import。
- 閉包體歸屬外層函數；`*_test.go`／`testdata/`／`vendor/` 跳過。
- 對 `--filter tx2/` 的閘用途，以上限制唔影響 tx2/* 內部邊的比對。

## 測試

```sh
go test ./...   # golden：兩邊各 3 函數驗差集＋method 解析＋funcN 剝殼
```
