# fix-log 2026-12-27 — 缺陷② NPC 對話 b3 幀 param 欄位

## 根因

builder 層（protocol/tagged.go BuildNpcDialog，ORIG 0x80b4e0）已是 golden byte-exact：
body `[eid u32][u16 A][u16 B][textLen u8][GBK text][flag][pickle blob]`，
TestGolden169NpcDialog/Short 逐 byte 對 golden-1222 idx 44574（217B）/44692（71B）全綠。

殘缺在呼叫端：`sendNpcDialogOpen`（server_dialog.go）把 `uint32(spawnID)` 塞進 param 槽，
`questComplete` 鏈下一環把 `uint32(e.WireEID)` 塞進同一槽。live 22:42:51.500 實測
（place=136 羅三）b3 141B wire body 帶 `88 00 00 00`（spawn id 136）——
golden 全部 b3 樣本該槽都是 `60 00 21 00`（u16 96 ＋ u16 33），spawn id 從未出現在任何 golden b3。

## 修法

- `server_dialog.go`：新增 `const npcDialogParam1222 = 0x00210060`（golden 96/33；語義未證 → inferred），
  `sendNpcDialogOpen` 與 `server_quest.go questComplete` 鏈下一環兩處 param 改用該常數。
- builder 本體不動（已 byte-exact，不重寫）。

## 數據證據

- golden-1222 idx 44574（t=930.572，217B）：`9c01ba853d8a b3 00c7 02000000 60002100 96…`
- golden-1222 idx 44692（t=931.98，71B）：`9c01ba853d8a b3 0035 02000000 60002100 16 c4e3…`
- 我方 live 22:42:51.500（141B，place=136）：param 槽 `88000000` ＝ spawn id，非 golden 形。
- u16 A=96 / u16 B=33 語義未證 → **INFERRED**（兩個 ORIG 樣本皆拜師對白）。

## 測試

- `TestSendNpcDialogOpenGoldenParam`（新）：live open 路徑送出的 9c01/b3 幀 param 槽必須為 `60 00 21 00`。
- `TestGolden169NpcDialog` / `TestGolden169NpcDialogShort`：既有 byte-exact golden 測試（不改，全綠）。
