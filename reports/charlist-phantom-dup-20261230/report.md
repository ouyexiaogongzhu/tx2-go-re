# Lane 89 charlist-phantom-dup — 進世界瞬間角色列表同名假影（幀形/重發根因修復）

- branch: `fix/charlist-phantom-dup`（worktree `~/rea-work/tx2-go-re-wt-chardup`，base `53008242ae4b`）
- 日期: 2026-12-30（全部離線，唔掂在線服務／protocol.json 正本；冇 push／部署／重啟）
- Gate: `CF gate: charlist-phantom-dup count=0 opposing=false`（無前例，屬新問題）
- 台帳: pk-90e244f5（varlen stub 同機制）；TW2-RE-SWEEP: findings=81 via=contextforge kinds=address,format,key,patch,proto,struct

## 症狀

登入角色界面進入世界瞬間，客端角色列表多一張同名卡（T001 ×2）。DB 實證無重複行
（只 `v`/T001 id=2 slot=1 level=2＋sentinel 探針角）＝客端假影，幀形／重發問題。

## 1. Census（session `192.168.100.183:56565`，帳號 "v"，10:58:59.5–10:59:10）

| 時間 | 幀 | 內容 |
|---|---|---|
| 10:58:59.714 | ★R195 | 口令門檻整組扣住（0x82+0x81+status=2），等 0xC0；兜底 400ms |
| 10:58:59.766 | ★R195 | 門檻解除（扣住 52ms 後 0xC0 到達）→ sendCharacterList |
| 10:58:59.771 | 发 0x82 | characterDetail name=T001 39B（charlist 路徑，正確） |
| 10:58:59.774 | 发 0x81 | characterCount number=1 create=5 last="T001" 15B |
| 10:58:59.774 | 发 0x80 | loginReply status=2（回列表）10B |
| 10:59:03.515 | C3 | 客端 select T001 |
| **10:59:03.517** | **发 0x82** | **characterDetail name=T001 39B ← 第二條（進世界前 ~1.2s）** |
| 10:59:03.517 | 发 0005 | RESET 3B（cold select 即時 RESET） |
| 10:59:04.682 | 发 0x80 | loginReply status=6（放進行世界） |

0x82 共 **2 次**（charlist 1＋cold C3 select 1）；0x81×1、0x80×2（status=2／6）正確。
第二條 0x82 來源：`onSelectCharWrapped` cold-select 路徑（server_login.go:4872，
bind2/H3 修復加嘅 pre-RESET row；`selectCharacterImpl` 因 `C3DetailRowSent=true` 冇再發）。

## 2. 幀形對照（定案：形無錯）

- 0x82＝`[eid u32=1][nameLen u8][name GBK][lv u8][aspect 15B][physique 9B][final u8]`，
  T001 39B＝4B name，公式同 golden 一致；0x81 `create=6-count` ✓；0x80 10B ✓。
- wire-gate flag（`0x8200 bad-length nearest=0x019c` 等）係 `nearestShape` 全形庫線性掃描
  對 masked 形嘅**假陽性**：golden 樣本 name 長度 2/3/12/14 → 總長 37/38/47/49；
  T001 4B name → 39B 不在樣本長度集，公式（len=nameLen+0x23=35+nameLen? 實配
  0x27=39=0x23+4）一致。形錯排除。
- 客端 objdump 0x8000–0x8299 varlen stub（先讀 BE16 len）：本 lane 未重跑 objdump
  （NOT_RUN），機制採用 pk-90e244f5／Lane 86（crash 0x491533 同族 stub）結論。
  因幀形 byte-correct、解析無錯位，objdump 對根因判定唔構成影響。

## 3. 根因定案：**重發（over-send）**，唔係形錯

ORIG wire 真值兩個獨立 capture 都證明 **C3 select 一條 0x82 都唔發**：

- `capture/orig-live-20261218/orig_fresh_20261218.log:55-58`：C3 select 現有角
  "ProbeChar" → ORIG 只回 `9c01` ack＋bare `000500` RESET（無 0x82）。
- `capture/golden-session-1222/sniff.log`（真客端）：session 最後一條 0x82 係
  創角完成 row（+360.655，#1218）；其後 C3（+361.338）只有 9c01 ack。

