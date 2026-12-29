# Proposal：Go 世界入口 0x34 forcedPosition 錨帧最小補丁草案（唔落地）

依據：report.md §2（W1-W3）。Ponytail 最小 diff 原則；生產碼 0 改動，本檔僅草案。

## 前提判決
- 預設部署（flag-off 對等）**唔需要**補 0x34：現狀行為同 ORIG 預設一致，改動反而偏離 golden。
- 補丁目的：提供 **env-gated 實驗開關**，等 stall-rca「A 毒幀時序」分支可以喺 Go 端重現
  ORIG flag-on 行為（0x34 錨帧），並修 W2/W3 兩個 wire 形錯嘅 stub。

## P1（核心，~10 行）：env gate + 一行調用
`internal/server/server_login.go` autoEnterAfterCreate 尾段（0080 flag6 emit 之後）加：

    // ORIG selectCharacter.func4 → afterEnterForcedPosition parity (0x988e20):
    // env TW2_ENTRY_FORCED_POS=1 reproduces the flag-on deployment (g_19744f8=1).
    if config.EnvBool("TW2_ENTRY_FORCED_POS", false) {
        s.afterEnterForcedPosition(e) // server_core.go:1697, currently dead
    }

- 複用現成死碼函數，唔新增 builder；methodID 沿用 `s.forcedPosID`（env `TW2_FORCED_POS_ID`，
  缺省 -1 → ciID("forcedPosition", 0x34)）。
- 預期 wire：36B BuildForcedPosition（u32 eid | u32 x*100 | u32 y | f32 z | dir3 f32=0），
  mercury op 0x34，送喺 0080 flag=6 之後（對齊 ORIG func4 順序）。

## P2（可選，~6 行）：sendForcedPositionSelf stub 修正
`internal/server/server_sync.go:1521` 現送 `BuildUpdateEntity(…,0x12,…)`（wire 形錯）。
建議改為委派 `s.sendForcedPositionSelfID(sess, uint32(e.WireEID), 0)`（server_space.go:238，
decompile-verified 36B 形）。若怕動共用 stub，最小做法係留 stub、喺 P1 註釋標明勿用。

## P3（唔建議而家做）：aoiSpaceBoot stub 補 0x08
ORIG 0x989560 送 BuildSpaceData(g_19744fc=space, envStrCfg mapname)。Go stub（server_space.go:416）
只 Signal++。要對等需 env 讀 space/map 兩個 knob＋一次 rawSend，~8 行。除非 lane ⑤ pcap
見到 ORIG flag-on 二級 0x08，否則 YAGNI 擱置。

## 驗收（落地時）
- `go build ./... && go vet ./internal/server/`；offline replay 金樣不變（唔開 env 時 diff=0）。
- 開 `TW2_ENTRY_FORCED_POS=1` 實測：gate log 應見 0x34 帧跟喺 0080 flag6 後。
- 判決點：lane ⑤ ORIG pcap 有無 0x34——有 → P1 由實驗開關升級為預設開；無 → 維持現狀。
