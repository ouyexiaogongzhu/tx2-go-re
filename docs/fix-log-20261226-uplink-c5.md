# fix-log 2026-12-26 uplink c5（dispatchIE 缺 case 0xc5 → onSwitchChannel）

## 邏輯
- 症狀：golden 1222 上行有 `b801` 內 `0xc5` IE，1b9819c 的 `dispatchIE` switch 無此 case → 落 `logUnknownIe`。
- 依據：ORIG asm `cmp r12,0xc5 @0x951349` → 同 `onSwitchChannel` 呼叫；golden `|688`／`|745` 窗內 avatar/attr push（GP-11 第一步審計 `reports/golden-w3-gp11-dispatch-audit.md`）。
- 修法：`src/internal/server/server_login.go` `dispatchIE` 補 `case 0xc5: s.onSwitchChannel(sess, ie.Body)`（+3 行，緊接 `case 0x89`）。
- 測試：`TestGP110xC5SwitchChannelRoute`（+9 行，RED→GREEN）。
- 未做：c1 併 opaque 閘（提案 2，n=1 信心低，待 live 覆核）；R6 census 註解。

## 數據
- 分支 `fix/uplink-c5` commit `64dc41f`；合併 `a8626fe`（push 至 github `integration/w3-20261224`）。
- `go build ./...` OK；`go test ./internal/server/ -run TestGP110xC5SwitchChannelRoute` PASS；全套件唯二既有紅 `TestCheckBoatsLoopBodyGolden` 與基線同。
- 重建＋重啟：bin 8 檔重建於 12-26 12:06（備份 `bin/bak-1b9819c/`），cluster 12:06:18 起（log `run/cluster-manual-a8626fe.log`、`run/framelog-a8626fe.log`），process 計數與重啟前一致（cluster 1／gate 3／map 9／game 1／chat 1／team 1／dbmgr 1）。
- 環境註記：`/tmp`（tmpfs 12G）滿 8.9G → link 得 `disk quota exceeded`；改 `TMPDIR=/home/vincent/tmp-go` 後 build 過。
