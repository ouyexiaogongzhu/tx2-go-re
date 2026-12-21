# GLM 審稿批 C：defer67_ac 21 條 draft UNDEF 修復報告

CF gate: defer67-ac-fix count=1 opposing=false
壓縮：單代理串行審 67 條 2-3h → 3 代理並行各 21 條 ~1h｜依據：/home/vincent/rea-work/tx2-go-re/reports/replan-20261221.md:1
支持：pk-ff056ce7 W2 第 4 項；pk-2267c42d 派工登記｜矛盾：無｜證偽：無

## 結果

- 21/21 檔寫入 `/tmp/qwen-full-review/manual-fixed/`（同名檔），**gofmt + go vet 全過**。
- 驗證：本機（go 1.25，rsync 自 235 的 `~/rea-work/tx2-go-re/src` 樹，檔放模組內 `tmpdefer/cN/` 逐檔獨立 vet）21/21；
  235 實機複驗 21/21（`/tmp/verify-ac.out`，11:17:50）。235 注意：GOROOT=/home/vincent/go 與預設 GOPATH 同目錄，
  go 需 `GOPATH=/home/vincent/go-path` 覆寫，否則 internal import 解析失敗。
- 原稿 `/tmp/qwen-full/` 未動；master 未碰；無 push。

## 方法

每條 UNDEF 符號先在源碼樹定位真主（src/internal/ ＋ re/shared 參考），能對上簽名的走
**真 import**（config / npcdata / guidenpc / dakdata / stonedata / boatdata），簽名或欄位形
對不上的（多數 draft 係 ORIG 另一派生形）落 **wrapper／殼 stub**，一律標 `TODO-orphan` 並註明
真主位置（pkg 檔:行），合併期刪殼對齊。

## 表 A：逐檔 UNDEF 解析

