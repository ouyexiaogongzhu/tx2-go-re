# Lane ⑧ props-stream-rca：ORIG 入口後 props burst（bb/bd/c7/c1）解碼＋「缺 props 流＝client 停 ack」判定

CF gate: props-stream-rca count=0 opposing=false（無前例，屬新問題）

## 0. 台帳／來源

| 項 | 值 |
|---|---|
| pcap | `/home/vincent/rea-work/tx2/captures/orig-play-20261230/loopcap{,2}.pcap`（93,737 包，pk-2ed6f5d3 sha256 錨定），全程唯讀 |
| 解碼基座 | `reports/orig-digest-20261230/parse_pcap.py`（現成 frames.tsv，pk-21af7a6d u16be 修復複用）＋本目錄 `props_decode.py`／`ccp7_decode.py` |
| 對照側 | Go 6 停滯 session framelog `reports/w2-20261230/framelog_sessions_45760_56183_46995.log`（lane ⑤ 實錄） |
| 源碼契約⑮ | ORIG 偽代碼 `~/rea-work/tx2-go-re/extract/decompiled/` ＋ tx2-go-re 源碼（本 worktree `src/`） |
| 郵票 | 208/208 props 幀 len 前綴 100% 驗證通過；50/53 bb 同形逐欄命中 |

**信封修正（本 lane 首項產出）**：ch9c01 資料幀實為
`[9c01][key u32LE][mid][len u16be][content][seq u32][ack u32][flag u8]`
（對照 Go 發送端 `src/internal/server/server_login.go:3709 chanMethodFrame` 逐欄一致）。
`parse_pcap.py` frames.tsv 的「body」含 2B len 前綴；本 lane 所有欄位解碼按 `content = body[2:]`，
208/208 幀 `lenBE16 == len(content)` 全過（fail=0）。lane ⑤ 報告的 85–103B「body」= content+2。

## 1. 四類 props op 欄位級解碼結果（ORIG 實玩，全量）

總數：bb 53／bd 60／c7 28／c1 67（`props_ops.csv` 本目錄，逐包欄位）。

### bb（Role res_insert 0xBB，53 例，content 67–85B）

與 Go `src/internal/protocol/build_stall.go:248 BuildResInsertBBBody` **同形，50/53 逐欄命中**：

```
[eid u32LE][kind u8][pres u8=1][nameLen u8][name GBK][itemID u16][type u8][stype u8]
[pr u32][rpr u32][wt u16][lv u8][mwrap u16][cwrap u16][other u32=0][str2len u8]
[page u8][pos u8][pad 30B 全 0]        # 固定 63B + nameLen
```

| 樣本 (t 相對錨) | eid | kind | name | itemID | page/pos |
|---|---|---|---|---|---|
| 錨1 +0.0s | 2 | 0 背包格 | 木弓 | 1104 | 0/1 |
| 錨1 +0.0s | 2 | 0 | 短弓 | 1103 | 0/2 |
| 錨1 +0.0s | 2 | 2 裝備位 | 木弓 | 1104 | 0/5 |
| 錨4(relogin) | 3 | 2 | 桃木劍 | 1060 | 0/2 |

- kind=0 背包格／kind=2 裝備位——與 Go equip-state-0x99 golden 校準一致。
- **3 例 85B 變體（lenOK=False）**：`str2len=16`，str2 內含 pickle blob
  `10 8002 7d 7100 28 55 04 "cdur" 4b 63 75 2e`（PROTO2 EMPTY_DICT + "cdur" 鍵）＝
  帶耐久/狀態 props 的物品卡（itemID 260）。Go builder str2 恆空串（單 `00`）→ 此變體 Go 缺。

### bd（prop 61，60 例，content 5–42B）——多形

