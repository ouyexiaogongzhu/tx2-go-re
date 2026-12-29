# Lane 57 viewport-0x21-builders：Go 0x09 spaceViewport builder（corpus 優先，0x21 無幀唔落地）

CF gate: viewport-0x21-builders count=1 opposing=false（pk-ed1322d3）
base: proto/integrate-next-r3 `c0722e4f2612c1c845723c7dfc643eafd32e6bc5`（worktree `tx2-go-re-wt-vp21`）
台帳：pk-ed1322d3（55 report）＋pk-d13a517f（㊿ 偽 C）＋pk-dbaf4eac（0x09 欄序定讞）＋pk-f75c33e5（D7 落地實證）＋pk-9aade2be（入口 bundle／[00][09]+13B 形）
契約：⑮（客端證據＝tw2.exe func_48dbe0）｜⑯ 翻譯責任：世界入口 coherent bundle 歸 dial2/Gate server lane，本線只交付 builder、唔接線

## 1. 根因（55 report 差異收口）

- 55 切片定讞：客端世界入口 7 handler，4/7 Go 一致（0x07/0x08/0x0A/0x33），**0x09 viewport、0x21 downlink 兩個 builder Go 缺**——世界入口 viewport 幀 Go 現行產唔出，係 viewport 缺席根因候選（pk-ed1322d3）。
- 0x09 客端契約（tw2.exe `func_48dbe0`，idx09）：handler 讀 12B `[u32 a][u32 b=entityID][u32 c]`；`b==0`→viewport remove（refcount--）、`b!=0`→add/update；第 13 byte 係 viewport key，handler 寫 `[esi+0x2a74]`，`enterAoI 0x48ddd0` 用佢做 viewport key（pk-dbaf4eac 欄序定讞：`[spaceID][playerEID][vehicleID][viewport]`，13B）。
- 0x21 客端契約（`FUN_00491c70`）：5B `[u32 eid][i8 angle]`，客端自行合成 3×f32=-13000.0f 哨兵轉發 vtable+0x24（55 report §2；detailed-position 家族佔位，等 0x33 補實座標）。

## 2. corpus 掃描（真幀清單，逐 op 有／無）

掃描器分類 9c01/9801/a4ff/rawIE 四種下行 envelope，逐 payload 解 op（腳本流程記錄於本節，唔落 repo）：

| corpus | 規模 | 0x09 down | 0x21 down |
|---|---|---|---|
| golden（`capture/golden/session-v-*.json`，39 session） | s2c 1,813 幀 | **0** | **0** |
| movecap（`tx2/captures/orig-play-20261230/movecap.pcap`） | down 9,238 包 | **0** | **0** |
| orig-play（同目錄 `loopcap.pcap`＋`loopcap2.pcap`） | down 5,517＋40,808 包 | **0** | **0** |

- 三分 corpus 逐 op 分布健康（0x06/07/08 rawIE、0x0A/0C/0x33 ch9c01 等全部如常出現，op_dist_down 與 orig-digest-20261230 一致）→ 掃描器本身有效，0 唔係掃描盲區。
- 交叉印證：reverse_gate golden-1222 72,054 幀掃描 down id 集無 0x09；tw2e2e orig-mode 實測「tw2106serverc emits NO viewport frame（mercury ids ff/05/06/07/08/80/81/82）」（`src/cmd/tw2e2e/main.go:580-583`）；D11 亦因「ORIG 唔送」移除過 call site（`server_login.go:3171`）。**ORIG 三重實證唔送 0x09**；0x21-down 同樣三分 corpus 零幀。
- 0x09 嘅「真幀」證據鏈唔喺 ORIG corpus，而係 tw2 側合成實證：pk-f75c33e5（D7，commit `e659759`）13B 合成幀落地、真客戶端照收無副作用；pk-dbaf4eac 欄序定讞＋dial2 `test_world_bundle.py` 位元形釘線（space@1、eid@5）。
- CORRECTION（55 Blocker 預記）：⑯ corpus／dial2 canonical 係 **13B**（+1 viewport-key byte），客端 handler 偽 C 只見 12B 讀——第 13 byte 由 dispatcher ctor（payload_ptr 0x8b10f0）解出、偽 C 不可見，pk-dbaf4eac 以 cmp `[args+4],[esi+0xdc]`＋`[esi+0x2a74]` 寫點直證其位置＝body[12]（尾 byte），唔係 body[0] 前綴。55 report「推定 body[0] 前綴」按此修正。

