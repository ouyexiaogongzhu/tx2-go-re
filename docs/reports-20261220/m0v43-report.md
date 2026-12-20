# m0v43 bot 驗證報告 — 全流程入世界＋新 framelog 驗 0007/幀序/FSM

CF gate: m0v43-bot-verify count=0 opposing=false（無前例，屬新問題）
日期：2026-12-21 06:57–06:58（+0800）
對象：235 `~/rea-work/tx2-go-re` HEAD=ed34548（含 59da2f5 0007 attr-run 修復＋framelog.go）
叢集：`bin/tw2cluster run --conf conf-test/cluster.ini`，重啟 log `logs/cluster-restart-063211.log`，gate UDP 32200 / base 32201（14 proc，06:32 起）
bot：`tools/probe_botv43.py`（新檔，b8 真客戶端方言；probe_zerochar.py D15 二輪已證幀形）＋`src/cmd/botv43/main.go`（miniclient 0x98 方言嘗試，見「殘留事實」）

壓縮：原 ETA 60 分 → 25 分｜依據：復用 probe_zerochar.py 幀形（pk-D15 二輪）＋伺服端 onB8Channel 契約（server_login.go:466-630），零新協議逆向

---

## ① bot 全流程（PASS）

`python3 tools/probe_botv43.py 127.0.0.1 32200 botv43`，transcript `probe_botv43.out`：

| 步 | 幀 | 結果 |
|---|---|---|
| login | a1(163B) → a4ff(40B) status=1 basePort=32201 | ✓ |
| claim | baseAppLogin(20B) → 00ff(15B) channelKey=0xb6b80c68 | ✓ |
| channel | startBusiness(6B) → b801 ctr0(10B) → 9c01 ack＋0006 createBasePlayer eid=1 | ✓ |
| charlist | enableEntities(19B) → 0080(2)回列表＋0081 number=0（PwdGate 400ms 兜底未觸發，直推） | ✓ |
| create | C2 `[len=12][江南·流雲渡 GBK bdadc4cfa1a4c1f7eb85b6c9][9B tail]` → 0080(2)「創建成功」＋0082＋0081 number=1 | ✓ DB id=1237 |
| select | C3 `[len=12][GBK name]` → 入世界爆發 | ✓ |
| entry | 0005 → 0006(eid=2) → 0008(97B) → 0008(26B ToD) → 0007(625B) → 0080(6)放行 | ✓ 幀序見② |
| AoI storm | 0x0c×223 ＋ 0x0a×223 ＋ 0xed×1 ＋ 0x33 mover×202 ＋ e5/e6×1 | ✓ 見②-5 |
| hold | 32s，b8 心跳 ctr=4..10 每 5s，ack ctr 0x99→0xab 連續遞增，e5/e6 對每 5s 一對（21.3/26.3/31.3/36.3/41.3/46.3s） | ✓ 收發全通、無凍結 |

## ② framelog 驗證（全部 PASS，needle 引 235 `log/gate.log`）

**幀序對照（go.exe D11 節奏 vs 本輪實測，gate.log:69086-69157）**

| ORIG 節奏（autoEnterAfterCreate 註解） | 實測 | 幀 |
|---|---|---|
| 0005 RESET +1.17s | 06:57:59.518 | `發 id=5 resetEntities … 3B` (gate.log:69086) |
| 0006 +1.38s | 06:57:59.728 | `發 id=6 createBasePlayer eid=2 type=0 10B` |
| 0008 93/97B +1.38s | 06:57:59.736 | `發 id=8 spaceData space=0x1 key=0(ToD) … 97B` |
| 0008 ToD +2.51s | 06:58:00.858 | `發 id=8 spaceData … initialTimeOfDay=1545.607 gameSecondsPerSecond=8 26B` |
| 0007 CCP +2.72s | 06:58:01.067 | `發 id=7 createCellPlayer space=0x1 name=… ★（属性流·世界入口） 625B` (gate.log:69114) |
| 0080 flag6 +2.74s | 06:58:01.087 | `發 id=80 loginReply status=6 (放行进世界) 10B` (gate.log:69156) |
| 0x33 own +2.74s / 0xed +2.89s | 06:58:01.07/01.07 | RX 44B `33 0200…` ＋ RX 30B `ed 000c…` |
| 223×(0x0c+0x0a) +3.12..4.6s | 06:58:01.5-03.0 | RX 223×21B(0x0c)＋223×51-63B(0x0a) |
| mover 0x33 sweep +3.3..6.5s | 06:58:04.4-04.8 | RX 202×44B(0x33) |
| e5/e6 對 +6.55s 起 5s 節拍 | 06:58:04.8 起 | RX 26B e5/e6 對，5s 一對至 hold 結束 |