0x82 只喺 **charlist burst**（登入）＋**創角完成**（只發新角）出現。bind2/H3 喺
cold-select 加嘅 select-time row 係對「0x491533 crash＝缺 select row」嘅過時推論：
- crash 真正根因已由 Lane 86（`53008242`，base 已含）定位＝leaveAoI 0x0f00 6B 短形
  varlen dislocation，唔係缺 select row；
- bind record [0x21] 由同 session charlist-phase eid=1 rows（G13，pk-0a51c41a）滿足。

客端 0x82 handler 收到 row 就 append 入已建好嘅角色列表 → 進世界瞬間多一張同名卡。
DB 無重複行（反例成立）→ server 資料無問題，係多餘發射。

## 4. 修復（ponytail 最小 diff）

`src/internal/server/server_login.go`：
- :4871（onSelectCharWrapped cold-select 路徑）：**刪除** `s.rawSend(sess, mercFrame(0x82,
  charlistDetailRowFinal(...)))`，保留 `sess.C3DetailRowSent = true`（selectCharacterImpl
  繼續 skip）＋即時 0005 RESET 不變；H3 註解改寫為 CHARDUP 根因（ORIG 兩 capture 為證）。
- :2690（selectCharacterImpl 註解）：「EVERY select/create completion」修正為
  「CREATE completion only」。

創角路徑（onCreateRoleWrapped create-resp row 1 條，`TestCreateEmitsSingle82DetailRow`
鎖定）＝ORIG 創角完成 row，不動。

## 5. RED → GREEN（原件）

RED（base `53008242ae4b`＋新測試，fix 未套）：

```
=== RUN   TestC3SelectEmitsNo82
    a6_seq_test.go:44: cold C3 select emitted 1 0x82 characterDetail row(s): ORIG sends none on C3 (orig_fresh_20261218.log:55-58, golden-1222 sniff.log +361.338); the extra row appends a same-name phantom card to the client charlist
--- FAIL: TestC3SelectEmitsNo82 (1.07s)
=== RUN   TestC3AddsNo82AfterCharlistRows
    bind2_select_detail_row_test.go:61: C3 select emitted 1 extra 0x82 row(s) after the charlist burst: ORIG sends none on C3 (orig_fresh_20261218.log:55-58, golden-1222 sniff.log +361.338); each extra row appends a same-name phantom card
--- FAIL: TestC3AddsNo82AfterCharlistRows (2.53s)
FAIL    tx2/internal/server      3.732s
```

GREEN（套 fix 後）：兩測試 `ok tx2/internal/server`（含 phase1 斷言 charlist ≥1 條
eid=1 row、phase2 C3 後 0 條 0x82、0005 RESET 仍在）。

## 6. 回歸

- `go build ./...` → BUILD_OK
- `go vet ./internal/server/ ./internal/protocol/` → VET_OK（0）
- `go test ./internal/server/ ./internal/protocol/ -count=1` →
  `ok tx2/internal/server 107.866s`／`ok tx2/internal/protocol 4.487s`
- gofmt：新改行 0（`server_login.go` 全檔喺 base 已唔 gofmt＝存量，非本 diff 引入；
  兩個新測試檔 gofmt clean）

## 7. 改動清單（file:line）

- `src/internal/server/server_login.go:4871` 刪 cold-select 0x82 rawSend；:4862-4870 註解 CHARDUP 根因
- `src/internal/server/server_login.go:2690-2694` bind2 註解修正（create-only）
- `src/internal/server/a6_seq_test.go` 改寫：`TestC3SelectEmitsNo82`（C3 無 0x82＋RESET 仍在）
- `src/internal/server/bind2_select_detail_row_test.go` 改寫：`TestC3AddsNo82AfterCharlistRows`
  （charlist phase ≥1 條 eid=1 row；C3 後 +0 條；`TW2_ACTCODE=off` 避開 R446 hold）

## 8. NOT_RUN

- 客端 objdump 0x8000–0x8299 stub 重掃（機制採 pk-90e244f5／Lane 86；形已 byte-correct，
  不影響根因）
- 真機驗證（唔部署唔重啟；下次在線 session 56565 類冷 select 應只有 charlist 一條 0x82）
- CF knowledge 寫入（constraints 禁寫 MCP）

## 9. Blocker

無。
