# frame-wire-map — 通道信封欄位字典（索引，一頁表）

> **本表是索引；真相在源碼**（`server/framelog.go` 的 `frameNames`／`clientOpNames`／
> `isAck9c01` ＋ `server_login.go` `onB8Channel` 的 seq／ack 判定），有分歧以源碼為準。
> **單一機讀登記處＝repo 根 `protocol.json`**（`docs/frame-wire-map.json` 已併入並刪除），
> 由 `src/internal/server/framewiremap_sync_test.go`
> 對源碼同步鎖定（op_names／ack 判定／status／evidence 漂移即紅）。行為級鎖：
> `bc01_seq_ack_golden_test.go`、`c0_token_ack_golden_test.go`、`c2c3_nameack_golden_test.go`。
> 本檔保留為**人讀一頁表**；status（verified/inferred）與 evidence 陣列以
> `protocol.json` 為準。

| 前綴 | 方向 | 長度 | 欄位順序 | seq 位置 | ack 形狀 | golden 有無 | 首次證據 |
|---|---|---|---|---|---|---|---|
| `b801` | up | 變長（10B poll／48B token／31B `02 00` 位置…） | `[b8 01][key u32 LE][inner…][seq u32 LE]` | **尾 4B** `inner[len-4:]` | 15B `[9c 01][key][ctr (B801ChanCtr pre-inc)][echo=尾 seq][01]` | up 有（48B token frames.json t=341.849）；**down=0（伺服器從不發 b801）** | `server_login.go` onB8Channel；golden-1222 |
| `b801` 運動族 | up | 31B `02 XX`／39B `03 XX`／`05 XX`——判別＝**head byte `inner[0]∈{02,03,05}`**（inner[1] 是 f32 前綴會變，golden `02 00` 僅 20%；fix/b8mv02）；bd 複合 50B/69B/77B…（inner 頭 `bd 00 10`）；下行 `key=00000000` 信封＝**禁形**（`dropKeyZeroEnvelope`，keyed session 必丟） | 同 `b801` 信封；inner＝座標/路徑**位元組流，非 IE 表** | 尾 4B | 15B echo，**ack-only opaque**（OPAQUE MOVEMENT FIX 2026-12-26：不拆 IE、不 dispatch） | up 有（golden 03 02×13356／03 01×11516／31B×2620，echo 全中、零拆 IE；live sid=45890 39B×8975、sid=36145 `02 11` 位置幀） | `server_login.go` `isOpaqueMovementBundle`；`server_core.go` `dropKeyZeroEnvelope`；`docs/fix-log-20261226-b8-opaque-movement.md`；sid=45890／36145 |
| `bc01` | up | 控制 15B／23B；in-world echo 36B／40B／44B／48B／52B／78B／74B／116B | `[bc 01][key u32 LE][payload＋內嵌 seq][零填充][flag]` | 控制／default**頭 4B** `inner[0:4]`；in-world echo**N 規則**（2026-12-26 修，長度 switch／舊尾綴是其特例）：N=`inner[len-1]`（1..3）定尾塊＝4N 個 0＋byte N，`len(inner)≥4N+5` 且墊全 0 → `inner[len-4N-5:len-4N-1]`（N=1→`[len-9:len-5]`、N=2→`[len-13:len-9]`、N=3 52B/inner46→`[29:33]`）；否則頭讀（例：inner 30/34B→`[21:25]`、38/42B→`[29:33]`、68/72B→`[59:63]`、110B→`[97:101]`、52B→`[29:33]`） | 15B `[9c 01][key][ctr][echo=內嵌 seq][01]`；**ack-only，不拆 IE、不 dispatch**（`07 00 04` manifest 保留 record walk） | golden 雙向 **0**；live sid=45535：15B seq=86 ×13、23B seq=89 ×11；live sid=37539：40/44/48B echo 重送 7038 顆（seq 內嵌，頭讀回垃圾）；live sid=57190：36B echo ×255 dup=254（頭讀垃圾；inner[21:25]=407=計數器缺值）；live sid=35049：78B×591／74B×137／116B×129，dup=915/1405（都不落在長度 switch；seq 0..549 缺 0）；live sid=51897：52B×508 dup=504（N=3，舊尾綴皆不中、頭讀 0x103；計數器 0..1661 只缺 1405/1407） | `run/framelog-c0ack.log`；fix-log §A＋`docs/fix-log-20261226-bc01-inworld-seq.md` |
| `9c01` ack | down | **恰 15B** | `[9c 01][key u32 LE][ctr u32 LE][echo u32 LE][01]` | echo＝被 ack 的 client seq（u32 @ [10:14]） | —（即 ack 本體）；**僅 `len==15 && byte[14]==1` 才當 ack** | 有（t=341.849 `9c01ba853d8a 02000000 02000000 01`，ack-before-dispatch） | `framelog.go` `isAck9c01`；`b8AckFrame` |
| `9c01` 非 ack | down | 變長 | `[9c 01][key][ieId u8][BE16 len][body…][01]`，inner op 在 `pkt[6]` | 無（body bytes，非計數器） | — | 有（`0x0a` createEntity／`0x0c` enterAoI 為經典非 ack op） | `framelog.go` `frameNames`／`frameOp` |
| `9801` | down | 變長 | `[98 01][key u32 LE][kind u8][payload]` | 無 | 無（push 通道；ORIG 5s 心跳） | 有（kind=00 post-claim，pk-95805232） | `server_login.go` `chan98Frame` |
| `b801` 14B 幽靈 | down | **恰 14B** | `[b8 01][key=00000000][05][00 01 00 00 00 00 00]` | 無（偽 key=0） | 非法形——**禁止**（onSaveShortcut `BuildClientInterface(0x05)` 經 ghost IE 0xC0 誤發） | golden **0**（72054 幀 down b801=0）；live sid=45535 4 顆（本票 §B 禁掉） | `server_sync.go` `onSaveShortcut`；fix-log §B |

## 待證（以實測為準前，勿引用為定論）

- **bc01 manifest（`07 00 04`）region 的 seq 位置未證**：golden 無樣本；walk 沿用 b8 式
  尾剝離、echo 用頭 seq（repo 根 `protocol.json` bc01 行 `todo`）。
- bc01 23B 中段 12B 零填充：依 capture 零填推定（測試 hex 同構，斷言只靠頭 seq）。

## 維護規則

改 seq／ack／op 判定時：同改本表＋repo 根 `protocol.json`（含 status/evidence）；
漏改由 `framewiremap_sync_test.go`（名錶同步）與行為測試（形狀同步）抓紅。
