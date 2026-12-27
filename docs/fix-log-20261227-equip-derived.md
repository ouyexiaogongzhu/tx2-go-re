# fix-log 20261227 — 裝備→live 派生屬性（equip-derived-orig）

票別：GLM 修復票（235，worktree `tx2-go-re-wt-equip`，branch `fix/equip-derived-orig` @ed982d7）
Gate：`CF gate: equipwire count=0 opposing=false`
依據報告：`reports/obs-v3.2/orig-equip-derived-evidence.md`（§1.2 映射、§2 五裝備態 12 delta、§3 已解/未定）、`orig-equip-cc1-plus7.md`、`orig-attr-curve-evidence.md`
知識：支持 pk-0fefd80c（映射已証）、pk-9b96f4c8（cc1 僅 avoid）；矛盾：無

## 根因

`sendOrigWorldAttrPush`（src/internal/server/server_login.go 屬性推送路徑）組裝 cb/cc 幀時只呼叫
`config.DerivedStatsForAttr(b)`（純六屬性公式，pk-8fcefc1a），完全沒有裝備項——帶武器/防具角色 live
push 的 cb0..5/cc0..2 與 ORIG golden 幀分歧（auditderivedattr.md 反例#1：idx 45722 live [17,17,…]
vs golden [26,28,…]）。ORIG 靜態鏈為 `server.equipCombatOf` 逐件 `itemdata.CombatOf` 13 欄求和後，
9 個戰力欄原始整數直加進派生槽（§1.2，golden 五裝備態 12 delta 誤差 0）。

## 修法 vs 證據

| 變更 | 內容 | 證據 |
|---|---|---|
| config_impl.go 新增 `DerivedStatsForAttrWithEquipCombat(attr, equipIDs)` | pmin→cb0、pmax→cb1、pdef→cb2、mmin→cb3、mmax→cb4、mdef→cb5；hit→cc0、avoid→cc1、cri→cc2；逐件原始整數相加；cd 不動；未知 id 跳過（0 貢獻不 crash） | §1.2 映射表＋§2 逐值驗算＋§2.2（cd 全程無裝備變化）＋§2.3（rhp/rsp/mhp/msp 不落槽） |
| server_login.go `sendOrigWorldAttrPush.attrBlock` | `e.Equipment` 逐槽取 `slot.ID` 餵入新函式（現行實體持有值） | 同上 |
| itemdata helper 重用 | `itemdata.CombatOf(id)`（既有，PhyAtkMin..Cri 9 欄）＋`data/item_attr.json`（1104/1066/2142/2143/2144 值與報告 §2/§3 逐欄核對一致）；未重造 item 表 | catalog.go:432 |

不在本次範圍（不動）：`DerivedStatsFinal` / replay rewrite 路徑、MaxLoad、`equipBonusOf` Extra 槽。

## 邊界

- 未裝備：`equipIDs` 空 → 輸出與原公式逐位相同（測試 `lv70 bare` 案）。
- 未知 item id：`CombatOf` ok=false → 跳過，0 貢獻（測試 `lv70+unknown` 案）。
- 多件：逐件直加（測試 `lv70+sword+armors` 累加案對上 golden t=1076.081 cb=[101,131,131,159,204,214]）。

## 測試（紅→綠）

- 紅：新測試先行，`undefined: DerivedStatsForAttrWithEquipCombat`（build failed）。
- 綠（src/ 下，go1.26.0，同版 ed982d7+本 diff）：
  - `go build ./...` → exit 0
  - `go test ./internal/config/ ./internal/protocol/ -count=1` → ok / ok，exit 0
  - `go test ./internal/server/ -run "TestReplayCh0|TestReplay0007" -count=1` → ok，exit 0
- 新測試 `src/internal/config/derived_orig_equip_test.go`：
  - golden 錨 idx 45722：lv70 school5 + 木弓1104 → cb=[26,28,35,32,32,40]、cc=[50,38,6]。
  - 五裝備態 12 個 cb delta 全表（§2：bow +9/+11；2144 +9/+17；2142 +19/+35；1066 +84/+114/+127/+172；2143 +68/+122）＋ cd 不變斷言。
  - cc1 不硬寫：2144 → 78（38+avoid40），golden 實測 85 的差值 +7 不補（見下）。

