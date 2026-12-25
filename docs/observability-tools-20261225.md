# 可觀測性工具組（2026-12-25，branch `tools/observability`）

三個純 Python/Shell 工具，**不改 Go 源碼**，只讀既有產物（gate log、golden frames.json、
minidump、PE）：

| 工具 | 位置 | 用途 |
|---|---|---|
| `session_diff.py` | `tools/frame_audit/session_diff.py` | gate log 時間窗（或 pcap）抽幀 → 與 golden `frames.json` 按 `(dir, op, len)` 序列對齊 diff |
| `crashdump.py` | `tools/frame_audit/crashdump.py` | MDMP 純 struct 解析（例外/暫存器/堆疊返回位址）＋ capstone 反組譯 ＋ docs 已知崩潰位址關聯 |
| `incident.sh` | `scripts/incident.sh` | 一鍵事故包：切 log 窗、抽幀＋ops/len/seq 統計、複本 crash dmp、env、manifest |

---

## 1. 邏輯（設計與判準）

### 1.1 `session_diff.py`

**輸入抽取規則（log）**
- 只認 `[gate] <ISO> INFO gate ` 開頭的行；`[gate] [server] …`（無 ISO）略過。
- RX 觸發：`收包原文 (NB)` → `dir=up`（client→server，即 `收包`）。
- TX 觸發：`发 <label> (NB)`（`framelog.go:195` 一族的 `发 … (NB)` 行）→ `dir=down`。
  前面那行 `发 … NB → peer` **不**觸發，避免重複收同一顆幀。
- 觸發後往下收 `INFO gate  aa bb …`（16B/行）直到湊滿 NB；湊不滿則丟棄並計入 `SKIP`。
- 時間窗 `--since/--until`（含端點）直接比對 log 內的時間字串（log 用本地 +08 牆鐘；
  兩端同基準，所以窗內/窗外自洽）。pcap 模式則用封包 epoch（UTC），窗要用 UTC 給。

**b801 內層 op 解出**
```
b[0]==0x9c and b[1]==0x01 : op = b[6]        → symbol "9c.<b6>"
                            例外：len==15 的 9c 幀是滾動 ack，b[6] 是 0,1,2,… 計數器
                            （金/Go 兩邊起點不同），不是 op → symbol "9c.ack"
b[0]==0xb8                 : op = b[6] (msgID) → symbol "b8.<b6>"   （特徵）
其他                        : 前兩 byte hex     → symbol "<b0b1>"    （如 0082 / a100 / 9801）
```
JSON 內每幀保留 `op_byte = b[6]` 原值，特殊化只影響符號化。

**對齊與分類**（`difflib.SequenceMatcher(autojunk=False)`，先剪共同前後綴以避開 O(n·m)）
- `EQUAL`：同 token。
- `MISSING`（golden 有、Go 無）：`delete`；凡落在序列尾端者標為 **TRUNC**（golden 尾巴超出
  log 窗），不計入缺陷。
- `EXTRA`（Go 有、golden 無）：`insert`。
- `replace` 區塊再拆四類：同多重集 → `OUT-OF-ORDER`；同 `(dir,op)` 不同長度 → `LEN-DIFF`；
  其餘 → 分別歸 `MISSING` / `EXTRA`。
- **ACK 規則**（針對本輪 0xC0 token 根因）：golden 裡 `up b8.c0 48B` 後面必須是
  `down 9c.ack 15B`。逐對檢查 Go 那一對，缺則 `ACK MISS`。
- 逐 `(dir,op,len)` 統計 `STAT`（golden vs Go delta）。

**注意（已知限制）**：全域對齊在「第一次分流」之後（Go 每秒重傳 99 顆 `b8.c0`，golden 只 1 顆）
會產生漂移，`MISSING/EXTRA` 的數量因此含對齊噪音；要用來定位單一缺陷時看 `ACK_RULE`
與 `STAT`（差額）比看總數可靠。`TRUNC` 已與 MISSING 分離，便於看「實際差多少」。

**自測（golden 對 golden）**：`--frames-json <同一份 frames.json> --golden <同一份> --flow phase1`
→ `equal=18398 missing=0 extra=0`。

### 1.2 `crashdump.py`

