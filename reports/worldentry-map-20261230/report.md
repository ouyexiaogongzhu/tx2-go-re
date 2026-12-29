# Lane ⑥ worldentry-src-map：ORIG 世界入口調用鏈 vs Go 死碼逐項映射

- 日期：2026-12-30｜branch：`proto/worldentry-map`（worktree wt-wemap，base `829e6eb` = proto/integrate-wave4）
- 性質：**只分析＋提案，不落生產碼**（生產碼改動只在 proposal.md）
- Gate：`CF gate: worldentry-src-map count=0 opposing=false`（無前例，屬新問題）
- 台帳：支持 pk-9054fe78（stall-rca：world bundle wire 完整但 client 唔入世界）＋ pk-effa311b（eid 證偽）＋ Vincent 交接 §10
- 源碼證據合規（契約⑮）：ORIG = `extract/decompiled/*.c` 內嵌偽代碼（tw2106serverc）；Go = tx2-go-re 源碼。未引用 1.9.1／14.4.1／dial。

## 1. ORIG 世界入口完整調用鏈（偽代碼實測）

```
client C3 select
 └─ protocol.ParseSelectCharacter (0x804b80)          hex→GBK 名解析
 └─ (*Server).onSelectCharacter (0x966180, 23 行)      無條件 tail-call ↓
 └─ (*Server).selectCharacter (0x9661e0, 1985 行)
     ├─ 重入防護（sess+0xd8）→ 已入世界則僅 log
     ├─ [env] BuildLeaveAoIBatch→rawSendQuiet 清場（TW2 env 開關控）
     ├─ rawSendQuiet 3B 探針 0x0500｜worldGet＋playerGrid.clientReset
     ├─ allocAvatarID｜store.FindCharacter
     ├─ BuildCreateBasePlayer → rawSend                 wire 0x06
     ├─ BuildSpaceData → rawSend                        wire 0x08
     ├─ sendWorldTimeForSpace（BuildSpaceDataTod）      wire 0x08
     ├─ BuildCellPlayerAttrStream＋BuildCellPlayerHeaderV → rawSend   wire 0x07
     ├─ store.EnsureAvatar｜bwRound3｜avupSetSelfAnchor
     └─ closure func4 排程：delay=EnvIntMin(cfg,12,0,0)s
         ├─ delay≤0 → 即刻行           wire 見下方 func4
         └─ delay>0 → afterFunc(delay×1e6)
 └─ selectCharacter.func4 (0x969d40, closure)
     ├─ BuildLoginStatus(1,6,…) → rawSend               wire 0x80 flag=6
     ├─ afterEnterForcedPosition(sess)                  ← 無條件調用（§10 核實）
     ├─ [g_1974320] aoiEnter(sess)                      ← flag 控
     └─ log（訊息隨 g_19744f8 分支）
 └─ (*Server).afterEnterForcedPosition (0x988e20, 75 行)
     ├─ if g_19744f8 == 0 → 僅 Logger.Info 後 return    ← 全塊總閘
     ├─ 座標 (0,0,0) 回退預設 glob g_100f5c0/g_100f9a8/g_100f548
     ├─ if g_19744f9 != 0 → aoiSpaceBoot(sess)          ← 二級 flag
     └─ sendForcedPositionSelf(sess, -1)                ← 過縘後無條件
 └─ (*Server).aoiSpaceBoot (0x989560)                    全映像僅 1 個 caller（=上述）
     └─ envStrCfg(mapname) → BuildSpaceData(g_19744fc,…) → rawSend   wire 0x08
 └─ (*Server).sendForcedPositionSelf (0x9898e0)
     ├─ allocAvatarID｜座標零值回退同上
     ├─ BuildForcedPosition(eid, x*?, y, z f32, dir0, methodSel=-1)  wire 0x34（ciID("forcedPosition", glob 0x34)）
     └─ chanWrap → rawSend
```

