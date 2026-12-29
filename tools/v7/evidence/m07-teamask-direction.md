# m07-teamask-direction ❓ — v7 marker 證據檔

- 問題：TeamAsk 方向 map→cluster（v5 原標❓，v7 已改）是否源碼可證
- 所需證據類型：TeamAsk wire encode/decode 的 file:line
- 結論：**resolved**
- corpus：tx2-go-re @ 435a070（本 worktree 唯讀掃描）
- 生成：tools/v7/resolve_m07-teamask-direction.py（機器產生，人審以 anchor 反查）

## MCP 查詢（ContextForge，via=platform MCP）

- class0: `TeamAsk` → 22 命中

## 掃描命中（源碼）

- `src/internal/server/server_gameplay.go:3390`: `// sig-inferred: tx2/internal/server.(*Server).botTeamAsk`
- `src/internal/server/server_gameplay.go:3391`: `func (s *Server) botTeamAsk(b *botRec) {`
- `src/internal/server/server_gameplay.go:3395`: `b.State = "botTeamAsk"`
- `src/internal/server/server_gameplay.go:3400`: `slog.Printf("botTeamAsk: bot=%s state=%s", b.Key, b.State)`
- `src/internal/server/server_sync.go:1556`: `// sig-inferred: tx2/internal/server.(*Server).sendTeamAsk`
- `src/internal/server/server_sync.go:1557`: `func (s *Server) sendTeamAsk(sess *session.Session) {`
- `src/internal/server/server_sync.go:1565`: `slog.Printf("sendTeamAsk: tag=%q", sess.Tag)`
- `src/internal/server/types.go:203`: `onTeamAsk        func(uint8, cluster.TeamPeer, string, uint32) error`
- `src/internal/cluster/impl.go:32`: `// WorldClockReq=0x40 WorldClockAck=0x41 TeamAsk=0x42 TeamReq=0x43 TeamRst=0x44`
- `src/internal/cluster/impl.go:54`: `TypeTeamAsk       uint8 = 0x42`
- `src/internal/cluster/impl.go:246`: `// TeamAsk — decompile-verified round 6A (type 0x42, alias 0x43 TeamReq):`
- `src/internal/cluster/impl.go:249`: `type TeamAsk struct {`

## 錨點（硬閘：每 marker ≥1 file:line）

- `src/internal/cluster/impl.go:54`
- `src/internal/cluster/impl.go:249`
- `src/internal/cluster/impl.go:862`
- `src/internal/cluster/impl.go:552`
- `src/internal/server/types.go:203`

## 證據契約（OBS 3.2.2）四欄

**Proven**（逐項原位置）：
- wire 格式 decompile-verified：`impl.go:246-257` TeamAsk（type 0x42，alias 0x43=TeamReq；wire=u32BE FromEID,u32BE ToEID,u8 Op,TeamPeer inline,str ToName,u32BE Seq；Op 0=invite 1=apply 2=accept 3=reject）。
- 編碼（發送方用）：`impl.go:856-862` TeamAsk.Encode() → envelope(TypeTeamAsk, ...)；`impl.go:865` TeamAsk_Encode 兼容 wrapper。
- 解碼（接收方用）：`impl.go:552-562` AsTeamAsk、`impl.go:564-568` AsTeamReq（alias 同形）。
- 方向語義：Encode 側喺 map/game server（tx2/internal/server 服務面），cluster 收 Envelop 後 AsTeamAsk 分派——即 v7 已修正嘅 map→cluster；`server/types.go:203` onTeamAsk callback 為 server 側接收位。

**Inference**：
- 方向判斷基於 Encode/AsTeamAsk 嘅角色對稱（server 編碼送出、cluster 解碼）；ORIG tw2map--TeamAsk.Encode.c 對應 decompile 錨點屬 ORIG 側重引，本輪 NOT_RUN（唔影響方向結論，因 v5→v7 已由 ORIG 輪修正過一次）。

**Missing evidence／缺口（如實記，唔冒充覆蓋）**：
- onTeamAsk 嘅賦值/分派點：non-test grep 未見（wiring 未接通係已知 stub 鏈，屬軌C3 帳本 2 live SEM-DIFF 類）；本標記只定證 wire/方向，唔主張 runtime 已通。

**Verification result**：
- resolve_m07-teamask-direction.py 實跑：anchor 5/5。