- MDMP 標頭 + stream directory（12B 項）→ stream 3=ThreadList（48B/項）、4=ModuleList（108B/項）、
  5=MemoryList（16B/項；亦支援 9=Memory64List）、6=ExceptionStream、7=SystemInfo。
- ExceptionStream：`code/address/nparams/ExceptionInformation[]`；`0xC0000005` 時
  `params[0]`=讀/寫/執行（0/1/8），`params[1]`=fault addr。
- CONTEXT：716B=x86（`edi 0x9c, esi 0xa0, ebx 0xa4, edx 0xa8, ecx 0xac, eax 0xb0, ebp 0xb4,
  eip 0xb8, eflags 0xc0, esp 0xc4`）；≥1232B=amd64（另一套偏移）。
- 堆疊：以 `ExceptionStream.context` 的 esp 在 MemoryList 找覆蓋的記憶體範圍，讀 128 dword，
  值落在任何 module `[base, base+size)` 內即列為 `RET` 候選（module+offset）。
- 反組譯（`--exe`）：自寫 PE 解析（sections/RVA→file offset），capstone x86-32/64，
  從 `eip-0x80` 線性掃，取 crash 前 ≤32 條與後 ≤32 條，crash 那一條標 `>>`。
  線性掃自 `eip-0x80` 起算可能錯位，輸出已註明。
- `--docs`（預設 `<repo>/docs`）：走訪 `.md/.txt/.json/.log/.py`，比對 `460cb3` / `0x460cb3` /
  `46 0c b3`（不分大小寫），列出 `file:line: 文字`。

### 1.3 `incident.sh`

`scripts/incident.sh <t0> <t1> [outdir]`（預設 outdir `run/incident-<t0 去符號>/`，已加進
`.gitignore`；`run/` 本身是 git 追蹤的 pid 目錄）。
1. `log-window.txt`：同時吃 `[tag] YYYY-MM-DDTHH:MM:SS(.mmm)` 與 `[tag] … YYYY/MM/DD HH:MM:SS(…)`
   兩種時間格式，逐行篩窗。
2. `frames.tsv` / `session-diff.{txt,json}`：呼叫 `session_diff.py`（golden 不在 worktree 時
   自動退回 `../tx2-go-re/capture/...`）。
3. `frames-stats.txt`：op×len 直方圖、len 直方圖、`9c.ack` 計數器序號缺口、
   `b8.c0` 上傳數 vs 後面緊鄰 15B ack 的配對數（`missing_ack`）。
4. `crash-*.dmp`：複本 `/tmp` 最新一顆（`INCIDENT_DMP_GLOB` 可改）；有 `TW2_EXE`
   （預設 `/tmp/tw2-vm.exe`）就跑 `crashdump.py` 存 `crashdump.txt`。
5. `env.txt`：git HEAD/branch/describe/dirty 數、`conf-*/` 非 log 檔 md5、`bin/*` md5
   （worktree 無 `bin/` 時讀 `../tx2-go-re/bin`）、tw2 exe md5、log md5/行數、uname/python/capstone。
6. `manifest.txt`：窗、git、verdict 四行摘要 + 每檔大小/sha256。

---

## 2. 數據（實跑收據）

環境：235 `/home/vincent/rea-work/tx2-go-re-wt-tools`，branch `tools/observability`，base `ac6633c`。

### 2.1 RUN 1 — golden 對 golden（0 diff）

```
$ python3 tools/frame_audit/session_diff.py \
    --frames-json capture/golden-session-1222/analysis/frames.json \
    --golden      capture/golden-session-1222/analysis/frames.json --flow phase1 --show 3
SRC       frames=18398 up=7479 down=10919 skipped_blocks=0
GOLDEN    frames=18398 flow=phase1
ALIGN     equal=18398 missing=0 (of which golden-tail=0) extra=0 ooo=0 len_diff=0
ACK_RULE  golden(up b8.c0 48 -> down 9c.ack 15)=1 ok=1 miss=0 | go b8.c0=1 go ack=7476
（各 section 全空；耗時 1.9s）
```

### 2.2 RUN 2 — Go log 窗 22:53:37–22:54:08 對 golden phase1