| lead | c_len | 例數 | 形 |
|---|---|---|---|
| 0x06 | 14 | 13 | 耐久形 `[eid][06][slot][mdur u16][mdur u16][rpr u32]`＝Go `sendExchangeItemRows` 已有之形 |
| 0x1d | 37–42 | 13 | 大 blob（32–34B 載荷，未逐欄） |
| 0x2a | 15 | 6 | `[eid][2a][?]` |
| 0x2b/2b+u8 | 5–6 | 6 | 小旗標 |
| 0x07/0x20/0x6c | 9 | 10 | `[eid][lead][…]` |
| 0x21/0x2d/0x5a/0x5b | 5 | 13 | `[eid][單字節]` |

Go 只實現 0x06 耐久形（1 種／13+ 形例）；其餘 47 例形 Go 無對應。ORIG `BuildItemDurUpdate`
@0x7ebc20（見 §3）僅覆蓋 0x06 形——多形屬 prop 61 的多個子分支。

### c7（prop 7 = 攻擊範圍 f32，28 例，content 8B 全一致）

`[eid u32][f32]`——與 Go `sendOwnAttrRows` mk(0xc7, f32) 同形。
ORIG live 值：錨0 空手窗 f32=0.0（×24），後段 3.0（近戰）；Go 送 3.0/30.0（itemdata Rng）。
形同；值差（ORIG 空手=0.0 vs Go 預設 3.0）為次要。

### c1（prop 1，67 例，content 5B 全一致）

`[eid u32][u8 flag]`；flag ∈ {2:22, 8:16, 10:7, 0x46:9, 7:6, 3:4, 6:3}；
eid>0xffff 佔 59/67 ＝ 主要發給 AoI 內其他實體（怪物/NPC），非 self-only。
語義未定案（NOT_RUN）。**Go 無任何 c1 實現**（源碼 grep 0xc1 僅 GBK 字串誤命中）。

## 2. 觸發時序（對 5 個入口錨，+120s 窗）

| 錨（reset@） | 窗內 bb | bd | c7 | c1 | 首發時刻／前驅 up op |
|---|---|---|---|---|---|
| 0 建角首入（空背包） | **0** | 5 | 4 | 1 | c7 +3.3s（前驅 up 02）；bd +39.0s |
| 1 傳送 space2 | 4 | 5 | 3 | 1 | bb/bd/c7 **+0.0s，前驅 up 08 enableEntities**；c1 +1.6s |
| 2 復活回城 s14 | 2 | 9 | 2 | 4 | 同上 +0.0s／up 08 |
| 3 傳回 space1 | 1 | 6 | 1 | 3 | 同上 +0.0s／up 08 |
| 4 relogin | 1 | 3 | 5 | 0 | +2.3s／up c5 |

關鍵事實：
- **bb burst 係入口窗標準輸出**（4/4 個有背包錨 +0.0s 即發，跟隨客戶端 up 08）；
  錨0 空背包 bb=0 —— 與 §3 flushInventoryPend 偽代碼「空 slice 跳過迴圈」完全吻合。
- c7/bd/c1 連空背包新角都有（c7 5/5 錨、bd 5/5、c1 4/5）＝入口屬性行另有觸發器。
- Go 6 停滯 session 同窗：bb/bd/c7/c1 **全部 0**（lane ⑤；本 lane 於
  `reports/w2-20261230/framelog_sessions_*.log` 複核無 op≥0xc0 method 幀）。

## 3. ORIG 偽代碼側：builder 與觸發條件（契約⑮，extract/decompiled/）

| 偽代碼檔 | 位址 | 結論 |
|---|---|---|
| `protocol--BuildResInsert.c` | 0x7eca20 | 尾調 `BuildEntityClientMethod(0xffffffbb, eid, body)`＝wire 0xBB；pad 迴圈 `g_1725b70`=30 |
| `protocol--BuildResInsertKind.c` | 0x7ecba0 | 同上帶 kind 參數（0 背包/2 裝備） |
| `protocol--BuildItemDurUpdate.c` | 0x7ebc20 | `BuildEntityClientMethodSub(g_1725606 [0xBD], eid, …, body 9B)`＝wire 0xBD 耐久形 |
| `server--__*Server.aoiEnter.func9.c` | 0x977400 | **入口觸發點**：尾調 `flushInventoryPend` |
| `server--__*Server.flushInventoryPend.c` | 0xa23d80 | 讀 player+0x2f8 pend 旗標（0 則返回）；迭代 +0x2e0 背包 slice（0x58 stride）逐格 `sendResInsert(..., &g_cd9a0f, 0xc, cell)`；空 slice 即 0 次 bb（＝錨0 實測） |

