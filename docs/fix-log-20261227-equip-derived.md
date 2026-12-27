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
