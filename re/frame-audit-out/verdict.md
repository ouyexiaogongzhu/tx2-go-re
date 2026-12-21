# verdict.md — 9801/0081/0080  bookkeeping 判定

## 素材說明
- 指定 `sf_orig_login.out` / `sf_go_final*.out` 在本機不存在；ORIG 使用 `wt-diffgate/.../go_replay_acctv2.log`（VM ORIG 雙錄 probe RX）經 adapter；Go 使用 `tx2-go-re/log/gate.log` account=`v` 2026-12-21T15:34:23 切片。

## 次數差異摘要

- **0080**: ORIG=1 Go=1 (Δ=+0)
- **0081**: ORIG=1 Go=1 (Δ=+0)
- **9801**: ORIG=2 Go=2 (Δ=+0)

## B11（pk-d59e974b）對照結論

在本輪素材（ORIG probe `go_replay_acctv2` vs Go `gate.log` v@15:34）下，**9801/0081/0080 發送次數與 ORIG 一致**（各 2/1/1）；diffgate 主要偏離為 **多餘 9c01** 與 0082 row 載荷（角名/裝備）DIFF，非 triage 三 opcode 重發。

## 逐條判定

### V1 — 9801 次數一致

**判定**: 在 bookkeeping 窗內 ORIG 與 Go 均發 **2** 次 9801（bal 後 kind=00；enableEntities 後 kind=03）。**非多發**。

**Go 證據（enableEnt kind=03）**: `98010eea5ceb03000000`

**ORIG 證據（enableEnt kind=03）**: `980184b106b103000000`

**定位**: `src/internal/server/server_login.go:163`（bal 後 kind=00）；`657-659`（enableEntities → 9801 kind=ctr）。`chan98Frame` @ `303-315`。

### V2 — 0081 次數一致

**判定**: 各 **1** 次 characterCount；Go 非多發。 帳目語義一致（entityID=1, number=3, create=3）。

**Go hex**: `008100110100000003030a42383641373438373638`

**ORIG hex**: `00810009010000000303025831`

**定位**: `src/internal/server/server_login.go:1809` `sendCharCountRow`；經 `sendCharacterListNow` `1594` 調用。

### V3 — 0080 次數一致

**判定**: 各 **1** 次 loginStatus flag=2；Go 非多發。

**Go hex**: `00800006010000000200`

**ORIG hex**: `00800006010000000200`

**定位**: `src/internal/server/server_login.go:1595` `mercLoginStatus(1,2)`；builder `279-291`。

### V4 — Go 多發 9c01（C0 選角前 ack；diffgate #6 MISSING）

**判定**: **冗餘/錯時序 channel ack** — 客戶端 0xC0 token 觸發 `onB8Channel` 在 R195 門檻後、`sendCharacterList` 前多打一幀 ctr=4 的 9c01；ORIG bookkeeping 窗內無對齊槽位。**非 9801/0081/0080 多發**。

**Go hex**: `9c010eea5ceb040000000200000001`

**定位**: `src/internal/server/server_login.go:655-672` `onB8Channel` frame ack；C0 路由 `1428-1437` 後 `sendCharacterList`。


---

**判定條數**: 4