## 已知缺口（未定項，不造假）

1. **伏魔履 cc1 Δ+7 未定**（§3.2）：golden cc1=85，可証項 38+40=78；+7 靜態鏈全查無來源
   （候選：等級項 gated 於 avoid>0，或 sendAvatarAttributes 另路組裝）。本修只加已証 Σavoid，
   未補償 +7；閉環需 ORIG runtime probe / VM 實機，超出本票授權。
2. **木弓 cc1+1 暫態**（§3.1）：t=466 的 +1 跨圖即消失，判非裝備映射，未納入公式。
3. **裝備屬性加成不進 MaxLoad**：0xda load 幀維持原路（`e.LoadMax`/`MaxLoadFinal`），
   裝備 wt 對 MaxLoad 的影響本票未証、未動。

## 回滾

`git revert <commit>`（單 commit 含全部變更）；或 worktree 直接刪除，主倉不受影響。

## 追加修復（審計 auditequip FAIL R1＋R2，第二輪）

Qwen4 審計（reports/obs-v3.2/auditequip.md）判定 3326ff9 **FAIL**：
R1＝`sendOrigWorldAttrPush` 自 D12（56d30b8）起零呼叫者（code comment 3423-3425 自認 UNUSED），
3326ff9 的裝備接線位於死碼、對 wire 零影響，本 fix-log 未披露（誠實欄倒退）；
R2＝evidence §2 把 t=947.810 誤標「無裝備 lv70」。兩項本輪處理：

| 變更 | 內容 | 證據 |
|---|---|---|
| server_sync.go `onExchangeInvEqu` 接線 live | dispatchIE case 0x99（ORIG onExchangeInvEqu 0x9e2560）分支：Signal++ 後事件驅動呼叫 `sendOwnAttrRows(e)`；**未接任何排程**（D12 移除的定時重推不恢復——這是客戶端觸發路徑，非入場 timeline） | golden-1222 逐幀：7 個上游 IE 0x99（t=466.038/1073.506/1074.260/1074.786/1075.385/1076.077/1076.633，body=[u32 0][u16BE inv 槽][u8 op]）每個之後 ~3-9ms ORIG 推 own-attr burst |
| server_sync.go 新增 `sendOwnAttrRows(e)` | golden equip-burst 的 attr 家族行集與順序：d6,c3,c4,e5,e6,e4,cb,cc,da,e9；cb/cc 走 `DerivedStatsForAttrWithEquipCombat`（e.Equipment 現持值）；cd 不發（audit：eid=2 9c01 流 0xcd 0 幀）；**bc/bb/bd（道具卡）與 c7（武器 range，attrcurve 票）不在本票範圍、不發** | frames.json（sha256 d8c16d73686a41b9…）burst 解碼：466.041-047＝bc,bb,bd,d6,c3,c4,e5,e6,e4,cb[14,16,10,7,7,10],cc[15,12,2],da,e9,c7；1076.081 cb=[101,131,131,159,204,214] |
| evidence §2 mislabel 修正（R2） | t=947.810 改標「帶木弓 lv70（idx 45722）」，裸 lv70 [17,17,35,32,32,40] 標「公式輸出，非 golden 幀值」（全掃 eid=2 cb/cc 60 幀無裸 lv70 幀） | auditequip.md 已證3（獨立重現）＋本票 60 幀掃描 |

與 3326ff9 的關係：3326ff9 只把裝備項接進**死碼** builder（R1 屬實）；本 commit 才把計算接到
**live 入口**（onExchangeInvEqu）。與 D12 不衝突：D12 減掉的是入場後的**定時** attr 重推
（t+1s/t+4s/t+10s/t+20s，ORIG live probe 51s 零 attr block）；本次是換裝請求（IE 0x99）的
事件響應，golden 每個 0x99 都有 burst，兩者觸發源不同。

### 已知缺口（不造假）

1. **handler 不解析 0x99 body、不變更 e.Equipment**：op byte（7 樣本：5,3,0,0,5,1,0）與
   inv 槽→Part 的換裝狀態語義未証（1074.786/1076.633 兩個 op=0 事件 cb 無變化，無法從
   7 樣本定型 wear/unequip/移位），本票不硬猜。因此 live 換裝時推的是**現持** Equipment 的
   派生值；狀態換裝（inv↔equ 套用＋持久化）需後續票以 ORIG 反編譯 0x9e2560 取証後實作。
