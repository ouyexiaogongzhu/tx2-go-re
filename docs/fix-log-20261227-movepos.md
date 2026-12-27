# fix/movepos — 移動幀座標解析與實體位置更新（2026-12-27）

基線：integration/w3-20261224 @ f88453d7916854e5c87b64d0c7137a08678e6f13
worktree：/home/vincent/rea-work/tx2-go-re-wt-movepos（分支 fix/movepos）

## 邏輯

### 缺陷
`onB8Channel` 的 `isOpaqueMovementBundle` 分支（server_login.go:941-949 @基線）
對 0x02／0x03／0x05 移動幀只回 `b8AckFrame` 即 return，不解析座標——實體
Pos 永遠停在出生點：facts `pos_updated`=0 筆、DB `characters id=11`
posX/posY/posZ 維持 1582/1/-302、grid dispatch sent=0 dedup=0
（run/cluster-manual-obs-9da78db.log op=0x02 key=8b3c8b6b）。

### ORIG 對質（235 語料 re/decomp/tw2server/，未引 BigWorld 源碼）
- 分派：`onBaseAppPacketLocked__9502c0.c:574` head==0x02 →
  `onAvatarUpdate(server, sess, payload@rec+0x10, len@rec+0x18)`；
  `:581` head==0x03 → `onPoseUpdate`。ORIG **會動位置**，本工單假設未被否定。
- `onAvatarUpdate__958580.c`：payload ≥12B 取 3×f32（param_3[0..2]）、
  finite 檢查、寫入 avatar pos（+0x98..0xa8）並設 dirty（+0xb0=1）；
  len≥14 時讀 payload+12 byte 作 yaw；seq 記錄（+0x1a0 表）；
  可見性檢查（0x00af7780）後廣播（0x00a75360／0x0097ea40）。
- `onPoseUpdate__9578e0.c`：14B ack（0xe）、24B pose record 廣播、
  yaw byte×(1/128)×180° 換算度。
- head 0x05 在 0x9502c0 分派表**無分支**（grep `bVar3 == 5` 零命中）。

### 線格式（真幀逐字節驗證，b8_movement_pos_test.go）
- 31B `[02]`：f32x3 LE @inner[1:13]、yaw byte @inner[13]
  （例 golden-1222 t=397.957：`02 00c0c544 0000803f 000097c3` = 1582,1,-302）。
- 39B `[03]`（sub 01/02）：f32x3 LE @inner[9:21]。
- 39B `[05 02]`：f32x3 LE @inner[13:25]。

### 最小修正（ponytail）
1. `movementFramePos`（server_login.go，isOpaqueMovementBundle 之後新增）：
   按 head 取 offset（02→1／03→9／05→13）解析 f32x3 LE，finite 檢查後
   走既有 onAvatarUpdate 同款欄位管線：e.Pos、e.HasLastPos/LastPosSent、
   sess.PlayerPos、entFact("pos_updated")、aoiBroadcastPos、
   grid.gridSyncPos（AOI 進出 hook → 怪物推送）。
   0x02 且 len≥14 時依 ORIG 更新 e.YawB／HasPoseDir；03/05 的 yaw 線上
   偏移未定位（ORIG 取自 record+0x48，非本幀直讀），維持不動。
2. opaque 分支內加一行呼叫 `s.movementFramePos(sess, ieRegion)`；
   ack 形狀、`LastAckedClientSeq`、`B801ChanCtr` 計數、無 IE 派發路由
   全部不動。

### 落盤
無新增寫碼：既有 `roleSaveTick → persistRoleData → store.SaveCharacterPosition`
（server_gameplay.go:337/386、store_impl.go:1870，含 yawB 欄位）會把更新後
e.Pos／e.YawB 寫入 characters；登入端
server_login.go:2382-2383 本就讀 c.PosX/PosY/PosZ 填 aoiEntry——
重登回出生點的根因只有「位置從未落盤」一處，本修補上。

## 數據

- 紅測（改碼前）：TestB8MovementFrameUpdatesPos 5 例全 FAIL
  （e.Pos 維持 1582,1,-302；HasLastPos 未設；YawB 未更新；
  ack 斷言改碼前即通過——ack 路徑不變的對照組）。
- 綠測（改碼後）：TestB8MovementFrameUpdatesPos PASS（5 例：座標逐 float32
  精確值命中、yaw −21 命中、每幀恰一 15B 9c01 ack、key/ctr/echo/trailer 不變、
  無 charlist 洩漏）；TestB8OpaqueMovementAckOnly PASS；TestIsOpaqueMovementBundle PASS。
- 全量 `go test ./...`（$HOME/go/bin/go，-count=1）：23 套件 ok，2 紅
  （TestCheckBoatsLoopBodyGolden、TestD20A7A11RawKeyFamily）——兩者於基線
  f88453d 主樹重跑同樣紅，非本輪引入。
- 未解缺口：03/05 幀 yaw 欄位未解析（ORIG 側 record+0x48 未對應到線上
  偏移）；head 0x05 在 ORIG 0x9502c0 無獨立分支，本實作按座標流處理；
  即時 AOI 廣播 aoiBroadcastPos 仍為 no-op（crash-460cb3 決策，非本輪範圍），
  位置傳播走既有 aoiEnter/createEntity 路徑。