```
$ python3 tools/frame_audit/session_diff.py --log run/cluster-manual-w3.log \
    --since 2026-12-25T22:53:37 --until 2026-12-25T22:54:08 --flow phase1 --show 14
SRC       frames=1085 up=222 down=863 skipped_blocks=0
GOLDEN    frames=18398 flow=phase1
ALIGN     equal=875 missing=17523 (of which golden-tail=16696) extra=210 ooo=0 len_diff=0
ACK_RULE  golden(up b8.c0 48 -> down 9c.ack 15)=1 ok=0 miss=1 | go b8.c0=99 go ack=118

TRUNC   golden tail beyond the log window: 16696 frames (t=384.616..862.715) — not a defect
MISS  up   b8.c0    48B x1    golden_t=341.849..341.849
MISS  down 9c.ack   15B x369  golden_t=341.849..384.526
MISS  up   b8.08    19B x2    golden_t=341.79..361.536
EXTRA up   b8.c0    48B x99   go_t=2026-12-25T22:53:37.717..22:53:45.217
EXTRA down 9c.ack   15B x12   go_t=2026-12-25T22:53:37.656..22:53:45.153
...
ACK   golden_pairs=1 ok=0 miss=1
ACK   MISS golden_t=341.849 go_t=-  (up b8.c0 48 without 15B ack)
STAT  down 9c.ack   15B golden=7476  go=118   delta=-7358
STAT  up   b8.c0    48B golden=1     go=99    delta=+98
STAT  down 9c.33    44B golden=2561  go=204   delta=-2357
```
- 缺失 15B ack 的定位與 `pk-7cc4bbfe` 一致：log `22:53:37.717` 的 `up b8.c0 48B`
  （= golden `341.849`）後面沒有 `down 9c.ack 15B`，golden 該處有（`341.849`）。
- `missing=17523` 中 `16696` 是 golden 尾巴超出窗（TRUNC），實際窗內 `827`；`extra=210`。
- 另一可見差異：Go 每秒重傳一次 48B `b8.c0`（窗內 99 顆）→ `EXTRA up b8.c0 x99`、
  `delta=+98`；golden phase1 只有 1 顆。

完整輸出：`run/session-diff-smoke.txt`（RUN 1/2/2b/3 共 173 行）。

### 2.3 RUN 3 — pcap 模式（順帶驗證）

```
$ python3 tools/frame_audit/session_diff.py --pcap /tmp/bp_32200.pcap \
    --since 2026-12-25T14:48:52 --until 2026-12-25T14:49:10 --flow phase1 --show 6
SRC       frames=716 up=0 down=716 skipped_blocks=0
ALIGN     equal=655 missing=17743 (of which golden-tail=16766) extra=61 ooo=0 len_diff=0
```
（server 端 sport 32201→client 33688，全為 down；`--server-ports` 預設 `32200-32210,32601`。）

### 2.4 `crashdump.py` 實跑

```
$ python3 tools/frame_audit/crashdump.py /tmp/crash-20261225-2254.dmp --exe /tmp/tw2-vm.exe
DMP     /tmp/crash-20261225-2254.dmp size=100310 streams=[3, 4, 5, 6, 7, 15] modules=117 threads=37
EXC     code=0xc0000005 ACCESS_VIOLATION eip=0x460cb3 fault=0x114 (read) nparams=2 params=0x0 0x114 tid=0x3ebc
MODULE  C:\tx2\game\tw2.exe +0x60cb3
REG     edi=0x448f4543 esi=0x20673540 ebx=0x3d2c0801 edx=0x20673680 ecx=0x20673540 eax=0x10c ebp=0x19f6c8 eip=0x460cb3 eflags=0x10206 esp=0x19f618
CTX     size=716 rva=0x5e8c (x86)
STACK   esp=0x19f618 bytes=512
RET     candidates=14 ... +0x04c 0x009f3948 tw2.exe+0x5f3948 / +0x058 0x0047959e tw2.exe+0x7959e / ...
DISASM  >> 00460cb3  mov      edi, dword ptr [eax + 8]      # eax=0x10c → 讀 [0x114] → fault=0x114
DISASM     00460cb6  mov      eax, dword ptr [eax + 4]
KNOWN   addr=0x460cb3 hits=7 in docs
KNOWN   docs/fix-log-20261222-d13-d14.md:5:  ### D13 — 0x460CB3 崩潰（已部署，已被 D14 補強）
KNOWN   docs/fix-log-20261222-d13-d14.md:31: - 0x460CB3 = `vector<int>::insert`（235 /tmp/dec_460cb3.c）。
KNOWN   docs/fix-log-20261224-dual-gate-crash.md:7: 協議失步 → 0x460CB3（vector realloc UAF）。
```
驗收值全部吻合：`code=0xc0000005 eip=0x460cb3 fault=0x114 eax=0x10c`。
且 `mov edi,[eax+8]` + `eax=0x10c` 正好解釋 fault=0x114（0x10c+8），與
`docs/fix-log-20261222-d13-d14.md:48`（b8 pump 在 loading 期重發 48B C0 → onAccountLogin →
vector realloc UAF）同源。

