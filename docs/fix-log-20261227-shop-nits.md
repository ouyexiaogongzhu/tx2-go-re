# fix-log 2026-12-27 shop-nits（FrameOps stale 標籤）

- server_stall.go:552：`"0xd8 cash24"` → `"0xd8 cash"`——0xd8 是 BuildCashSyncD8 的 stall cash sync varlen 幀，cash24 是舊 0x58 propType-24 名稱（auditshop.md 必修②）；純字串標籤，無測試斷言此字串（grep 全 repo 僅此一處），facts 測試僅斷言 len(FrameOps)==3。
- 已知既有 flake（非本票）：TestStallSellDuplicateResendNoDoubleDebit 在全 suite 高 IO 負載下偶發雙扣（server_stall.go:477 `now.Sub(lastBuyAt) < 1s`，首次呼叫 >1s 即漏 dedup）；solo 10/10 綠，改前基線也偶發，與本標籤改動無關。
