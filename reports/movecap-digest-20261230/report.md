# movecap-digest — ORIG movecap.pcap 23,273 包 op 解碼（移動／召喚物／動作族）

- Branch: `proto/movecap-digest`（base `proto/orig-digest` 98498902，worktree `~/rea-work/tx2-go-re-wt-movecap`）
- 捕獲: `/home/vincent/rea-work/tx2/captures/orig-play-20261230/movecap.pcap`（唯讀，23,273 records，765.5s，linktype 228）
- 重跑: `python3 reports/movecap-digest-20261230/movecap_digest.py <outdir>`（exit 0；輸出 frames.tsv＋三張 CSV）
- 證據契約: 支持 pk-3292d2e6（23,273 包＋sha256 錨定，本輪實數 23,273 ✓）／pk-2ed6f5d3（首輪 pcap 解碼先例，envelope 語法直接複用）／pk-21af7a6d（u16be）＋lane ⑤ `reports/orig-digest-20261230/parse_pcap.py` 解碼器

## 0. Session 結構

| key（b801） | sock | 活動期（rel s） | 角色 |
|---|---|---|---|
| `de4ef84f` | 50304 | 0–35.9 | 殘餘 session（開錄時已在世界內，靜止為主） |
| `ae63d760` | 52545 | 149.4–765.5 | 主測 session：登入→揀 TT01→入世界→全部實驗 |

## 1. 時間軸里程碑（rel s，t0=首包）

