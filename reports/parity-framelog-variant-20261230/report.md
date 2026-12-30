# Lane 66 parity-framelog-variant：parity_gate.py framelog 變體閘（閘矩陣最後一格）

日期：2026-12-30｜worktree：~/rea-work/tx2-go-re-wt-r4（branch proto/integrate-next-r4）｜零代碼改動
CF gate: parity-framelog-variant count=1 opposing=false（pk-8d317c2b：r4 三閘全綠—唯變體閘未跑）

## 1. 閘依賴定位

- 閘本體：`tools/parity_gate.py`（strict per-run parity gate，extras=0）
  - golden set：`protocol.json` `families.downlink`（145 個 golden-derived family）— `tools/parity_gate.py:17`
  - 解析器：`tools/family_parity.py` `find_log`／`parse_down`（R2 v1.1 keying，block 解析循 `session_diff.py` 慣例）
  - keying 單一來源：`tools/golden_census.py` `down_group`（0x9C01/0x9801 通道族帶長度，其餘 `p[:2].hex()`）
  - framelog 查找：本 worktree `run/` → 回退主 checkout `/home/vincent/rea-work/tx2-go-re/run/`（唯讀，`tools/family_parity.py:36-42`）
- 輸入格式：`INFO framelog` 觸發行 `(NB)` + hex 行；TX 幀逐 block 組合後入 `down_group`

## 2. framelog 存貨（r3/r2）

| RUNID | 路徑（主 checkout run/，唯讀） | 大小 | sha256（前 16） | 狀態 |
|---|---|---|---|---|
| obs-b82a238-r1 | framelog-obs-b82a238-r1.log | 8,413,205B | 896e0329f0e4f4e1 | 跑 |
| obs-actcode-proof-r7b | framelog-obs-actcode-proof-r7b.log | 3,549,482B | d1c396d51d8bda02 | 跑 |
| obs-b82a238-r2 | framelog-obs-b82a238-r2.log | **0B** | e3b0c44298fc1c14 | **NOT_RUN**（依賴唔齊：空檔無 TX 幀，唔硬跑，契約證偽條款） |

## 3. 變體閘結果（exit code＋計數）

| run | 結果 | exit | extras | live families | tx frames | skipped |
|---|---|---|---|---|---|---|
| obs-b82a238-r1 | **FAIL** | 1 | 1（keys=`['b801']`） | 59 | 9,788 | 0 |
| obs-actcode-proof-r7b | **FAIL** | 1 | 1（keys=`['b801']`） | — | — | — |

命令：`python3 tools/parity_gate.py --run <RUNID>`；輸出 `PARITY GATE: FAIL run=<id> extras=1 keys=['b801']`

### b801 extras 解剖
- live 來源：gate 自身 synth 下行幀，framelog 觸發行 `dir=tx origin=synth mode=gate发 clientInterface(b801) 15B`；r1 內 **3 幀**，first-seen `2026-12-30T07:15:54.081`
- keying：`down_group` 對非 0x9C01/0x9801 幀取 `p[:2].hex()` → `b801`（0xB8 01 envelope）
- golden 缺口：`protocol.json` `families.downlink` 145 族**無** b801；`families.uplink` 有 31 個 `b801|len`（b801 係上行 clientInterface envelope）；`envelopes` 無 b8 條目。即 0xB8 下行（clientInterface/b8 通道下行向）從未被 golden capture 產生，屬真 live-only extra，唔係 keying 假陽性。

## 4. 與 make parity 對照

| 閘 | 工具 | 度量 | r4 記錄結果 |
|---|---|---|---|
| make parity（lane 65 已跑） | `tools/parity_diff.py` vs `docs/parity.json` | 3-way 符號 parity metric **0.8828**（2538/2875），ORIG 16585／Go 11395／zword 2875，HOT gaps 55 | PASS（pk-8d317c2b） |
| 變體閘（本 lane） | `tools/parity_gate.py` | per-run wire family extras（strict=0） | **FAIL** extras=1 |

- 兩閘度量唔同域（graph DB 符號 vs live wire family），**無邏輯矛盾**；`make parity` 綠唔涵蓋本閘。
- **差異升級**：r4-predeploy-deepcheck「八閘齊、部署就緒」結論未含本閘；本閘紅（gate synth b801 下行不在 golden downlink 族）。屬已知世界入口翻譯責任（claim `dial2-owns-bw-packet-repacking-20261122`）範圍內嘅 canon 缺口，非新 regression（r7b 舊 run 同樣 extras=b801，證係存量唔係新引入）。升級記錄在此，修法歸 protocol.json downlink 族補錄 lane，本 lane 零改動、唔掂 protocol.json。

## 5. NOT_RUN 清單

- `obs-b82a238-r2`：framelog 0 bytes（依賴唔齊）→ NOT_RUN，唔硬跑。
- 其餘 0 bytes 存貨（obs-a9de545-r5、obs-c205dd2、obs-c7a491e、obs-f216267-r1、obs-actcode-proof-r7）同因，未列跑項。

## 6. 零改動證明

- `git status --short` 僅既有 untracked：`capture/golden-session-1222/`、`run/parity-gate/`（閘產物保留唔刪）
- protocol.json 未掂；主 checkout 只唯讀；無 push、無部署。

## 台帳

- 支持證據：pk-8d317c2b（r4 三閘全綠）、pk-df6009c5
- 族：gate verification｜工作流：閘依賴定位→單閘跑→數據記錄
- 源碼：tools/parity_gate.py:17、tools/family_parity.py:36-42、tools/golden_census.py down_group/b8_inner
