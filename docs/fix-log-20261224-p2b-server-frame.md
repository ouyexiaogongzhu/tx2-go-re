# fix-log-20261224-p2b-server-frame — P2b 下行 b801 幀族錯置修復（wave2）

```
CF gate: p2b-wave2 count=0 opposing=false（無前例，屬新問題）
```

- 分支：`fix/p2b-server-frame`（worktree `/tmp/wt-p2b`，基線 `b2f68ab`＝audit/skip-class-round7 主線 HEAD）
- 對賬：`tools/frame_audit/byte_diff_report_8.md`（pcap `/tmp/bp_entry_O.pcap`，n=753，createOK +4341ms）
- TW2-RE-SWEEP（⑯，via=contextforge）：findings=3/13 kinds=behavior/layout/deadend（round-7 完成之覆蓋，本輪沿用其 corpus 決證）

## 一、根因

round-7（`byte_diff_report_7.md`）定罪 4 個下行 b801 clientInterface 幀（GO-ONLY：golden 全流 40,967 個 S>C 幀下行 b801=0）：

| # | createOK 相對 | msgID | body | 發送端 |
|---|---|---|---|---|
| 1 | +1350ms | 0xa4 | `020000004700000047000000`（load 71/71） | `vitalsRegenTick` 週期 `s.pushLoad(e)`（server_sync.go:736→:1467） |
| 2 | +2800ms | 0x5b | `[u32 gameSec][u32 frac]` | `worldClockTick` 30s tick `rawSend(BuildServerTime…)`（server_worldclock.go:69-77） |
| 3 | +22493ms | 0xa4 | 同 #1 | 同 #1 |
| 4 | +32800ms | 0x5b | 同 #2 | 同 #2 |

corpus 決證（`capture/golden-session-1222/analysis/frames.json`）：

1. **load 推送是變更驅動**：golden 9c01 內嵌 d9/da 只出現在進場 cluster（C2-rel 4.1–23.1s）與載重變更點（cur 0→50→53 @+102.99s/+183.13s、max 120→200 @+68.97s）；502s 閒置窗**無任何週期性 load 下行**。go 的週期 b801/0xa4（load 71/71 恆值）無 corpus 對應 → 屬 D12-subtract 類，抑制。
2. **30s 週期時間載體＝9c01 e7**：golden WORLD 桶 e7 17 幀、dt 29.99~30.02s、首幀 createOK+13.959s；go 已由 autoEnter entry-timeline 以同位形發出（`emitFn(13950, chanEntFrame7)`，report_6 e700#1 golden 13959 vs go 13964 PASS Δ5ms）→ worldclock 再發一個 b801/0x5b 只會在 golden 未出現的相位多幀，抑制。
3. **同語義 9c01 內嵌載體已齊**：e7（30s 時間）、8c（屬性/時間對 push，兩 u32）、d9/da（load 變更驅動）皆由 entry-timeline/replay 承擔，無需新寫 9c01 發送器。

## 二、修法

1. `src/internal/server/server_sync.go` — `vitalsRegenTick`：移除週期 `s.pushLoad(e)` 呼用（sessDead 守衛保留改註）；`pushLoad` 本體保留為 ported ORIG 形（無 caller，慣例同 `pushServerTime`）；頭註記 corpus 判定。
2. `src/internal/server/server_worldclock.go` — `worldClockTick`：移除 b801 `rawSend(BuildServerTime…)` 與 `ServerTimeEnabled` 閘（config_impl.go:1172 的 TW2_SERVER_TIME 預設 ON 不動，僅此處不再發幀）；phase 切換日誌保留；`protocol` import 隨之移除。
3. **不改**：`readProbeTick`／D12、9801 發送端、protocol builder。

### 任務點 2 評估結論（9801 keepalive）

- **錨點**：report_2 的首幀 Δ+5009ms 屬跨相位差集假象（pk-73f0742b「跨相位差集不可直接定罪」）；round-7 M 捕包同代碼路徑已證錨點對齊——nth1 golden 3891 vs go 3896（Δ5ms PASS）。in-world 節拍由 autoEnter 維護時間線發出（emit 3882/8880/13881/21203 C2-rel，本輪 diff 未觸及）→ **錨已對齊，不改錨**。
- **D12**：golden WORLD 桶 9801 全數 sub=03（時間線節拍）；go in-world 節拍 sub=02；若解除 D12 的 in-world 跳過，`readProbeTick` 會送出 golden 從未出現的 sub=00 節拍 → D12-subtract 違規。**不動 D12**（任務允許之「只改錨不動 D12」分支成立）。

