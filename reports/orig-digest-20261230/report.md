# ORIG play capture digest（orig-play-20261230）

CF gate: orig-capture-digest count=0 opposing=false（無前例，屬新問題：首次真人 ORIG↔ORIG 實玩抓包逐 op 解碼）

## 0. 台帳／來源

| 項 | 值 |
|---|---|
| capture | `/home/vincent/rea-work/tx2/captures/orig-play-20261230/loopcap.pcap`（648,208 B，sha256 `9c55acf4…477700b0`）＋ `loopcap2.pcap`（6,303,413 B，sha256 `5b636ce8…3b4f8` 完整值見下） |
| 總 UDP 包 | 93,737（pk-2ed6f5d3 吻合）：uplink 35,322（client 63597/50304→server 32200/32201）＋ downlink 58,405 |
| 分析窗 | loopcap.pcap @03:09:51 起（socket 63597）；loopcap2.pcap 續至 03:56；relogin socket 50304 @03:54:53 |
| 方法 | 純 Python stdlib 逐包解析（pcap LE、linktype 228 raw IPv4 → UDP payload → 信封分類 → 逐 op 計數）；腳本 `parse_pcap.py`／`windows.py`／`entry_tables.py`（本目錄），pcap 全程唯讀 |
| 佐證 | pk-21af7a6d（decoder u16be 修復）；pk-357df1c6／pk-5c6adf0a（probe 庫 73 case）；schemas `tools/probe/schemas/*.ksy` |

loopcap2.pcap sha256 完整值：`5b636ce807d7c70879c6d189de77361a4e994db0bf0cbbe6e272ab39ba13b4f8`。

## 1. 信封家族與 op 分布

- uplink：`b801 [key u32 LE][msgID][…][seq u32 LE]`（10B=keepalive 3,265）；罕見握手 raw `a100`/`04`/`01`/`0401`。
- downlink：`9c01` 通道（純 ack 15B ×35,316；資料幀 22,548：`[9c01][key][msgID][…][seq][ack][flag=01]`）；raw `00IE [00][op][len u16be][body]` ×76；`9801` 控制 ×464；`a4ff` ×1。
- 完整表見 `op_dist_up.csv`／`op_dist_down.csv`。Top：

| down op | 次數 | bytes | 意義（cheatsheet/miniclient 對照） |
|---|---|---|---|
| ack(15B) | 35,316 | 529,740 | 通道純 ack |
| msg_33 | 18,675 | 821,700 | detailedPosition（44B，eid+pos+yaw） |
| msg_0c | 1,069 | 22,449 | enterAoI（u32 eid [+u8]，全數通過結構驗證） |
| msg_0a | 1,069 | 60,578 | createEntity（與 0c 嚴格 1:1 成對，共 1,069 對） |
| ctl9801(10B) | 464 | 4,640 | server keepalive（5s 週期） |
| msg_e5/e6 | 154/144 | — | 屬性/狀態（≥0xc0 props） |
| msg_9a/83/0f/da/d6/e7/c1… | 67–142 | — | chat/狀態/系統 |
| rawIE 08 | 10 | — | spaceData（rawIE 形） |
| rawIE 80 | 8 | — | loginStatus（見 §3 flag） |

| up op | 次數 | bytes | 意義 |
|---|---|---|---|
| keepalive 10B | 3,265 | 32,650 | b801 ping |
| msg_03 | 28,544 | 1,113,772 | 移動/狀態上報（39B，世界內 ~20/s） |
| msg_02 | 2,028 | 62,868 | 移動（31B） |
| msg_bd | 1,268 | 94,391 | 週期性完整狀態同步（77B） |
| msg_07 | 63 | 7,393 | enableEntities 群（479–487B） |
| msg_08 | 6 | 114 | enableEntities IE（19B，每次入口 reset 後 1 個） |
| msg_c2/c3 | — | — | 建角／選角（選角含 GBK 名＋seq） |

**解碼覆蓋率／fail 率**：op 級分類覆蓋 55,141/93,737（58.8%）業務包＋100% 心跳（ping 3,265＋ack 35,316，共 41.2%）。欄位級 schema 驗證 20,830 例通過（rawIE 06×6、08×10、07×5 全過；ch 33×18,675、0c×1,069、0a×1,069 全過）；**1 例不符**＝ch `0x34`（body 36B ≠ 0x33 的 28B——與 Lane ⑥ BuildForcedPosition 36B spec 脗合，非解碼錯誤，見 §4）。rawIE 信封 len 欄位 75/76 過，1 例 `00ff`（baseKey reply）本無 len 欄（schema 不同，非 fail）。**逐 op 解碼 fail 率 ≈ 0.005%（1/20,831）**，遠低於 20% 證偽線——ORIG 真包與 probe schemas 無衝突。

