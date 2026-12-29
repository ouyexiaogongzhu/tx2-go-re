# Qwen4 審計交接 — zombie session reap（2026-12-28）

## 現場狀態
- cluster `obs-3fbd665-r1`（pid 1660940）運行中 1h45m+
- 還原點 `run/bin-bak-pre-fix-20261228/` 46 檔完整
- branch `fix/zombie-session-reap` HEAD=`3fbd665`
- miniclient b801 patch 未 commit（`M src/internal/miniclient/session.go`）

## 重大發現（审计结论）

### 1. reap fix（3fbd665）運行時 0 事件
- `grep -cE "c0LogoutTick|freeEntry|worldDelete" run/cluster-manual-obs-3fbd665-r1.log` = **0**
- fix 係 world-entry 層（keepaliveScan→C0LogoutAt→c0LogoutTick）
- **E2E 無法驗證**：miniclient 卡 `stage=login`，行唔入世界

### 2. 新發現：readProbeTick 重發風暴（同 reap fix 唔同層）
- `server_core.go:1363 readProbeTick`：每 5s（TW2_READ_PROBE_MS）對所有
  `ChannelKey!=0 && !Rejected && !PreEntryDone` session 推 `op=0x9801` 心跳
- 死 login session（`PreEntryDone=false`，永遠入唔到世界）**永不被排除**
- 實測：12 個數據面進程全部 ~56% CPU；死 session tx/dup 不停漲
- framelog 2000 行入面 1046 條係 `op=0x9801(auth) clientInterface(b801)`
- **3fbd665 冇碰 readProbeTick**（git show 確認）→ 呢個風暴係獨立缺陷

### 3. miniclient charlist 解析 bug（阻礙 E2E）
- Go server `mercFrame` 出 `[00][id][len_hi][len_lo][body]`（BigEndian len）
- miniclient IE-mode 計 `bodyLen=(pkt[3]<<8)|pkt[2]`（當 pkt[3] 係 high byte）
  → 對 Go 幀計出 1536 而非 6 → `len(pkt)<bodyLen+4` → **drop**
- ORIG golden（`e2e-20261216-035953/frames.hex #003`）charlist 係包喺
  b801 envelope 入面，行 mercury channel 路徑（ParseBaseAppPacketWith）
- 即 miniclient IE-mode 路徑從來未對 Go server 格式驗證過（無測試覆蓋）

## 根因分層（修正）
原摘要話「三層根因」係 world session（op=0x06/0xef）。但實測發現
**仲有第四層**：login session（op=0x9801）via readProbeTick，3fbd665  COVER 唔到。

## 待辦（Priority）
1. **P0**：readProbeTick 對死 session 無限重發 → 需要加死亡排除（如
   心跳 N 次無 rx 就停止推送／標記 Rejected）
2. **P1**：miniclient charlist 解析 bug → 修正 IE-mode 長度位元組序，或
   改行 mercury channel 路徑（對照 golden #003）
3. **P2**：reap fix E2E 驗證（需要 P1 解決先做到）

## 重現步驟
```bash
ssh desktop
cd ~/rea-work/tx2-go-re
# 風暴證據
ps aux | grep -E "tw2gate|tw2map" | grep -v grep | awk "{print \$2, \$3\"%CPU\"}"
grep -aE "frameSummary sess=" run/cluster-manual-obs-3fbd665-r1.log | tail -4
grep -ac "op=0x9801" run/framelog-obs-3fbd665-r1.log
# reap 0 事件
grep -cE "c0LogoutTick|freeEntry|worldDelete" run/cluster-manual-obs-3fbd665-r1.log
```