2. burst 中的 bc/bb/bd（道具卡行）缺發——客戶端換裝後背包/裝備欄 UI 刷新依賴它們，屬
   道具卡子系統，未在本次範圍。
3. cc1 Δ+7（§3.2）與木弓 cc1+1 暫態（§3.1）維持原狀；c7 武器 range 歸 attrcurve 票。

### 測試（先紅後綠，真實 live 入口）

- 紅：`TestExchangeInvEquPushesBowAttrRows`／`TestExchangeInvEquFullFiveAndBare`
  （equip_exchange_attr_test.go）在 stub handler 上跑：burst 0 op（`op 0xd6 missing`），
  FAIL exit 1。
- 綠（src/ 下，go1.26.0，PATH=/home/vincent/go/bin，TMPDIR=/home/vincent/tmp-go）：
  - `go build ./...` → exit 0
  - `go vet ./internal/server/` → exit 0
  - `go test ./internal/config/ ./internal/protocol/ -count=1` → ok / ok，exit 0
  - `go test ./internal/server/ -run "TestReplayCh0|TestReplay0007|TestDerived" -count=1` → ok，exit 0
  - 新測試（handler → sendOwnAttrRows → chanMethodFrame → loopback UDP 捕獲解碼）：
    idx 45722 錨 cb=[26,28,35,32,32,40]/cc=[50,38,6]；五件 t=1076.081 cb=[101,131,131,159,204,214]；
    2144 單件 cc1=78（Δ+7 不補）；空 Equipment 裸公式 [17,17,35,32,32,40]/[50,38,6]；
    並鎖 cd 不入 burst、每 op burst 內唯一。

## 回滾（第二輪）

`git revert <本輪 commit>`（fix-log/evidence 為文件，隨 commit 或單獨還原均可）。

## R3（第三輪）：0x99 body 解析＋狀態互換＋立即持久化＋burst 補 c7

票別：GLM 修復票（235，worktree tx2-go-re-wt-equip，branch fix/equip-derived-orig @e7b7920 追加）
Gate：`CF gate: equip099fix count=0 opposing=false`
依據：reports/obs-v3.2/equip-state-0x99-evidence.md（sha256 ba3b54f9…；ParseExchangeInvEqu
@0x9e03a0、handler @0x9e2560、golden 7 窗逐幀 §1.6、COLANCE §5）

### 本 commit 做的

| 變更 | 內容 | 證據 |
|---|---|---|
| server_sync.go parseExchangeInvEqu | body 尾 3B=(page,pos,part)；len==3 極簡形直取、len>=7 前導（len-3B）全 0 乾淨／非 0 存疑仍收、len<3 或 4..6 拒；part>=0xa 拒 | §1.2 各閘字串 VA 逐條 |
| server_sync.go exchangeInvEquState | inv 格 (page,pos) ↔ equ 位 part 直換（雙有換、僅背包穿上、僅裝備脫下）；雙空 → 空閘拒（不動賬本、不推 burst） | §1.2 空閘 @0xd10218、§1.4 ExchangeInvEqu |
| server_sync.go persistExchangeInvEqu | 互換後立即 SaveCharacterEquipment（roleToCharacter 快照）；**inventory 立即寫為推論防呆**（evidence §1.4 只証 equipment） | §1.4（equipment 已證；inventory 標 inferred） |
| server_sync.go sendOwnAttrRows 補 c7 | 尾行 c7 = eid + float32 武器射程（itemdata range 欄：木弓 1104=30、天羅劍 1066=3，與 golden float32 逐值吻合；空手 default 3.0 對上近戰窗，真正空手值未證 TODO）；cb/cc/e4 等推**互換後** Equipment | §1.5 pushAtkRange 尾端、§1.6 win1-4=30.0/win5-7=3.0（frames.json 實抽） |
| 拒絕路徑 | 解析失敗／越界／空閘 → 不動 e.Equipment/e.Inventory、不發 burst | §1.3「不动账本」語義 |

### 未做（列明）

