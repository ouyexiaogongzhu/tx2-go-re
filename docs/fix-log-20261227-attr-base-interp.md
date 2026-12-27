# fix-log 20261227 — AttrBaseForLevelSchool lv11–49 內插 signed magic 修正

- 票：auditattrcurve.md C-1（P1 已證實缺陷）跟進修復票｜執行者：GLM（TEAM-A2.1）
- worktree `/home/vincent/rea-work/tx2-go-re-wt-attrcurve`，branch `fix/attr-curve-orig`，
  於 `31e814e` 追加 commit；未 push、未合入。
- CF gate：`c1fix count=0 opposing=false`（reports/gate-excerpts/c1fix.txt）

## 根因

`AttrBaseForLevelSchool`（src/internal/config/config_impl.go）lv11–49 內插分支把 ORIG 的
**signed** magic-division 慣語誤讀為 unsigned：

- 現碼（錯）：`v27 := (x*4)/5; out = (v27+x)>>5 + 10` ≈ `10 + 9x/160`（x=(lv−10)(b−10)）。
  把 `0xCCCCCCCCCCCCCCCD` 當正數 ⇒ v27 = ⌊4x/5⌋ ⇒ (v27+x)>>5 ≈ 9x/160。
- ORIG（`config--AttrBaseForLevel.c` @0x51eb20 偽碼，signed 讀法）：
  `v27 = (int64)0xCCC…CD·x >> 64`（＝−⌈x/5⌉）；`(int64)(v27+x)>>5 − (x>>63) + 10`。
  nested-floor 恆等式 ⌊⌊4x/5⌋/32⌋ = ⌊x/40⌋ ⇒ **10 + x/40**。
- 影響：lv11–49 表內學派（1–8）屬性膨脹（如 (49,1)[0] 117 vs 57），且 lv49 值可超過
  lv50 基準（非單調）；golden 三窗（lv1/10/70）繞開該分支故未攔截（audit C-2）。

## 修法 vs 證據

- 修法（最小 diff）：內插分支改 `out[i] = 10 + ((level-10)*(b-10))/40`；L≤10 與
  lv≥50 分支、schoolAttrBase 表均未動。doc comment 同步更正。
- 證據：
  1. 反編譯原件 `config--AttrBaseForLevel.c`（tx2-go-re/extract/decompiled/，
     binary_id = 正本 sha256 be8c7450…8c45）偽碼逐項如上。
  2. 128-bit 精確整數模擬該 signed 式，x∈[0,1911]（可達全域）與 `10+x/40` **0 誤差**
     （本機 python 純整數運算，scratch/emu_attr.py）。
  3. 審計 MaxHP/MaxSP 端到端錨交叉驗證：MaxHPForSchool(5,49)=2389 需 attr[1]=34、
     MaxSPForSchool(5,49)=1821 需 attr[3]=39，兩者皆由同一 `10+x/40` 式產出。

## 紅→綠（先紅後綠）

- 新測試 `src/internal/config/attr_base_interp_test.go`
  （TestAttrBaseInterpOrig＋TestAttrInterpDerivedWindows，錨覆蓋審計六組＋單調性＋兩個衍生窗）。
- 紅（31e814e＋測試）：(49,5)[0]=53、[1]=64、(49,1)[0]=117、(30,5)[0]=32、
  MaxHPForSchool(5,49)=2845、MaxSPForSchool(5,49)=2138 —— 與審計 C-1 現值逐項一致；
  另單調性檢查 school 1–8 全數爆（lv49 > lv50 base）。
- 綠（修後同版）：`go build ./...` OK；
  `go test ./internal/config/ ./internal/protocol/ -count=1` → ok/ok；
  `go test ./internal/server/ -run "TestReplayCh0|TestReplay0007" -count=1` → ok；
  全套 `go test ./internal/server/ -count=1` → 僅既有紅 TestCheckBoatsLoopBodyGolden
  （基線 ed982d7 同紅，審計 A3 已核對，不算）。
- gofmt：`gofmt -d` hunk 數與 HEAD 相同（本票未新增格式漂移）。

## 與審計不符之發現（須 Qwen4 複核）

審計 C-1 六組錨中兩組與反編譯原件及審計自身證據矛盾，判定為審計算術 slip
（本票未按其值硬改期望，以原件精確模擬值入測試）：

| 錨 | 審計 C-1 值 | ORIG 精確值 | 矛盾點 |
|---|---|---|---|
| AttrBaseForLevelSchool(49,1)[0] | 48 | **57**（x=1911, 10+⌊1911/40⌋） | 與 B1「signed 式 vs x/40 全域 0 誤差」自相矛盾；無任何常數除式可同時滿足 48 與其餘四錨 |
| AttrBaseForLevelSchool(30,5)[0] | 19 | **20**（x=400, 10+⌊400/40⌋） | 同上；且 2389/1821 兩衍生錨已鎖同一公式 |

其餘四錨（29、34、10、11）與修後實測一致；審計其餘項目（現值 53/64/117/32/2845/2138）
全部重現吻合。

## 文件修正（本票另一任務）

1. `docs/fix-log-20261227-attr-curve.md` 誠實欄第 6 點：由不實的「沿用既有 /40 式」
   改為誠實描述（當時實為 unsigned 讀法，本 commit 修正）。
2. `/home/vincent/rea-work/tx2/reports/obs-v3.2/orig-attr-curve-evidence.md`
   §1.1 school 8 末值 24→10，文末加 CORRECTION（引 g_197e260 mapassign 8 常數
   `0x18002f0018002f`+`0x0a002f` 解 47,24,47,24,47,10；A-12 裁決）。

## 回滾

`git revert <commit>`（單 commit）；branch fix/attr-curve-orig，未 push、未合入。
報告端修正為獨立檔案編輯，revert 不影響。
