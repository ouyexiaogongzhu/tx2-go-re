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
