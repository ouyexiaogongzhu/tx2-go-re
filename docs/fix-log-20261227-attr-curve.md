# fix-log：ORIG 屬性曲線 c3/c4/c7/maxLoad（2026-12-27）

票：tx2-go-re-wt-attrcurve（fix/attr-curve-orig，基於 integration/w3-20261224 @ed982d7）
證據：`/home/vincent/rea-work/tx2/reports/obs-v3.2/orig-attr-curve-evidence.md`
（sha256 be8c7450…8c45 正本指紋；知識條目 pk-c58081b5-b710-465e-96f8-46000abe8ac4）

## 根因

go-re 現行的 HP/SP/load 公式是 R51 時代的 sig-inferred 擬合
（`hpSchools {BaseHP60:0.9..1.15, CBlood:0.9..1.3}` ＋ `HP=base*(83+9lv)`、
`SP=cblood*(212+28lv)`、`MaxLoadFinal=50+str*2+level`、c7 硬編 f32le(0)），
與 ORIG tw2server v1.1（Go binary）反編譯所得的真式不符：

- hpSchools 應為 §1.2 的 8 筆 (f0=HPBase@lv60, f8=血係數) 表，school 0/9 無條目
  （map miss 走簡式），不是 0..5/9 的擬合係數。
- HPSchoolLevelBase 應為 §1.3 的 173−f8·10 起點＋對 lv60 的線性內插。
- MaxHPFor/MaxHPForSchool 應為 §1.4/§1.5（attr[1]、(attr/10)·0.05+1 係數、trunc），
  不是 HPSchoolLevelBase 的別名。
- MaxHPForAttrib 應為 ORIG @0x520ac0（attr 同時當 level 用）。
- MaxSPForSchool 應為 §2 整數式（attr[3]＝AttrBaseForLevel offset+6 u16）。
- MaxLoadFinal 應為 str·20（DerivedOfAttr −0x58 slot，§3），無獨立 level 項。
- c7 atk_range 應為武器 item 的 `range` 欄（§4），naked ⇒ 0；硬編 0 使弓(30)/近戰(3)丟失。
- 呼叫端把 MaxLoadFinal 第二參當 level 用（實際語義是 str）。

## 修法（vs 證據逐項）

| 位置 | 修式 | 證據 |
|---|---|---|
| config_impl.go `hpSchools` | 換 §1.2 表 8 筆（2767.30/5.0 … 2962.24/4.0），0/9 不設條目 | §1.2 |
| config_impl.go `HPSchoolLevelBase` | float64；interp=173−f8·10；lv≤10→interp；lv>10→interp+(f0−interp)·(lv−10)/50；miss→9·max(lv,1)+83 | §1.3 |
| config_impl.go `MaxHPFor` | 改簽名 (level, school, attr)：lv≤10 或 miss→整數簡式 (5·(attr/10)+100)(9·lv+83)/100；否則 (attr/10)·0.05+1 乘 (attr·f8+HPSchoolLevelBase)，trunc，下限 1 | §1.4 |
| config_impl.go `MaxHPForSchool` | AttrBaseForLevelSchool(level,school)[1] → MaxHPFor | §1.5 |
| config_impl.go `MaxHPForAttrib` | 改簽名 (attr int)：attr 當 level 用，整數簡式 | §5（ORIG @0x520ac0） |
| config_impl.go `MaxSPForSchool` | attr[3]＝AttrBaseForLevelSchool[3]；(5·(attr/10)+100)(28·max(lv,1)+212)/100 | §2 |
| config_impl.go `MaxLoadFinal` | return str*20（str<0 保護保留） | §3 |
| server_login.go :2369 | LoadMax 用 AttrBaseFinalSchool(level,school,AttribAdd)[0] 當 str 傳入 | §3/§5 |
| server_login.go sendOrigWorldAttrPush | strFinal := AttrBaseFinalSchool(lv,e.School,e.AttribAdd)[0]；0xda/0xd9 fallback 改用 strFinal | §3/§5 |
| server_login.go c7 | 新增 atkRangeOfEquip（weaponAtkRangeOf 雙掃：Part 5 武器位優先、range>0、皆無→0），mk(0xc7, f32le(float32(...))) | §4 |