## 2. 時間軸里程碑（2026-12-30，本機時間）

| 時刻 | 里程碑 | wire 證據 |
|---|---|---|
| 03:09:51 | capture 起，socket 63597 已在線（key d43d9423） | b801 keepalive 流 |
| 03:13:19.588 | 建角 | rawIE 80 flag=2＋GBK「角色创建成功」 |
| 03:13:20.589 | **第一次入世界**（space 0x1） | reset→06→08×2→07(617B)→80 flag=6 |
| 03:29:30.242 | 獲得物品 | chat 9a「你获得了蜂针」 |
| 03:36:03.688 | 傳送 → space 0x2 | up 81(48B，含座標)→9a 警語→ctl9801_39B（新座標）→0f×2→reset→06→07(650B)→80 flag6 |
| 03:38:38.592 | 學技能（一） | chat 99「你学会了新技能「炎凤真言」（技能 185）」 |
| 03:42:25.312 | 學技能（二） | chat 99「丹鹤真言」（技能 184） |
| 03:48:41.368 | 強制位移（gameplay） | up 82→**ch 0x34（36B，全捕獲唯一）**→0a×4 spawn |
| 03:52:05.366 | 死亡 | chat 9a「你死了，装备耐久度下降10%，灵力减少50%」 |
| 03:52:12.181 | 死亡復活回城 → space 0xe | ctl9801_39B→reset→06→07(650B)→80 flag6 |
| 03:52:30.812 | 傳送返回 space 0x1 起點 | ctl9801_39B（1584.0,1.0,-303.0）→reset→…→80 flag6 |
| 03:54:02.259 | logout | 63597 server keepalive 至此，客戶端靜默斷開 |
| 03:54:53.957 | relogin（新 socket 50304，新 key） | raw a100(163B)→a4ff→00ff→06→82×6 charlist→81→80 flag2 |
| 03:54:58.174–03:55:00.204 | **relogin 入世界**（space 0x1，選 TT01） | up c3→reset→06→08×2→07(814B)→80 flag6 |

無找到明確 milestone：拜師、購買（僅「獲得」）、幻化、銷毀——捕獲動作集中於移動/技能/物品/死亡，見 NOT_RUN。

## 3. 0x80 loginStatus flag 全錄（8 例）

`01000000`＋flag：**02 ×3**（03:13:19 建角、03:13:20 前列表、03:54:54 relogin 列表）＝回角色列表；**06 ×5**（03:13:21.133、03:36:04.7、03:52:12.2、03:52:31.8、03:55:00.204）＝放行入世界，與 5 次入口一一對應。無其他 flag 值。

## 4. Lane ⑥ 判決點：0x34／二級 0x08（優先項）

- **0x34 全捕獲僅 1 次**：t=03:48:41.368，`9c01…34`，body 36B＝`02000000 02000000 00000000 cdcc0843 33331341 00200444 00000000 00000000 db0fc9bf`（eid=2；含 f32 座標 0.0/136.8/9.2 與 -1.23）。**5 個入口窗（建角首入、傳送×3、relogin）內 0x34 = 0**（每窗逐一計數，見 `entry_tables.py` 輸出）。出現情境＝space 0x2 gameplay 中 up 82 之後 4ms＋0a spawn storm——戰鬥/受擊強制位移，非入口步驟。
- **二級 0x08（9c01 信封內 spaceData）downlink = 0 次**；`0x09` spaceViewportInfo downlink = 0 次。spaceData 只以 rawIE `0008` 出現（每入口 ×2：97B key=1＋26B key=0）。
- **0x80 flag 值**：僅 02/06（§3）。
- **判決：Lane ⑥ 預測成立——ORIG 部署在入世界路徑係 flag-off**（入口窗無 0x34、無二級 0x08）。「Go 死碼＝缺入口步驟」的 0x34 假設分支被 ORIG 實玩否證；Go 6 個 session tx 0x34/0x35 亦為 0，與 ORIG 入口窗一致，0x34 非停滯差異項。

## 5. World 入口窗 vs Go 停滯 session（6 個：45760/56812/59048/38540/56183/46995）

ORIG 入口骨幹（5 窗一致）：`up 08 enableEntities(19B) → 0005 reset(3B) → 0006 createBasePlayer(10B) → 0008 spaceData×2(97B+26B) → 0007 createCellPlayer(617/650/814B) → 0080 flag6 → 9c01/33(44B) → 9c01/ed(30B) → AoI storm：0a+0c 成對（每窗 ~214 對）＋33 持續流`。入口後 ±60s 內出現 props burst：`bb×53`（85–103B）、`bd`、`c7`、`c1`、e3–e7/f1/f2、8c/cc/cb 等（每窗具體計數見 entry_tables）。