- **bc/bb/bd 三行不發**：需另分支 a3d1a24 的 0xBB builder（ResInsert/ResRemove/Dur 道具卡），
  待合入後再補。golden 行集現發 d6,c3,c4,e5,e6,e4,cb,cc,da,e9,c7（11 行），缺前三行。
- **窗4/窗7 無 bc/無 d6 的條件分支未實作**：分支條件（脫下＋aspect 未變）屬推論（evidence §2），
  現 d6 恒發、行集恒 11 行——標 **inferred**，不冒充已證。
- **未證閘不硬猜**（evidence §3 缺證）：R488 幻化閘、裝備類型閘、R252 EquipGateVerdict、
  世界表條目查找、ORIG InvPutInst/EquipSetInst 內部（0x58 stride、落位是否按 item type 校正）、
  裝備落位 WearMilli（InvSlot 無欄）——均留 TODO 註解。

### c7 COLANCE（evidence §5.2 落地）

舊 sendOwnAttrRows 註解「c7 … NOT emitted（attrcurve 票）」與 evidence 衝突：ORIG 7/7 窗都發 c7
（pushCombatProps 尾端 pushAtkRange）。本 commit 改註解並補發；射程值來源 itemdata range 欄
（30.0/3.0 與 golden 逐窗吻合），attrcurve 票如其後續只須核對公式。

### 測試（先紅後綠，真實 live 入口＋loopback UDP）

- 紅（5 測全 FAIL，原因正確：無互換［equipment after swap=[]］、無閘［part overflow got 10 frames］、
  無 c7）：TestExchangeInvEquPushesBowAttrRows／FullFiveAndBare／SwapEquipPersistC7／
  PartOverflowReject／SuspiciousPrefixAccepted。
- 綠（src/ 下，go1.26.0，PATH=/home/vincent/go/bin TMPDIR=/home/vincent/tmp-go，同版 e7b7920+本 diff）：
  - `go build ./...` → exit 0；`go vet ./internal/server/` → exit 0
  - `go test ./internal/config/ ./internal/protocol/ -count=1` → ok / ok
  - `go test ./internal/server/ -run "TestReplayCh0|TestReplay0007|TestDerived|TestExchangeInvEqu" -count=1` → ok
  - 新檔 equip_exchange_body_test.go：合法 7B body（弓 (0,0)→part5）互換生效＋寫庫讀回（FindCharacterByNameGlobal）
    ＋c7=30.0；part=0xa 拒＋無變更＋無 burst；前導非 0 存疑仍收仍換。
  - 既有兩測改互換語義：弓改放背包 (0,0)（body (0,0,5) 穿上）、五件改 1066 在 (0,3)（body (0,3,0)
    換上，2197 回背包）；cb/cc golden 錨不變；裸公式案例改直接打 sendOwnAttrRows（全空 0x99 現為空操作，
    語義依空閘）。

### 回滾（第三輪）

`git revert <本輪 commit>`（單 commit：server_sync.go＋兩測試檔＋本 fix-log）。


## 未跑範圍（NOT_RUN）

| 項目 | 狀態 |
|---|---|
| 實機 0x99 換裝驗證（真機客戶端操作） | NOT_RUN |
| L4 黑匣子（TW2_BLACKBOX） | NOT_RUN |
| 重啟 cluster 驗證 | NOT_RUN |
| bc/bb/bd 缺行（需 0xBB builder，a3d1a24） | NOT_RUN（未實作） |
| 空手 c7 default 3.0（真正空 Equipment 的 ORIG 值） | inferred（golden melee 窗 3.0 吻合，但無純空裝樣本） |
| R488 幻化閘／裝備 type 閘／R252 EquipGateVerdict／InvPutInst 細閘（0x58 stride、落位校正） | NOT_RUN／inferred（evidence §3 缺證） |
| window 4/7 無 bc/無 d6 條件分支 | inferred（分支條件屬推論，evidence §2；d6 恒發、行集恒 11 行） |

### c7 取最大 range 語義披露

sendOwnAttrRows 的 c7 計算遍歷全部 Equipment 槽取 `it.Rng` **最大值**（server_sync.go
`rng = max(3.0, 各槽 itemdata range)`）。多武器（雙持/副手帶 range）時取最大 range
為 **inferred**：golden 7 窗皆單一武器，無多武器樣本可證 ORIG 聚合方式。