## 三、數據

1. **測試**：`go build ./...` OK；`go test ./...` 唯一紅 `TestCheckBoatsLoopBodyGolden`（唯一既有基線紅）；`go test ./internal/protocol/` ok（builder bytes 測試 golden169_test.go:340、reverse_gate_test.go:72/:142 未受影響）。
2. **b801 對賬**（byte_diff8）：
   - M（修復前，b2f68ab）：下行 b801 **4**（GO-ONLY×4）
   - N（中間態：僅 worldclock 修復）：**5**＝0×5b＋5×a4（印證修法①）
   - O（本修復全量）：**0**＝golden 0 → **GO-ONLY 歸零** ✓
3. **9801 不退步**：
   - 桶 census：LOGIN g=0/v=2（流程起點慣例差，round-7 既有）、SELECT g=4/v=0（既有）、WORLD g=100/v=9（go 窗 48.0s ≔ golden 502.1s 等比 ~0.19 vs ~0.20 幀/秒）✓
   - WORLD nth 節奏：go 中位數 5001ms＝golden 5001ms；單一 10.3s 維護凹陷與 M 相同形（21217→31518 vs 22712→33011）✓
   - 相位：O 對 golden 錯 ~+1.5s（GAP-MISALIGN 行）——**N vs O 逐拍僅 ~14ms 常數偏移、錯位形狀逐行一致**（900/5404/10415/15403 vs 304/5390/10389/15389），而 M-era 同代碼路徑對齊 → 相位偏移是**捕包流程變異**（bot C3→entry 滯後差），非本修復引入；發送端代碼零改動。
4. **無新增 GO-ONLY**：census 全桶無新 GO-ONLY op（僅既有 LOGIN 9801×2）；WORLD GOLDEN-ONLY（0a00×19、e700×16、33b8×273 等）為窗長邊界效應（golden 502s vs go 捕包 48s），類別同 round-7 註記。
5. **wire-gate（observe）**：5 行違規全為 C>S 既有類（0xffa4 unknown-op 登入幀、0x8100/0x8200 bad-length 選角幀——round-2 已翻案「輸入依賴」）；S>C 無 b801 違規、無新違規類 ✓
6. **運行日誌**：修復後 cluster log `pushLoad: eid` 0 次、worldclock push 日誌 0 次。

## 四、產物與重現

- 修改：`src/internal/server/server_sync.go`、`src/internal/server/server_worldclock.go`
- 新增：`tools/frame_audit/byte_diff8.py`（byte_diff7 之 round-8 改題複本，數據邏輯同源）、`tools/frame_audit/byte_diff_report_8.md`、`tools/frame_audit/probe_botv43_pcap.py`（bot 副本＋全包 pcap writer，`PROBE_PCAP` env）、本文檔
- 重現：
  ```
  TW2_ROOT=/tmp/wt-p2b/run/s1-root ./bin/tw2cluster run --conf conf-s1/cluster-s1-p2b.ini
  PROBE_PCAP=/tmp/bp_entry_O.pcap PROBE_OUT=/tmp/probe_p2bfix_O.out HOLD_S=45 \
    python3 tools/frame_audit/probe_botv43_pcap.py 127.0.0.1 32600
  python3 tools/frame_audit/byte_diff8.py --pcap /tmp/bp_entry_O.pcap --report tools/frame_audit/byte_diff_report_8.md
  ```
  （conf-s1-p2b.ini＝cluster-s1.ini 僅改 TW2_ROOT，未入庫；db 以 `bin/tx2seed -account botv43 -password probe12 -char 江南·流雲渡` 播種）

## 五、時間解剖＋壓縮

- 實耗 ≈2.5h（計劃 2.5h）：corpus 決證與代碼勘察 45min／修法+單測 25min／捕包 harness 三輪 70min／對賬+報告+文檔 30min。
- 壓縮手段：N-O 雙捕包對照一步排除「回歸 vs 環境」（省 git-bisect 迴圈）；bot 內嵌 pcap writer 免 sudo/tcpdump（userspace 與 M 同構）；修復取「抑制」而非「重路由」→ 9c01 載體零新代碼。
- 依據：pk-72efe989（round-6 對賬方法）、pk-73f0742b（相位分桶）、pk-7021a566／pk-95805232（entry timeline）、pk-d307d85f（D12-subtract）。