| 時段 | 事件 | op 序 |
|---|---|---|
| 149.4–150.4 | 登入＋角色列表（T10/T11B/X1F?/阿斯顿发斯蒂芬/顶顶顶顶地方F^_\`/TT01） | a1→a4ff→`00ff` baseKey→up_08 enableEntities(19B)→`raw_82`×6→`raw_81`→`raw_80` flag2 |
| 154.6 | 選角 | up_c3 `[0005]["TT01"]`→`raw_05` reset→up_08 |
| 156.6–157.3 | 入世界 | `raw_06` eid4→`raw_07` createCellPlayer(spawn 1594.6,−0.4,−272.5)→`raw_08` spaceData×2→`raw_80` flag6→up_c5(677B 初始 props)→up_07 AoI subscribe ×90 eid＋bd 0x7e |
| 157.3–221.4 | **0x02 移動期**（64s） | up 0x02 only |
| 222.0–765.5 | **0x03 移動期**（544s） | up 0x03 only；兩期零交疊 |
| 300–382 | UI 動作指令（0x7a/7b/7c/7f）；380.9 `raw_34`→382.15 `raw_05`+`raw_0f`×2 場景切換（瞬移跳變 18,459 u/s）＋`raw_80` flag6＋props 重載（dn_bb/bd/8d＋up 0x7e） | |
| 435.5–480.8 | 動作 0x78/0x79 交替 ×6 → dn_0b 廣播 ×10（含 "TT01"） | |
| 496.1 | **召喚施法** | up 83 `[00000000 b9000004 000000]`×2（同 datagram 重複）→ dn_9a「技能冷却中（还需 5.0 秒）」 |
| 500.2 | 召喚成功 | dn_9a「#Y你召唤出了「中型凤凰」」＋dn 0a/0c 寵物 spawn＋up_07 subscribe 寵物 eid `0x00700002`（500.3） |
| 541.3–544.0 | AI 模式切換 | bd `88 02`→跟隨／`88 01`→防禦（各帶 dn_9a 文字） |
| 564.7–565.3、642.3–644.2 | 召回 | bd `89` ×13 →「已回到你身边」 |
| 645.5–648.8 | AI 模式再切換 | `88 01`×7＋`88 02`×5 |
| 689–724.6 | 攻擊＋擊殺 | dn 0a/0c 蜜蜂 AoI＋up_07 subscribe `f20c5000/f30c5000`；bd `8a ec0c5000` ×5→「開始攻擊蜜蜂」；dn_9a 擊中×12；724.6「你击败了蜜蜂」 |
| 752.4 | up_99 `[0007][00000000000005]` → dn_bb burst | |

## 2. 解碼覆蓋率

- **op 級分類 100%**：23,273/23,273（up_b801 8,399＋ping 74＋up_other 5＋ack 8,473＋dn_9c01 6,144＋rawIE 39＋ctl 138＋dn_other 1）。
- **uplink record 級拆包 8,396/8,399（99.96%）**：3 fail＝up_08 enableEntities（19B，body=`d3×8`+u32，非 len-prefixed 家族，與 loopcap 一致，非解碼錯誤）。
- **schema 驗證**：`tools/probe/schemas/` 只有 BW msg 0004–00ff＋`msg_b801_uplink.ksy`，**無 02/03/83/bd/99 條目**——envelope 層驗 `b8 01` prefix 8,399/8,399 過；dn_33 4,786/4,786 長度 44B 合 loopcap-validated layout；**欄位級 fail 率 0%**（無 schema 衝突案例）。解唔到嘅欄位全部標 UNKNOWN＋raw hex 樣本（見 CSV）。

## 3. 表 A：移動族（table_a_movement.csv）

| op | session | records | 期（rel s） | body | 速度聚類（u/s） |
|---|---|---|---|---|---|
| **0x02** | ae63d760 | 703 | **157.3–221.4** | 20B＝pos f32×3＋8B tail，**無 eid 前綴** | 0×631（駐立）、5×53、2×7 |
| **0x03** | ae63d760 | 7,328 | **222.0–765.5** | 28B＝eid u32＋pad u32＋pos f32×3＋8B tail | 0×~4,900、5×~1,570、2×~447、6×54 |
| **0x03** | de4ef84f | 362 | 0–34（殘餘 session） | 同上 | 0×358 |
| dn 0x33 | — | 4,786（全 44B） | — | eid＋pos f32×3＋dir u32×3 | server 廣播 |

- tail 8B（兩 op 同形）：`[yaw? u16][u16][u8][u8 0xef/0xff][u16 計數]`——**逐欄語義 UNKNOWN**（yaw 推斷未定案、計數位元組序未定案）；0x02 樣本 `0d52c744aaa8bcbeeb3988c30000003affef0000`、0x03 樣本 `01000000000000008770c744aaa8bcbe67c088c31b0000003bffeecb`。
- **0x02 結論**：ORIG uplink **確實送 0x02 movement**（703 records／687 datagrams），唔係「從不送」。0x02＝無 eid 前綴 20B body、0x03＝有 eid 前綴 28B body，兩者唔可互換。控制模式切換（鼠標→鍵盤）對應**一次性全量 op 家族切換**（t≈222，之後 544s 零 0x02）。
- **速度切換**：慢走（~2 u/s）與疾跑/跑步（~5–6 u/s）聚類在 0x02 期與 0x03 期**都出現**→速度切換不產生新 op（wire 不變）。

## 4. 表 B：召喚物族（table_b_summon.csv）

| 指令 | wire op／payload | 次數 | server 回應（dn_9a ≤1.2s） |
|---|---|---|---|
| 召喚施法 | up **0x83** len11 `00000000b9000004000000`（欄位 UNKNOWN；同 datagram 重複×2） | 1（496.1） | 「技能冷却中（还需 5.0 秒）」→4.0s 後「召唤出了中型凤凰」＋dn 0a/0c spawn＋up_07 subscribe 寵物 eid |
| 攻擊指定目標 | up bd `[u32 0][8a][eid u32 LE]`＝`000000008aec0c5000`（eid 0x00500cec 蜜蜂） | 5 | 「開始攻擊蜜蜂」 |
| 跟隨 | up bd `[u32 0][88][02]` | 7 | 「進入跟隨模式」 |
| 防禦 | up bd `[u32 0][88][01]` | 8 | 「進入防禦模式」 |
| 召回／靠近主人 | up bd `[u32 0][89]` | 13 | 「已回到你身边」 |
| 解散 | **NOT_RUN**（捕獲期無此指令、無對應文字） | 0 | — |
| 週期 keepalive | bd len16 `00000000830a80024b004b008671012e`（byte6/7 偶有變體 4b66/4b6c…） | 611 records | 無；語義 UNKNOWN |

## 5. 表 C：動作族（table_c_action.csv）

| 指令 | payload | 次數 | 回應 | 判定 |
|---|---|---|---|---|
| bd 0x78／0x79 | `00000000 78`／`79` | 3＋3（435.5–480.8 交替） | dn_0b 廣播 ×10（實體屬性流，含 "TT01"） | UNKNOWN（坐下/企起身 toggle 候選） |
| bd 0x7a/7b/7c/7e/7f | `[u32 0][cmd]` | 1/2/2/2/2（300–382；0x7e 另見於入世界 157.3＋382.5 場景重載） | dn_bd/dn_e5/dn_f1/dn_f2／dn_bb 屬性流 | UNKNOWN（表情候選；表情×10 預期與本家族 15 發相符但無法從 wire 證實個別名稱） |
| up 0x99 | `[0007][00000000000005]` | 2（11.9 殘餘 session、752.4） | dn_bb props burst | UNKNOWN（狀態查詢/面板候選） |
| 跳躍 | **無獨立 wire op** | 0 | 無 | NOT_FOUND：跳躍為 client-local 動作（推斷），ORIG 捕獲期無 jump uplink |

## 6. 證據契約（四欄）

- **支持**：pk-3292d2e6（包數 23,273 實測吻合）；pk-2ed6f5d3（envelope 語法沿用其解碼先例，dn_33 layout 4,786/4,786 合規）；pk-21af7a6d（u16be len 欄位解析沿用）；lane ⑤ `parse_pcap.py` 現成解碼器直接複用。
- **矛盾（如實記錄）**：lane ⑤「golden 凍結窗從不送 0x02」與本輪實測並存成立——凍結窗（特定時段）確無 0x02，但 ORIG 整體移動**有** 0x02（703 發，157–221s 鼠標期）。**Go 停滯 session 的 0x02 對照基準需重寫為：0x02＝無 eid 前綴 20B body（pos f32×3＋8B tail）的移動 op，與 0x03（28B）唔同格式、唔可互換。** 照記。
- **證偽（部分）**：「切換類產生新 op 家族」——**鍵盤↔鼠標切換成立**（02↔03 家族一次性全切，零交疊）；**慢走↔疾跑被否證**（~2 與 ~5–6 u/s 速度聚類在兩個 op 期都出現，速度切換無 wire op 差異，只係同 op 內參數變化）。照記。
- **壓縮**：45 分→30 分兌現（現成解碼器＋gbk 錨點文本定位，實際 ~35 分內含三輪取證迭代）。

## 7. NOT_RUN／未定案

1. 召喚物「解散」指令：捕獲期未執行（NOT_RUN）。
2. 表情 0x7a–0x7f 個別名稱對應：wire 無文字，需 client 字串表對照（UNKNOWN）。
3. 0x02/0x03 tail 8B 逐欄語義（yaw/旗標/計數）：位元組序未定案（UNKNOWN＋hex 樣本）。
4. up_99、bd len16 keepalive 語義（UNKNOWN）。
5. 跳躍：無 wire op 證實（client-local 為推斷）。
6. CF knowledge record：按指示由 manager 代提。

## 8. 驗收

```
ssh desktop 'python3 ~/rea-work/tx2-go-re-wt-movecap/reports/movecap-digest-20261230/movecap_digest.py /tmp/mv_acctest'
# EXIT=0；packets=23273 up_b801=8399 split_fail=3（=up_08 enableEntities 布局，非錯誤）
```