`sendResInsert`／`sendEquipInsert`／`pushItemDurUpdate` 的 caller 集：tradeGrant、
consignGiveBack、onGuideBuy、consumeOneUseItem、**onExchangeInvEqu (0x99)**、consumeItems、
wearEquipParts、pushEquipDurAt、**flushInventoryPend（入口）**。即 ORIG 的 0xBB 有兩條生產線：
入口 flush（aoiEnter.func9）＋事件驅動（換裝/購買/消耗…）。

## 4. Go 側：未實現定實現了不觸發？

**判：入口路徑未觸發（核心 stub 空殼）——非等效實現。**

- `src/internal/server/server_sync.go:302 flushInventoryPend`：`sig-inferred` **空殼 stub**，
  只 `slog.Printf` 零發送；**全庫無 caller**（入口路徑 dead）。
- `server_sync.go:1532 sendResInsert`：placeholder，送
  `BuildUpdateEntity(eid, nil, 0, 0x12, 0, 0)`——op 0x12 錯位，非 0xBB 物品卡；
  唯一 caller `server_gameplay.go:3170`（拾取路徑）。
- 真 builder 存在但只掛 0x99：`build_stall.go BuildResInsertBBBody`（0xBB）＋
  `server_sync.go sendExchangeItemRows`（bb/bc/bd）／`sendOwnAttrRows`（d6…c7），
  唯一觸發 `onExchangeInvEqu`（server_sync.go:514-515）＝換裝事件路徑。
- Go 入口落點：`server_login.go:2583 s.aoiEnter(e)`（對照 ORIG aoiEnter.func9 同名函數）——
  ORIG 在此掛 inventory flush，Go 沒有。
- c1：無實現。bd 多形：僅 0x06 耐久形。
- **「映射到 Go 既有 op 的等效實現」證偽分支不成立**：0007 屬性流結構全覆蓋（§5），
  但入口後 props 行族 Go 沒有任何對應發送（6 session tx 0）。

## 5. 0007 屬性流逐段 diff（613/613/646/646/810B body vs Go 625B）

ORIG live 0007 結構＝golden #013 佈局**逐段一致**（`ccp7_decode.py` walk 輸出）：

```
[32B hdr: spaceID u32][veh u32][6×f32]
[155B attr blob: level u16BE][RUN2 maxHP/maxMP u16pair][FIX2][RUN2 (0,0)]
 [FIX5 00+f32 1.0][RUN3 u16pair(r3lo,r3hi)][RUN0][RUN6 skills u16pair×6]
 [FIX4 str][RUN10 aspect cnt6/cnt10+pad][ff][RUN0×3][FIX 00]
[nameLen u8][name GBK][pickle tail]
```

live anchor 與 Go `ccp.go` 註解錨**逐值吻合**：lv1 school9 maxHP/MP=92/240、RUN3=(330,48)、
skills (3,3)(6,4)(4,6)(3,0)(6,6)(0,8)、str6×13@tail73；lv10＝181/516、(339,50)、
skills (14,16)(10,7)(7,10)(3,0)(15,11)(2,8)、str10。

**tag 級結論：0007 骨架無 Go 缺 tag。** 大小差分解：

| 幀 | body | attr | name | tail | Δtail 原因 |
|---|---|---|---|---|---|
| 錨0/1 (617 總) | 613 | 155 | TT01(4) | 421 | ＝golden SeedChar 形（3 條 skill pickle row＋dict） |
| 錨2/3 (650) | 646 | 155 | TT01(4) | 454 | +33B：tail 中段多 1 條 pickle int 條目（死亡/復活後狀態） |
| 錨4 (814) | 810 | 155 | TT01(4) | 761 | +340B：relogin 老角狀態行（未逐條解碼，NOT_RUN） |
| Go 625 | 621 | 155 | 16B 名 | 421 | 固定 SeedChar 形 |