### 2.5 `incident.sh` 實跑

```
$ bash scripts/incident.sh 2026-12-25T22:53:37 2026-12-25T22:54:08
[incident] repo=/home/vincent/rea-work/tx2-go-re-wt-tools
[incident] window=2026-12-25T22:53:37 .. 2026-12-25T22:54:08  out=…/run/incident-2026-12-25T225337
[incident] log=/home/vincent/rea-work/tx2-go-re/run/cluster-manual-w3.log
log-window: 5197/53554 lines in [2026-12-25T22:53:37, 2026-12-25T22:54:08] -> …/log-window.txt
（log 在 22:53–22:54 之後仍被 GLM 的 cluster 追加，總行數會長；窗內 5197 行是穩定值）
SRC  frames=1085 up=222 down=863 skipped_blocks=0
frames-stats: 1085 frames -> …/frames-stats.txt
[incident] crash dump: /tmp/crash-20261225-2254.dmp -> …/crash-20261225-2254.dmp
DMP  … size=100310 … threads=37
EXC  code=0xc0000005 ACCESS_VIOLATION eip=0x460cb3 fault=0x114 (read) ...
```
產物（`manifest.txt` 內含大小與 sha256）：
`crash-20261225-2254.dmp` / `crashdump.txt` / `env.txt` / `frames-stats.txt` /
`frames.tsv` / `log-window.txt` / `session-diff.json` / `session-diff.txt`。

`frames-stats.txt` 關鍵三行（窗內，1085 幀 / 36939B）：
```
ACK   n=118 first=1 last=67 gaps=5 [(2, 4), (59, 61), (86, 32), (34, 36), (42, 44)]
C0    uploads=99 followed_by_15B_ack=0 missing_ack=99
OP    down 9c.0c 21B x223 / 9c.33 44B x204 / 9c.ack 15B x118 / up b8.c0 48B x99
```
- `C0`：99 顆 `up b8.c0 48B` **沒有任何一顆** 緊跟 15B ack（`missing_ack=99`），與
  `ACK_RULE miss=1`（golden 唯一那顆）同向。
- `ACK` 的 seq 計數器有 5 處跳號（含 86→32 型非單調跳動，未深究成因）。

`env.txt`：`HEAD=ac6633ce2d90…`、`branch=tools/observability`、`dirty_files=4`（= 本分支新檔）、
`conf-*` 13 檔 md5（`conf-s1/cluster-s1.ini`、`conf-test/cluster*.ini`、`conf-test/data/ports*.xml`）、
`bin/` 34 檔 md5（含 `tw2gate` 8a638d01…、`tw2gate.d16.bak` 014463fe… 與各 `.bak`）、
`exe 76b31ae4100e1ed28d165c9b7cbdaa27 /tmp/tw2-vm.exe`、log md5 + 行數。

---

## 3. 用法速查

```bash
# 幀序列 diff（log 窗）
python3 tools/frame_audit/session_diff.py --log run/cluster-manual-w3.log \
    --since 2026-12-25T22:53:37 --until 2026-12-25T22:54:08 --flow phase1
#   --json 機器可讀 / --frames-out f.tsv 出幀清單 / --show N 每節列數 / --cap N 截 golden
# pcap 輸入（窗用 UTC）
python3 tools/frame_audit/session_diff.py --pcap /tmp/x.pcap --since … --until … --server-ports 32200-32210
# golden 自測
python3 tools/frame_audit/session_diff.py --frames-json capture/golden-session-1222/analysis/frames.json \
    --golden capture/golden-session-1222/analysis/frames.json --flow phase1

# minidump
python3 tools/frame_audit/crashdump.py /tmp/crash-XXXX.dmp --exe /tmp/tw2-vm.exe --json

# 事故包
scripts/incident.sh 2026-12-25T22:53:37 2026-12-25T22:54:08
```