1. **0007 長度與 run 邊界 — PASS（byte-exact）**
   - 本輪 0007 = 625B（gate.log:69115 `(625B)`），bodyLen=0x026d=621，621+4=625 自洽。
   - vs go.exe ground truth（183 `/tmp/goexe-map1.log` d11x 會話，617B「CellEntity 头＋属性流」）逐 byte diff：
     - 差異僅 2 處：bodyLen 低字節（621 vs 613，Δ8）＋名字段（len 字節 12 vs 4，Δ8）——名稱江南·流雲渡(12B GBK) vs d11x(4B)，Δ8 自洽傳導。
     - 前綴 [0:191] 除 bodyLen 外逐 byte 相同（eid=1、space=0、pos=(1582.0,1.0,-302.0)、0xff 標記全同）。
     - **體格塊 `09010000000000803f` 雙方 verbatim**（go.exe d11x 同形；本輪 create C2 tail `01 00 00 00 0000803f 01` → phys=09010000000000803f，重啟 log:6617 區 `createRole: account="botv43" … phys=09010000000000803f`）。
     - physique 起之 **404B 屬性流/run 區逐 byte 完全相同**（0 差異）→ 59da2f5 run 邊界修復在真 bot 會話成立。
2. **無 FSM reset — PASS**：窗口內 0005 resetEntities 恰 1 次（入世界頭，gate.log:69086）；hold 32s 期間 0 次 0005、無 error/FSM 行（gate/map/game log 無新錯誤）。
3. **無空名 c3/C2 重播 — PASS**：本 gate.log 代 `EMPTY name dropped` 計數=0；createRole 僅 1 次（id=1237），無 m0v12 型 0080(2)+0082 毒環（全窗口 0080(2) 共 3 幀 = 正常 charlist/create 流）。
4. **無 NUL 名 ack 凍結 — PASS**：本輪 C3 帶 12B 真名，b8NameAck 正常回；hold 心跳 b8 ctr=4..10 全部 15B 9c01 ack 且 ctr 單調遞增（0x99→0xab），GBN 發送環全程暢通（D6 契約），無 m0v41 型凍結。
5. **AoI 223 實體進場 — PASS**：`logs/cluster-restart-063211.log` 內 gate 行 `aoiStorm: eid=2 space=1 npcs=223 chanSeq=655`；boot 行 `statics: space=1 enriched=116 spawned=158 (doc count=223)`；客戶端 RX 實數 **0x0c=223、0x0a=223**（probe_botv43.out 逐幀計數），與 D10 parity（go.exe 223 = go-re 223）一致。

## ③ client 級（vm10022 twact.py）— SKIP

183 ping 192.168.100.22 100% loss、無 virsh/KVM 工具、183/235 均無運行中 VM → 客戶端 VM 不可達（比黑屏更早一步），按指示跳過不修。twact.py 腳本在 `~/rea-work/m0-evidence-d13/twact.py` 可日後復用。

## ④ 殘差

**無新殘差**。全流程幀序、節奏、0007 位元形、AoI 數量全部對齊 go.exe/ORIG ground truth。

殘留事實（非殘差，記錄備查）：
- miniclient（0x98 方言）走 `onChannelPacket`（server_login.go:352），其 kind 0x08 分支 ack 後**不推 charlist**（enableEnt→charlist 只在 b8/bc 包裹 `onB8Channel` 路徑）且 0xC2 create 未入 switch → 0x98 方言無法走完 create→world。bot 級驗證一律用 b8 方言（probe_botv43.py / probe_orig_replay.py 形）；`src/cmd/botv43/main.go`（未 commit）留作 0x98 方言斷點樣本。
- 本輪 charlist 在 enableEntities 後直推（PwdGate 400ms 兜底未等到——帳號 botv43 為 a1 時 EnsureAccountCredential 落 credential，hasPwd=true 應 defer，但實測未 defer；與 01:32 m0probe35 舊會話行為一致，非本輪引入）。

## ⑤ 產物

- 235：`tools/probe_botv43.py`（新）、`probe_botv43.out`（transcript）、`src/cmd/botv43/main.go`（未 commit，0x98 方言樣本）、`logs/botv43-m0v43-*.log`
- 183：本報告 `~/rea-work/m0-evidence-d15/m0v43-report.md`；幀樣本 `~/.hermes/cache/scratch/m0v43-0007-go.bin`（625B）／`m0v43-0007-goexe.bin`（617B）
- 未 commit/push（按指示）

## 收尾

- 時間解剖：gate/方言排查 15 分（miniclient 0x98 死路→b8 方言）、bot 編寫跑通 8 分、驗證+byte-diff 10 分。
- 知識條目：CF record 見下行（idempotency_key=m0v43-bot-verify-20261220）。

CF: record pk-75ffdef3-0dbf-4d11-a910-348000412cc8 m0v43-bot-verify FINDING (PROPOSED, repo tx2-go-re@ed3454812c2)