## 3. 修法（最小 diff，照 corpus／契約）

- **`src/internal/protocol/builders_a.go`**：新增 `BuildSpaceViewport(spaceID, playerEID, vehicleID uint32, viewport uint8, a5, a6 uint64)`——13B body `[u32 spaceID][u32 playerEID][u32 vehicleID][u8 viewport]`，`BuildClientInterfaceFixed` 包裝（a5=0 → `[00][09]+13B` 15B，pk-9aade2be 記錄形）；msgID 走 `ciID("space_viewport", 0x09)`。D7 落地版用 mercFrame（多 BE16 長度欄）——envelope 兩形係 A/B 開放題，body 13B 先係 byte-exact 交付物（註釋已記）。
- **唔接線（無觸發不發明）**：ORIG 無發送點（§2 三重實證），dial2 `bridge.py:841` 觸發順序（0x07 之後、0x0A storm 之前）只記提案，Go server 零 call site。reverse_gate 只審「常規路徑有引用」嘅 builder，本 builder 無引用→唔入 msgID 聯集審計；registry/decompCited 已預先入冊，日後接線唔會撞閘。
- **`methodids.go`**：0x09 downlink entry op 記錄（ORIG 唔送、builder unwired、knob 名）。
- **`reverse_gate_test.go`**：`builderRegistry` 加 `BuildSpaceViewport`；`decompCitedIDs` 加 `0x09` 條（附客端 decomp 0x48dbe0＋pk-dbaf4eac/f75c33e5 憑據鏈）。
- **0x21 downlink：唔落地**。三分 corpus 零真幀，5B 形只有客端 handler 側契約（偽 C），無任何真幀定 byte-exact 目標——照任務合約只記提案：`BuildEntityPositionPlaceholder(eid uint32, angle int8)` 形 `[u32 eid][i8 angle]` 5B、客端自合成 -13000.0f 哨兵；日後有真幀或 decomp 發送點先落地（唔硬編）。
- 新測試 `src/internal/protocol/builders_vp21_test.go`：byte-exact（`0009`+`01000000`+`1a000000`+`00000000`+`00`＝dial2 world-bundle 同值位元形）＋非零 viewport-key 路徑。

## 4. 數據（四閘）

| 閘 | 指令 | exit | 結果 |
|---|---|---|---|
| go test src | `cd src && GOWORK=off go test ./...` | 0 | 全 ok |
| go test probe | `cd tools/probe && GOWORK=off go test ./...` | 0 | ok |
| schema-check | `python3 tools/probe/orig_prober.py schema-check` | 0 | `schemas=30 roundtrip_ok=20 failed=0 not_run=10`，`GATE: failed=0 — pass`；tracked log `git checkout --` 還原。`msg_0009_space_viewport_info roundtrip=NOT_RUN (no sample)`——與 corpus 零幀一致 |
| 重放 movecap | `go test -run TestMovecapReplayOpRecognition`（預設 frames.tsv） | PASS | lines=8399 parsed=8399 badEnvelope=0；opaque 8334＋bdDispatch 36＋unknownSub 1＋short 0＋ieDispatch 27＋unknown 1＝recognized 8397——**逐 bucket＝int3 交付值，零退化** |
| 重放 golden | 同 harness＋`golden-b801-up.tsv` | PASS | lines=28928 parsed=28928 badEnvelope=0；opaque 28688＋bd 0＋ie 238＋unknown 2＝recognized 28926——**零退化** |

byte-exact：`TestBuildSpaceViewportByteExact`／`TestBuildSpaceViewportNonZeroViewportKey` PASS（protocol 包全 test 亦 0）。

## 5. NOT_RUN／限制

- 0x09 envelope 兩形（`[00][09]+13B` vs D7 mercFrame `[00][09][00 0D]+13B`）未有 live A/B 定讞——本線唔掂 VM（51 live A/B 佔用中），留 server lane。
- 0x21 downlink builder：無 corpus 幀，未落地（提案記 §3）。
- 0x09 第 13 byte 嘅「客端 ctor 讀」偽 C 不可見部分仍係一級推定（pk-dbaf4eac cmp/寫點直證＋dial2 實測支撐，非逐 byte 偽 C 重放）。
- protocol.json 零掂、CF/MCP 零寫、無 push。

## 6. Blocker

無。時間解剖：corpus 掃描＋定讞 ~15 分、實做＋四閘 ~12 分（壓縮 30→27 達標；pk-dbaf4eac/pk-f75c33e5 現成定讞免重驗）。