即 Go 000625B vs ORIG 同狀態角的差＝**tail pickle 條目數**（Go 恆 421B），非結構缺 tag。
617→650→814 的增長全在 tail；對新角（421B 態）Go 形狀正確。0007 非凍結根因。

## 6. 判決（證據契約四欄）

- **支持**：pk-2ed6f5d3（pcap）＋pk-21af7a6d（u16be）＋lane ⑤ 98498902（骨幹序/停滯窗）；
  本 lane 實測：ORIG 入口窗 props 族 5/5 錨出現（bb 4/5、c7 5/5、bd 5/5、c1 4/5），
  Go 6/6 session 同窗全 0；ORIG 偽代碼 aoiEnter.func9→flushInventoryPend 入口生產線存在；
  Go flushInventoryPend 空 stub 無 caller、sendResInsert 錯位 placeholder。
- **矛盾**：如實記——凍結窗 Go tx 869 包客戶端不 ack，但 ORIG 錨0 bb=0（空背包）客戶端正常，
  說明 bb 非唯一必要項；c7/bd/c1 空背包錨亦有，Go 亦 0——缺的是整族。
  0007 tail 內容差（454/761 vs 421）為第二差異源，未排除參與。
- **證偽**：無前例。預設證偽線：若 bb/bd/c7/c1 可完整映射 Go 既有 op → 不成立
  （實測 Go 無對應發送；sendResInsert placeholder 0x12 非 0xBB）。
  「ORIG 只在換裝時發 props」分支被 §2/§3 否證（入口 aoiEnter 生產線＋5 錨實測）。
- **壓縮**：45 分 → 實際約 40 分｜依據：`parse_pcap.py` 現成 frames.tsv＋
  `build_stall.go`/`ccp.go` 既有欄位知識直接套用。

**判定**：「缺 bb/bd/c7/c1 入口 props 流＝client 停 ack 凍結」為**當前證據下最合理解釋
（correlation 成立、因果未實證）**：族級缺失是 ORIG/Go 停滯窗唯一成族 wire 差異（維持 lane ⑤
結論），且 ORIG 側證明該族屬入口路徑標準輸出（非僅換裝事件）；但無 A/B 反例
（Go 從未送過該族），不排除 0007 tail 內容差或其他次級差異共同參與。
分類：**缺失（實現了 builder、入口路徑未觸發）**，非等效實現、非純美化包——
背包/裝備卡（bb）為角色呈現必要同步的機率最高，c1（AoI 實體位元組 prop）偏次要。

## 7. proposal

見同目錄 `proposal.md`（最小補丁方向，不改 src）。

## 8. NOT_RUN（未跑項，如實列出）

- bb 85B pickle-props 變體（3 例，itemID 260 "cdur"）僅記形，未復刻全欄位。
- bd 多形 lead 0x1d/0x2a/0x2b/0x21/0x2d/0x5a/0x5b/0x07/0x20/0x6c（47 例）語義未逐欄解碼。
- c1 的 u8 flag（2/3/6/7/8/10/70）語義未定案。
- 814B relogin 0007 tail +340B 未逐 pickle 條目解碼。
- Go 端補丁實作與真機驗證未跑（本 lane 不改 src；VM 不掂）。

## 9. 驗收

```
ssh desktop 'cd ~/rea-work/tx2-go-re-wt-props && \
  python3 reports/orig-digest-20261230/parse_pcap.py /tmp/origdigest-propscheck >/dev/null && \
  python3 reports/props-rca-20261230/props_decode.py /tmp/origdigest-propscheck/frames.tsv /tmp/propscheck && \
  wc -l /tmp/propscheck/props_ops.csv'
# 期望：len-prefix fail: {}；decoded {'msg_c7': 28, 'msg_bd': 60, 'msg_c1': 67, 'msg_bb': 53}；props_ops.csv 209 行；exit 0
```