### Flag 語義（證偽分支答案）
- `g_19744f8` = forcedPosition 區塊總閘（0 → 只 log）。ORIG live 探針（D11，pk 記錄於
  Go `server_login.go` autoEnterAfterCreate 註釋）實測 **ORIG 預設流量無 0x34 forcedPosition**，
  即 ORIG 部署（VM cluster.ini env knobs off）下 `g_19744f8=0`。
- `g_19744f9` = aoiSpaceBoot 二級閘（僅控 0x08 spaceData 補送，唔控 forcedPosition）。
- Go 對應語義：`s.forcedPosID`（types.go:293，env `TW2_FORCED_POS_ID`）＝methodID knob；
  `TW2_DAK_FPOS_SPACE`／`TW2_AOI_FPOS_SCAN*`（server_space.go:189-229）＝fpos 掃描路徑 env。
  **Go 無 g_19744f8/g_19744f9 的直接等價縘**——Go 用「乾脆唔調用」表達 ORIG 的 flag-off 狀態。

## 2. 「ORIG 做、Go 唔做」清單（兩側 file:line）

| # | 步驟 | ORIG（偽代碼） | Go 生產路徑 | Go 等價物狀態 |
|---|------|----------------|-------------|---------------|
| W1 | selectCharacter 無條件調 afterEnterForcedPosition | func4 0x969d40（`selectCharacter.func4.c`） | `server_login.go:2898` autoEnterAfterCreate **唔調** | `server_core.go:1697` 已完整實現（BuildForcedPosition 36B＋forcedPosID knob），**零生產呼叫者＝死碼** |
| W2 | aoiSpaceBoot 補送 0x08 spaceData | 0x989560（`aoiSpaceBoot.c`，flag g_19744f9） | 無調用 | `server_space.go:416` **stub**（只 Signal+++log，唔送 wire） |
| W3 | sendForcedPositionSelf 送 0x34 | 0x9898e0（`sendForcedPositionSelf.c`，arg=-1→座標回退＋allocAvatarID） | 無調用 | `server_sync.go:1521` **stub**（送 BuildUpdateEntity 0x12，wire 形錯）；真正 decompile-verified 版 `server_space.go:238` sendForcedPositionSelfID 僅 `server_space.go:229`（TW2_DAK_FPOS_SCAN 路徑）調用 |
| W4 | func4 先送 0080 flag=6 再 afterEnter | func4 0x969d40 | Go bundle（`server_login.go:2989+`）順序：0005→0006→0008×2→0007→0080 flag6，**無 0x34** | 部分等價（flag6 有送）；缺 0x34＝flag-off 對等 |
| W5 | 座標零值回退預設 glob（兩函數都有） | 0x988e20／0x9898e0 | `server_login.go:2565-2577` G4 birthplace 回退（selectCharacterImpl 內，唔喺 forcedPos 路徑） | 等價意義存在但位置不同 |

### 死碼論裁定（照契約記）
- **削弱但唔推翻**：ORIG 調用鏈確實無條件行到 afterEnterForcedPosition（§10 正確），但函數體
  受 `g_19744f8` 縘；ORIG live 預設部署 flag=0 → 實際 wire 無 0x34／無二級 0x08。
  Go 唔調用＝**行為上同 ORIG flag-off 對等**，唔係缺入口步驟。
- **真正嘅 Go 缺陷**係 W2/W3 兩個 stub：一旦 env 開（重現 flag-on 部署，或 stall 修復需要
  0x34 錨帧實驗），Go 冇任何路徑可以送出 ORIG 形狀嘅 0x34（sendForcedPositionSelf wire 形錯、
  aoiSpaceBoot 冇 wire）。stall-rca（pk-9054fe78）嘅「A 毒幀時序」分支若要驗證 0x34 錨帧假說，
  現行 Go 碼做唔到。
- sess=46995 needle 實測：`reports/w2-20261230/gate_sessions_summary.log:344-363`，
  rx=143 凍結、tx 升至 921，01:24:26 斷線（account="v" selected="江南·流雲渡"）—
  與「client 唔入世界」症狀一致，本 lane 不改判 pk-effa311b。

## 3. 預測：lane ⑤ ORIG 實玩 pcap 應見到嘅 op 序列