Go（sess=46995 framelog 實錄）：`82 dup → 0005 → 0006(eid=9) → 0008×2(97B+26B) → 0007(625B) → 0080 flag6 → 9c01/33(44B) → 9c01/ed(30B) → 0c/0a storm`——**骨幹序與 ORIG 逐項相同**（gate_sessions_summary 行 344–348：rx=38/tx=43 → rx=143/tx=869，之後 5m13s disconnect）。

| 差異項 | ORIG | Go 6 session | 判讀 |
|---|---|---|---|
| 0007 大小 | 650B（同 space 0x1 傳送窗）／814B（relogin 老角色） | 625B | 差 25B（space 版）——屬性量差，非結構性缺 op |
| bb/bd/c7/c1 props burst | 入口窗內/後有（bb 全 53 例，入口後 60s 內 ≥6） | **全部 0** | 唯一成族缺失項；屬入口後屬性/容器流 |
| client 行為 | 入口後持續 up 03/02＋ack（20/s） | rx 凍在 143，停 ack，gate tx 空轉至 869 | client 端停讀——觸發點在已收的 0007/屬性流內容，非缺 op |
| 0x34/0x35 | 入口窗 0 | 0 | 一致（§4） |
| 0008 key 標籤 | key=1(97B)＋key=0(26B) | log 標 key=0 兩次（97B+26B） | 大小對齊；標籤疑問非位元組證據，不解碼不下結論 |

**結論（本 lane 範圍內）**：ORIG 入口骨幹序 Go 已逐項復刻；ORIG 與 Go 停滯窗唯一成族 wire 差異＝入口後 props 容器流（bb/bd/c7/c1 等）Go 完全未送。ORIG 無 0x34／二級 0x08 於入口窗——「ORIG flag-on」不成立。停滯根因進一步定位需在 0007/props 內容層對照（另行 lane）。

## 6. NOT_RUN（未跑項，如實列出）

- 拜師／購買／幻化／銷毀四個動作無獨立 milestone（捕獲中無對應 chat/status 文本命中；可能有相關 up c5(136B)/c0 op 未逐欄解碼）。
- msg_bb/bd/c7/c1/e3–f2 等 props op 未做欄位級解碼（只計數＋樣本 hex 留存 frames.tsv 生成路徑）。
- Go 停滯 session 0007 625B vs ORIG 650B 的逐屬性 diff 未做（需 ORIG 0007 欄位 schema，probe 庫 73 case 有基底但未逐項比對）。
- 0x34 36B 內 f32 欄位語義未定案（僅eid＋座標假設，標 inferred）。

## 7. 證據契約四欄

- **支持**：pk-2ed6f5d3（capture 路徑＋sha256＋93,737 包數核實）；pk-21af7a6d（u16be length-prefix 修復——本輪 rawIE/選角/0008 全數按 BE16 驗證通過）；pk-357df1c6／pk-5c6adf0a（probe 73 case schema——0c/0a/33 驗證全過）。
- **矛盾**：如實記錄——ch 0x34 36B 與 0x33 28B 驗證器不符（Lane ⑥ spec 吻合，列為正確 layout 而非 fail）；Go log 0008 key 標籤與 ORIG key=1 疑不一致（未解碼，無結論）。
- **證偽**：無前例（首次 ORIG↔ORIG 真人抓包逐 op 解碼）。預設證偽線 fail>20% 未觸發（實際 0.005%）；「ORIG 部署 flag-on」分支被 §4 實測否證。
- **壓縮**：60 分 → 40 分｜依據：`tools/probe/orig_prober.py:118`（CASES 表＋schemas 目錄直接引用）＋pk-21af7a6d 修復複用。

## 8. 產物

- `parse_pcap.py`／`windows.py`／`entry_tables.py`（本目錄；`python3 parse_pcap.py <outdir>` 重建 CSV/frames/events）
- `op_dist_up.csv`／`op_dist_down.csv`（op→次數→byte 總量→均值→首見時戳）
- 本 `report.md`；frames.tsv/events.tsv 為衍生大檔不 commit，可由腳本重生成

驗收：`python3 reports/orig-digest-20261230/parse_pcap.py /tmp/digest-check && wc -l /tmp/digest-check/op_dist_*.csv`（down 79 行＋up 27 行；stdout 總包數 up 35,322／down 58,405＝93,737）。
