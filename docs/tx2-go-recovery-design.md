# tx2 Go 服務端源碼還原 — 設計文檔

日期：2026-12-15　執行：Hermes 主線　目標機：235（~/rea-work/tx2-go-re/）

## Intent

把 tw2106serverc-v1.1（14 個 Windows PE32+ Go 1.18.10 二進制，module `tx2`）還原成
**可在 Ubuntu 編譯運行的 Go 源碼樹**：`go build` 通過、`tw2cluster run` 起全服務、
真 tw2.exe 客戶端可連線（單機 127.0.0.1）。同時作為 MAP 平台 P7 RE 面的第一個實測項目。

## Goals

- Ubuntu（235）上 `GOOS=linux go build ./...` 零錯誤；`tw2cluster run` 拉起全部服務（端口 32200-32800、GM 8081）
- bot2 E2E：login→選角→進世界（bw1441 上已證明的 3.16s 路徑）在還原服務端上復現
- Wire protocol 與 Windows 原版位元組一致（dual-run diff：同賬號同狀態，比對客戶端下行流）
- MAP 平台：14 artifacts 已註冊；findings＝協議表/類型表/boot set；源碼入 git

## Non-goals

- 不追求與原始源碼位元組一致（還原＝行為＋類型＋符號，不還原注釋/格式/變數名奇偶）
- 不做多區集群擴展（server.ini 單機定義為準）
- actcodeq/mini/team/native/actcode 等外圍 exe：boot set 證明需要前不還原

## Constraints

- Go 1.18.10 語義（BuildInfo 實測）；DB＝modernc.org/sqlite（純 Go 零 cgo）
- 一切產物在 235 `~/rea-work/tx2-go-re/`；183 只協調
- zword store：`~/rea-work/tx2-go-re/.zword`；GoReSym 輸出 /tmp/goresym-*.json → 移入 repo
- Vincent 驗收：實機畫面/日誌證據，非日誌全綠

## 已驗證的還原資產（2026-12-15 實測）

| 資產 | 狀態 |
|---|---|
| GoReSym -t tw2gate.exe | ✅ 48,877 類型 / **10,677 結構體→完整 Go 定義**（字段名＋類型＋JSON tag）；protocol 61、server 396、store 258 |
| BuildInfo | ✅ Go 1.18.10、module `tx2`、main `tx2/cmd/tw2gate`、deps：modernc sqlite（bigfft 佐證）、go-isatty、x/text |
| zword sweep tw2gate | ✅ 12,155 函數 / 12.3s / 0 失敗；2,763 個 tx2/internal/* 符號（server 821、protocol 169、config 103、store 85、aoi 15、gmMux 32） |
| zword sweep tw2server/tw2map/tw2native | ✅ 已跑（sweep-ids.txt） |
| 核心包結構 | ✅ `protocol.BaseAppPacket{Kind,Flags,MsgID,HasSeq,Seq,AckCount,Acks,BodyEnd...}`、`boatdata.Npc{...json tags}` |
| data/schema.sql | ✅ SQLite schema 盤上明文（store 包直接参照） |
| Boot 架構 | ✅ `tw2cluster.exe run`＝監管器 spawn 各服務；`tw2ctl.exe stop`；一鍵托管.bat 實測 |
| MAP 平台 | ✅ 項目 tx2-go-server-re（50a616be）、14/14 artifacts、PM API :8090 |

## Approaches

**A. 機械還原（選用）**：GoReSym `Reconstructed` → types.go（腳本生成，近零成本）；
zword 偽代碼 → 函數體，逐包還原，protocol 先行動（169 個 Build* 函數＝公式化緩衝組裝）。
保真度最高：821 個 server 方法全數保留、wire 位元組一致。代價：Go 寄存器 ABI 偽代碼需逐函數核對——
用 protocol golden test（還原函數輸出 vs Windows 原版實際位元組）兜底。

**B. 行為重寫**：Wine 跑原版、抓全流量、對照既有 tx2 RE 文檔（mercury wire format 等）重寫乾淨 Go。
代碼最乾淨，但只還原可觀察行為；821 方法靠行為逆推工程量巨大；store/config 內部丟失。否決。

**C. A＋逃生門（實際執行形态）**：機械還為主，偽代碼garbage的函數（間接調用過深、運行時反射）手寫重寫，
標注 `// recovered: hand`。

## 源碼樹布局（還原目標）

```
tx2/                      (go.mod: module tx2, go 1.18)
├── cmd/tw2{cluster,gate,map,server,dbmgr,gm,ctl,...}/main.go
└── internal/
    ├── protocol/          (61 structs + 169 Build* 函數 = wire format)
    ├── server/            (396 structs + 821 方法 = 遊戲邏輯)
    ├── store/             (258 structs + 85 方法, schema.sql 參照)
    ├── config/            (103 函數, server.ini/ports.xml 對照)
    ├── aoi/               (15 函數)
    └── {boatdata,itemdata,skilldata,questdata,guidenpc,worldclock,itemrepair,actcode,cluster,proxy,console}/
```

## 還原流水線（ponytail：一個腳本，不造框架）

1. `extract.sh`：GoReSym -t ×14 → types JSON；zword sweep ×14 → 符號清單
2. `stitch.py`：GoReSym JSON → internal/*/types.go（按包命名空間去重、剔stdlib）
3. 函數體：zword decompile JSON → agent 轉 Go（逐包；protocol 先行）
4. golden test：還原 Build* 輸出 vs 原版位元組（Wine 跑原版或既有抓包）

## 風險（Review Focus）

- zword "assumed arguments" 誤讀寄存器 ABI → protocol golden test 兜底
- 剥 tx2/ 前綴後結構體重名（protocol.Npc vs server.Npc）→ stitch.py 按包命名空間
- account.xml 暗示賬號存儲可能非 SQLite（store 後端待 phase 6 核實）
- Go 1.18 vs 現代工具鏈：go.mod 標 1.18，用現代 toolchain 構建（向後兼容）
- Wine vs native 行為漂移：dual-run 只比客戶端下行流、同賬號同狀態

## 驗收（Vincent 標準）

1. Ubuntu 上 `tw2cluster run` 全服務起、端口聽、GM 8081 瀏覽器打開
2. 真 tw2.exe 客戶端（Wine/VM）連線進世界——截圖
3. bot2 E2E 日誌 + dual-run wire diff 報告
## Boot set (Task 2, 2026-12-15)

- 入口: `tw2cluster.exe run` (一鍵托管.bat); 停: tw2ctl.exe stop
- ports.xml: login=32200 baseapp=32201 update=0 gm=8081 registry=32210 db=32220; maps: space1=江南:32301 space2=...每 map 独立 port
- server.ini: 16 區服語行 (region idx flags 名稱 loginAddr baseAddr ?, e.g. 北京 1 1 满江红 127.0.0.1:32200 ×3)
- cluster 包 = gossip mesh: Node{handshake,Probe,pingLoop,readLoop,reconnectLoop,handleDown}, Envelop{Hello,Probe,ProbeAck,SvcChange}, ReadFrame/WriteFrame/Dial/Parse
- 14 exe ↔ service: tw2server(遊戲邏輯) tw2gate(閘道) tw2map(地圖/space) tw2dbmgr(DB) tw2cluster(監管) tw2ctl(控制) tw2gm tw2chat tw2team tw2mini tw2actcode(+q) tw2game tw2native
- DB: modernc.org/sqlite (pure-Go, 零 cgo) + data/schema.sql