ORIG 預設部署（env knobs off，g_19744f8=0）：

| 序 | op | 內容 | 來源 |
|----|----|------|------|
| 1 | 0x82 | 3B 0x0500 探針／或 leaveAoI 清場（env 控，可能無） | selectCharacter 0x9661e0 |
| 2 | 0x06 | createBasePlayer（eid, type=4） | 0x9661e0 |
| 3 | 0x08 | spaceData 93B | 0x9661e0 |
| 4 | 0x08 | SpaceDataTod 22B | sendWorldTimeForSpace |
| 5 | 0x07 | CellPlayerHeaderV＋attrStream | 0x9661e0 |
| 6 | 0x80 | loginStatus flag=6（func4） | 0x969d40 |
| —  | **0x34** | **預測唔出現**（g_19744f8=0） | 0x988e20 縘 |
| —  | 二級 0x08 | **預測唔出現**（無 aoiSpaceBoot 補送） | 0x989560 |

若 pcap 實測 **見到 0x34**：代表該部署 g_19744f8=1（flag-on），死碼論升級為「Go 缺入口步驟」，
proposal §P1 即升級為必修。呢個係 lane ⑤ 最有判決力嘅一個觀察點。

## 4. 證據契約四欄
- **支持**：pk-9054fe78（stall-rca）＋pk-effa311b（eid 證偽）＋交接 §10（ORIG 無條件調用）；
  偽代碼 func4.c／afterEnterForcedPosition.c 實測吻合 §10。
- **矛盾**：ORIG flag 縘 g_19744f8 實測存在（0x988e20 首分支）；Go autoEnterAfterCreate 註釋引
  D11 live probe「ORIG 預設無 0x34」——Go 唔調用可能係刻意 flag-off 對等，唔一定係缺陷。
- **證偽**：W2/W3 stub 實測（server_space.go:416、server_sync.go:1521 wire 形錯）→
  「Go 有等價實現」論被證偽：等價物存在（server_core.go:1697、server_space.go:238）但無入口。
  flag 語義已查：g_19744f9 只控 aoiSpaceBoot，唔控 forcedPosition（縘係 g_19744f8）。
- **反例**：NOT_RUN（無實機重放；本 lane 純源碼分析）。

## 5. 映射圖（ORIG↔Go file:line）

| ORIG addr | ORIG 偽代碼檔（extract/decompiled/） | Go file:line | Go 狀態 |
|-----------|--------------------------------------|--------------|---------|
| 0x804b80 | protocol--ParseSelectCharacter.c | internal/protocol/parse.go:176 | 實現 |
| 0x966180 | server--__*Server.onSelectCharacter.c | internal/server/server_login.go:2359 | 實現 |
| 0x9661e0 | server--__*Server.selectCharacter.c | internal/server/server_login.go:2412 (selectCharacterImpl) | 實現（burst 形狀對 golden） |
| 0x96a220 | …selectCharacter.func1.c | （重入 guard 分散於 2465-2491） | 對等 |
| 0x969d40 | …selectCharacter.func4.c | internal/server/server_login.go:2898 (autoEnterAfterCreate) | 對等（缺 W1 調用） |
| 0x988e20 | server--__*Server.afterEnterForcedPosition.c | internal/server/server_core.go:1697 | **死碼（完整實現、零調用）** |
| 0x989560 | server--__*Server.aoiSpaceBoot.c | internal/server/server_space.go:416 | **stub、零調用** |
| 0x9898e0 | server--__*Server.sendForcedPositionSelf.c | internal/server/server_sync.go:1521 | **stub（wire 形錯）、零調用** |
| — | （ORIG 冇獨立檔） | internal/server/server_space.go:238 (sendForcedPositionSelfID) | decompile-verified 但僅 fpos-scan 路徑 |

## 6. NOT_RUN
- 實機 pcap 驗證（lane ⑤ 產出後對照 §3 表）
- flag-on 部署重現（cluster.ini env 開啟後 ORIG 實玩 0x34 觀察）
- 0x34 錨帧對 stall client 嘅修復效果實測