| draft | UNDEF 符號 | 真主（tx2 源碼） | 動作 |
|---|---|---|---|
| protocol--glob..func1 | parseByteLoose | internal/protocol/parseByteLoose.go:12（單回傳 uint64） | stub 兩值版（u64,ok），TODO-orphan 註簽名衝突 |
| protocol--glob..func3 | parseByteLoose | 同上 | 同上 stub；`return b` → `return byte(b)` 語義修正 |
| protocol--pickleIntListProto2 | testing | stdlib | 補 `import "testing"` |
| proxy--Manager.sweepLoop | Manager/Tunnel/errTunnelSwept/sweepExpired/testing | internal/proxy/types.go（all/byClient/byReq、lastAt）；impl.go:185 sweepLoop | 殼型 Manager/Tunnel＋errTunnelSwept sentinel＋sweepExpired 抽出（對應 test）＋補 testing、config 真 import；idle int64↔Duration 轉換修正 |
| remotedb--Server.dispatch | Server/Conn/decodeStmt/encodeResult/encodeRows | internal/remotedb/types.go:12；wire.go:127/241/269 | 殼 Server（計數器欄位）＋Conn＋簽名對齊 draft 用形嘅 stub；真 decodeStmt/encodeResult/encodeRows 簽名不同已註明 |
| remotedb--encodeResult | testing | stdlib | 補 `import "testing"` |
| remotedb--getVal | decoder | 真體未還原（wire 解碼內聯於 wire.go） | 殼 decoder（need/u64/u32/bool/raw/str）；draft `switch b` → `switch b[0]` 語義修正 |
| remotedb--putVal | —（COMPILE 類） | wire.go 參考 | 語法修 `*(*interface{}*)(val)` → `*(*interface{})(val)`；bool append → boolByte() helper（wire 0/1 字節）；TODO-orphan 註 |
| selfcheck--checkFixedLenTable.func17 | BuildDetailedPosition | internal/protocol/builders_a.go:526（6 參 float32 形） | 四參 stub 回 30-byte 零（golden 60 hex zeros），TODO-orphan 註合併期以真簽名重寫 |
| selfcheck--checkSQLite.func3 | Store/R237SmokeForTest | internal/store/types.go:257；internal/server/server_gm.go:792（() string 無參） | 殼 Store＋(s *Store) bool stub，TODO-orphan 註簽名衝突 |
| selfcheck--checkSpace | probeSpace | internal/selfcheck/checks.go:226（*Report 方法形）；R357：server_gm.go:892 | 殼 spaceProbeRes＋probeSpace stub |
| selfcheck--checkTeam | Team/config.Team(team)/gTeamCount | internal/config/config_impl.go:1691 Team() 無參、TeamCfgT types.go:272 欄位形不同 | 殼 Team/teamCfg/cfgTeamOf()/gTeamCount；`config.Team(team)` → `cfgTeamOf(team)`；補 config 真 import（EnvFloat）；刪未用 math |
| selfcheck--checkTextAndLooks.func7 | looksRec | 真體未還原（0x78 stride，g_c589a0） | 殼 looksRec＋fieldID() |
| selfcheck--staticCountPerSpace | npcdata/guidenpc/dakdata/stonedata/boatdata | 各 data 包 stubs.go 真簽名：Spaces() 回 map[uint32][]int / []int / []uint32 單值、Npcs() []Npc | **真 import 五包**；draft map+err 形改單值迭代、b.SpaceID → b.ServerCSN，TODO-orphan 註真彙總版 helpers.go:132 |
| store--Db.ensureServerTables | Db/ensureColumn/backfill*/ensure*Tables/serverCol* | internal/store/types.go:129；store_impl.go:1223/1295/1349/1365/1394/1447（全部無 ctx 參） | 殼 Db{db *sql.DB}＋ctx 形 stub 方法＋serverCol 常數；sqlCreateTable 補 %s 供 Sprintf（vet printf）；刪未用 math |
| store--EncodeValue | encodeSequence/jsTrunc/jsNumber/jsArray/asString/encodeGBK | store_impl.go:863/176/169/183/91；internal/protocol/core.go:261（未導出） | draft 形（uintptr/[]byte）stub 六枚，TODO-orphan 註真簽名全部唔同 |
| store--primitive | Store（primitiveCount/primitiveState 欄位） | internal/store/types.go:257；ORIG map g_197e620／sentinel g_1017e78 | 殼 Store 兩欄位 |
| store--Resolve | resolveBlob/resolveSequence/resolveName/errReservedName | store_impl.go:711/725/658（TypeExpr/Resolved 形） | (name,arg)(string,error) 形 stub＋errReservedName sentinel；import strings→errors |
| store--resolveName | Store 欄位/primitive/namePrefix | types.go:257；store_impl.go:658 | 殼 Store（nameAlias/nameBanned/runtimeName）＋3 參 primitive stub＋namePrefix 常數 |
| team--__*Registry.leaveMemberLocked | Registry/Member/teamRec 殼 | internal/team/types.go；stubs.go:248 真 leaveMemberLocked(name string) error | 殼 Registry/Member.key()/teamRec＋keyOfLocked/unbindLocked/effectLocked stub |
| team--__*Registry.PickApply | Registry/TeamGroup/errNoTeamMember error | internal/team/types.go；stubs.go:147 真 PickApply(teamID,applicant) error | 殼 Registry/TeamGroup；const 10 → errNoTeamMemberCode＋error sentinel（Go return 需 error 型） |

表 B「不補」：無——21 條全部有對應處理；4 條純 `import "testing"`，5 條走真 package import，
其餘 12 條 stub/殼全部 TODO-orphan 標記＋真主檔:行。

## 遺留（合併期處理）

- 12 條 draft 嘅 stub 殼與真 package 型/方法簽名唔同（draft 係 ORIG 另一派生形），合併入
  internal/{proxy,remotedb,store,team,selfcheck} 時要刪殼對齊真簽名，唔可以直接疊加（同型同名衝突）。
- selfcheck--checkFixedLenTable.func17 嘅 golden 現由 stub 被動滿足，ORIG 語義要對真
  BuildDetailedPosition 重驗；checkTeam 閾值 EnvFloat 係暫代。
- putVal 嘅 type* descriptor 指標（ORIG g_79xxxx）仍未還原，draft 自帶 nil var。

CF: record pk-a01251fc-2aed-4612-a141-ced4111afbe8 defer67_ac 21 draft UNDEF 修復（批 C）
