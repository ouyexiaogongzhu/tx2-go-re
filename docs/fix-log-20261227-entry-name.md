# fix-log 2026-12-27 — world-entry 回放 0007 名字（fix/entry-name @30f87b4）

## 症狀
選角「江南·流雲渡」（DB characters id=11, account=v）進世界後，客戶端模型顯示
golden 擷取角名字「顶顶顶顶地方」。

## 根因
`docHasHead=true` 時（cluster log `entryReplay: loaded 729 frames from
data/statics/golden1222-entry.json`），入口 burst 的 0007 createCellPlayer 由
golden 資產逐位元組回放（server_login.go entryReplay 迴圈 ch=0 分支），幀內
[namelen u8][name GBK] 是擷取角的 `0c b6a5b6a5b6a5b6a5b5d8b7bd`。既有
`replaySelfIdentityRewrite`（同檔）只改寫 0xd3/0xd6/0xd7 自我身份帳，0007 不在
fire 清單；合成路徑的 `protocol.BuildCellPlayerFrame`（帶 `Name: e.Name`）在
docHasHead 時不執行。

## 0007 回放幀欄位實測（golden1222-entry.json 唯一 ch=0 0007 幀，625B）
```
[00][07][len u16be=026d][body 621B]
body: [spaceID u32=1][vehicleID=0][6×f32 pos][attr blob]
      → doc[191]=namelen u8 (0x0c)
        doc[192..203]=name GBK「顶顶顶顶地方」
        doc[204..624]=421B pickle tail
```
（註：0007 是 mercFrame 形，無 eid u32；0xd3/0xd6/0xd7 才有 eid==2 欄。）

## 修復（最小 diff）
- `server_login.go` `replaySelfIdentityRewrite`：doc[1]==0x07 時先走新增
  `replayCCPNameRewrite`。
- 新增 `replayCCPNameRewrite`：只抽換 doc[191..] 的 [namelen][name GBK] 為
  live 身份（`protocol.NameBytes(e.NameHex,…)`，與 d3 同欄位來源），信封 len
  u16be 重算；head/attr/pickle tail 逐位元組保留。gate：幀長==nameAt+1+nl+421
  且內嵌名字==擷取角 GBK，否則原樣回放（其他 0007 形不受影響）。
- level/attr 維持 golden（非本回報缺陷；attr blob 為 ORIG 擷取原值，改動需另
  有 decomp 依據，未動）。

## 測試
- 新 `entry_ccp_name_test.go`：
  `TestEntryReplay0007CarriesLiveName`（紅→綠：資產 0007 幀經 rewrite 後
  name=「江南·流雲渡」GBK `bdadc4cfa1a4c1f7eb85b6c9`、tail/head 逐位元組
  不變、len 重算）、`TestEntryReplay0007WithoutLiveNameStaysVerbatim`。
- `go build ./...` OK。
- `go test ./internal/server -count=1`：僅既存 `TestCheckBoatsLoopBodyGolden`
  紅（基線 30f87b4 即紅，與本修無關）。
- 未跑：真實客戶端進世界 E2E（需 cluster 重啟授權，未做）。

## 風險
- 偏移 191/尾長 421 綁定現行 golden1222-entry.json 資產形；gate 不符時安靜回
  退原樣回放（不會打壞幀，但換資產需複核偏移）。
- 等級/屬性仍顯示 golden 值（lv70 vitals），與 live 角不一致時屬已知未修項。