未動：AttrBaseForLevelSchool（既有 ORIG 實作）、MaxSPForSchoolAdd（僅呼叫
MaxSPForSchool，形狀不變）、DerivedStats 系列。

## 測試（先紅後綠）

- 新增 `internal/config/attr_curve_orig_test.go`：golden 三窗
  （lv1 s9 92/240、lv10 s9 181/516、lv70 s5 3517/2606）＋ maxLoad 120/200/600
  ＋ MaxHPForAttrib/MaxHPFor/HPSchoolLevelBase 公式鎖。
  - RED（修前實跑）：MaxHPForSchool(9,10)=173≠181、(5,70)=820≠3517、
    MaxSPForSchool(9,10)=492≠516、(5,70)=2063≠2606、
    MaxLoadFinal(6,1)=63≠120、(10,10)=80≠200、(30,70)=180≠600
    （lv1 s9 92/240 修前已過——T10 票曾為它加過 school 9 擬合條目）。
  - GREEN（修後）：全部 PASS。
- 新增 `internal/server/atk_range_orig_test.go`：c7 錨點 1104 弓=30、
  1066 劍=3、naked=0、武器位 miss 走全位掃描（itemdata 自 data/item_attr.json，
  1104/1066/2205 range 已於 235 上以 python 逐項核對：30/3/無欄位）。
  RED＝helper 未定義（編譯失敗）；GREEN＝PASS。
- 驗收（worktree src/，go1.26.0）：
  - `go build ./...` → OK
  - `go test ./internal/config/ ./internal/protocol/ -count=1` → ok / ok
  - `go test ./internal/server/ -run "TestReplayCh0|TestReplay0007" -count=1`
    → 5/5 PASS
  - 全套 `go test ./internal/server/ -count=1` → 僅
    TestCheckBoatsLoopBodyGolden FAIL（基線 ed982d7 同樣 FAIL，票上既有紅，不算）。

## 與報告不符／缺口（誠實欄）

1. **schoolAttrBase[8] 與報告 §1.1 不符（既有碼，未動）**：worktree
   config_impl.go 學派 8 = {47,24,47,24,47,**10**}，報告 §1.1 = {47,24,47,24,47,**24**}。
   來源是前一張 verified 票（pk-8fcefc1a）的 hex 解讀（field_8=0xa002f → [47,10]）；
   兩者只能有一個對。本票 golden 三窗不涉學派 8，未改，留獨立核對。
2. MaxHPForSchoolAdd 無報告證據且無呼叫端，僅做 float base 型別適配，公式形狀未鎖。
3. HPBaseHP60Min/Max、HPCBloodMin/Max、hpMinMax 的 fallback 字面值（0.9/1.15、
   0.9/1.3）對新表已失去意義；無呼叫端，保留未動（本票不碰範圍外函數）。
4. LoadMax/strFinal 用 AttrBaseFinalSchool（base+加點、clamp 0..100），未含
   裝備屬性加成——報告 §3 的 ORIG AttrBaseFinal 含裝備 add，且裝備路徑本身
   在報告列為「未驗 golden」；golden 三窗為 naked，不受影響。
5. c7 的 f32 轉換點（pushAtkRange）報告列為未逐指令驗；本票按 golden 端 f32
   解讀實作。weapon-type≠"weapon" 的 env 預設分支（g_19d7538 未定）不實作，
   維持正常路徑。
6. lv11–49 屬性內插「沿用既有 /40 式」為**不實描述**（auditattrcurve C-1 證實缺陷
   P1）：當時程式碼實為 unsigned 讀法 `(x*4)/5`＋`(v27+x)>>5` ≈ 10+9x/160，與
   ORIG 10+x/40 偏離且 lv49 值可超過 lv50 基準（非單調）。本票 golden 三窗
   （lv1/10/70）繞開該分支故未攔截。已於 fix-log-20261227-attr-base-interp.md
   票修正（commit 見該文件）。
7. 測試期望修正記錄：MaxHPForAttrib(6) 公式值為 137（初稿誤寫 92）；
   HPSchoolLevelBase 斷言改用 1e-9 容差（float 內插有捨入誤差）。

## 回滾

`git revert <commit>`（單 commit）；worktree
/home/vincent/rea-work/tx2-go-re-wt-attrcurve，branch fix/attr-curve-orig，
未 push、未合入。