## 4. 未解風險

1. **對齊漂移**：Go 與 golden 的送幀節律不同（Go 每秒重傳 `b8.c0`）→ 全域對齊在第一次分流後
   `MISSING/EXTRA` 數量會含噪音；定位單一缺陷請用 `ACK_RULE` / `STAT`。
2. **15B 9c 幀的分類是特例**（`9c.ack`）：若日後有真的 15B `9c` 業務幀，符號會被合併；JSON
   保留 `op_byte` 可回查。
3. **pcap 方向靠埠範圍**：`--server-ports` 預設 `32200-32210,32601`，其他埠需自行指定。
4. **capstone 反組譯線性掃**自 `eip-0x80` 起算，資料夾雜時前段可能錯位（crash 那條由
   `eip` 起即準）；只裝在 235（5.0.7），缺 capstone 時 `DISASM` 會印 skipped 而非失敗。
5. **`capture/golden-*` 未入 git**：worktree 內需靠 `../tx2-go-re/capture/...` 回退路徑；
   若主樹被移走，golden 對照會退化成「golden 空集合」並在 stderr 警告。
6. `incident.sh` 預設把包寫到 `run/incident-*`（已 ignore）；`env.txt` 的 `dirty_files` 會含
   worktree 未追蹤的工具檔本身。

## 5. 2026-12-25 補記：session_diff 支援 framelog（B）

`tools/frame_audit/session_diff.py` 新增 `--log-fmt auto|gate|framelog`（預設 `auto`）。
`auto` 掃到任何含 ` INFO framelog ` 的行即用 framelog，否則 gate。

**framelog 行型**（`TW2_FRAMELOG=1` 產物，例如 `run/framelog-c0ack.log`）：

```
2026-12-25T23:35:27.293 INFO framelog sid=50132 n=8 op=0xc0(token) key=64d367cd seq=2 src=replay 收 BaseApp 包 127.0.0.1:50132 len=48
2026-12-25T23:35:27.293 INFO framelog sid=50132 n=8 op=0xc0(token) key=64d367cd seq=2 src=replay 收包原文 (48B)
2026-12-25T23:35:27.293 INFO framelog     b8 01 cd 67 …
```

抽取規則：只看 `收包原文 (NB)` / `发 <label> (NB)` 觸發行（標題行 `收 … len=NB`、
`发 … NB → peer` 不算，避免重複計數），後續 `INFO framelog` hex 行（≤16B/行，可多行）
集滿 NB bytes；缺行/長度不符計入 `skipped_blocks`。

**時間戳**：framelog 與 gate 日誌都是 naive 本地牆鐘（+08）。`--since/--until` 以同一
牆鐘書寫即可：`parse_epoch` 對 naive 字串一律當 UTC，日誌端的 `ts` 與窗的兩端偏移相同，
比較自洽（與既有 gate 行為一致，未改）。golden `frames.json` 的 `t` 是相對秒，不套時間窗；
`--pcap` 的窗是 pcap epoch（UTC），維持用 UTC 書寫。

用法：

```bash
python3 tools/frame_audit/session_diff.py --log run/framelog-c0ack.log --flow phase1
python3 tools/frame_audit/session_diff.py --log run/framelog-c0ack.log --log-fmt framelog --flow phase1
```

驗證（2026-12-25，run/framelog-c0ack.log，phase1 golden）：

```
# session_diff  src=log=run/framelog-c0ack.log fmt=framelog
SRC       frames=4667 up=980 down=3687 skipped_blocks=0
GOLDEN    frames=18398 flow=phase1
ALIGN     equal=907 missing=17489 (of which golden-tail=8168) extra=3758 ooo=0 len_diff=2
ACK_RULE  golden(up b8.c0 48 -> down 9c.ack 15)=1 ok=1 miss=0 | go b8.c0=3 go ack=956
```

`log fmt=framelog` 自動偵測成功、`skipped_blocks=0`；9c01 非 ack 幀已正確顯示為
`9c.0c` / `9c.0a` 等（`STAT down 9c.0c 21B go=669`），只有真 ack 計為 `9c.ack 15B`。
