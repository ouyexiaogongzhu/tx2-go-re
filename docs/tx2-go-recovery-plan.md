# tx2 Go 服務端源碼還原 — 實施計劃

> **For agentic workers:** REQUIRED SUB-SKILL: 函數體還原用 superpowers:executing-plans；轉譯核對用 ponytail（最小改動、不造框架）。
> 設計文檔：`docs/tx2-go-recovery-design.md`。產物根：235 `~/rea-work/tx2-go-re/`。

**Goal:** tw2106serverc-v1.1（14 個 Win PE Go 1.18.10 二進制）→ Ubuntu 可編譯運行的 Go 源碼樹，真客戶端可連。

**Architecture:** GoReSym 類型（10,677 結構體已還原）→ types.go 腳本生成；zword 全量反編譯 → 函數體逐包 agent 還原（protocol 169 Build* 先行）；golden test 對 Windows 原版位元組兜底。

**Tech Stack:** GoReSym v3.4.1、zword 0.2.2、Go 1.18 語義（現代 toolchain 構建）、modernc.org/sqlite、MAP PM API :8090。

---

### Task 1: 全量提取（機械，背景跑）

**Files:**
- Create: `~/rea-work/tx2-go-re/extract.sh`
- Output: `extract/types-<name>.json` ×14、`extract/sweep-<name>.txt` ×14、`extract/symbols-<name>.txt` ×14

- [x] GoReSym -t ×14（tw2server 28MB 最慢，預留 5min/個）
- [x] zword sweep-prepare + sweep-run --all ×14（gate/server/map/native 已跑，補其余 10 個）
- [x] 每二進制 dump tx2/* 符號清單（sweep-page 分頁，limit≤128）
- [x] 驗收：14×3 文件齊、每個 types JSON >1MB

### Task 2: Boot set 判定

**Files:**
- Read: tw2cluster.exe zword decompile（main.main + run）
- Output: `docs/boot-set.md`

- [x] 反編譯 tw2cluster main → 它 spawn 哪些服务、順序、命令行參數
- [x] 對照 server.ini/ports.xml/data/*.xml → 最小可玩 boot set（預測：cluster+gate+map+server+dbmgr+gm）
- [x] 驗收：boot-set.md 列出進程×端口×依賴

### Task 3: 源碼樹 scaffold + Go 工具鏈

**Files:**
- Create: `src/go.mod`（module tx2, go 1.18）、`src/cmd/tw2*/`、`src/internal/*/`
- 235 裝 Go（user-local tarball ~/opt/go，免 root）

- [x] go mod init；目錄 internal/{protocol,server,store,config,aoi,boatdata,itemdata,skilldata,questdata,guidenpc,worldclock,itemrepair,actcode,cluster,proxy,console}/
- [x] go build 空樹通過

### Task 4: types.go 生成（stitch.py）

**Files:**
- Create: `tools/stitch.py`
- Output: `src/internal/<pkg>/types.go` ×16

- [x] GoReSym JSON → 按包命名空間去重、剥 `pkg.` 前綴（同包）、跨包引用保留＋import、剔 stdlib
- [x] 每包 types.go 生成；`go vet ./internal/protocol` 通過
- [x] 驗收：16 包 types.go、protocol 包含 BaseAppPacket 等 61 結構體、零重名衝突

### Task 5: protocol 包函數體（169 Build*）＋ golden test

**Files:**
- Create: `src/internal/protocol/builders.go`、`src/internal/protocol/golden_test.go`
- Reference: zword decompile `tx2/internal/protocol.Build*`；Windows 原版下行位元組（Wine 跑或既有抓包）

- [ ] zword 逐函數 decompile → Go（公式化：buffer append 序列；字段序＝GoReSym 結構體字段序）
- [ ] golden test：BuildLoginReply/BuildCreateEntity/BuildEnterAoI 輸出 vs 原版位元組
- [ ] 驗收：protocol 包編譯＋golden 綠

### Task 6: config + store

- [x] config 103 函數（server.ini/ports.xml/rate_mul.xml 對照默认值）
- [x] store 85 方法 vs data/schema.sql；核實賬號后端（account.xml vs SQLite）
- [x] 驗收：store 開 schema.sql 建庫成功

### Task 7: server 包（821 方法，按子系統分批）

- [ ] 批次：login/session → aoi/enter → quest → combat → chat → gm(gmMux 32) → mob/monster
- [ ] 每批：zword 體 → Go＋冒煙（構造出預期包）
- [ ] 驗收：server 包編譯

### Task 8: cmd mains + cluster 監管器

- [x] tw2cluster run 循環（spawn/監督）、tw2ctl stop、各 cmd main（thin）
- [x] 驗收：Ubuntu 上 `./tw2cluster run` 全服務起、端口聽、GM 8081 響應

### Task 9: E2E 驗證（Vincent 驗收標準）

- [ ] bot2 login→選角→進世界（bw1441 已證 3.16s 路徑）
- [ ] 真 tw2.exe 客戶端連線截圖
- [ ] dual-run wire diff：Windows 原版 vs Ubuntu 還原版，同賬號下行流位元組比對報告
- [ ] 驗收：截圖＋diff 報告

### Task 10: 知識落地

- [x] MAP findings：BaseAppPacket 布局、MsgID 表、boot set、類型計數
- [x] ContextForge project-knowledge-create（≥1 條/任務）
- [x] 源碼 git commit（235 ~/rea-work/tx2-go-re/src）

---

## 執行模式（Vincent 指示 12-15）

背景執行、不報中間過程、僅在需要用戶參與（憑證/裁決/驗收）時打斷。
里程碑報告點：Task 1+4 完成（types 生成）、Task 5（protocol golden 綠）、Task 8（Ubuntu 跑起）、Task 9（E2E 截圖）。

---

## 12-17 進度備註（checkbox 更新）

- Task 1-4,6,8,10：✅ 完成（提取/boot-set/scaffold/types.go/config+store/cluster 監管/知識落地）
- Task 5：🔶 protocol Build* 大部分 port＋golden test（ccp_golden 等）有，但 169 Build* 冇全覆蓋 golden
- Task 7：🔶 server 包(login/aoi/quest/combat/chat/gm/mob)經 zword-port A/B/C＋rounds 大致完成；殘＝143/192 GM sig-inferred stub＋其他 sig-inferred body（forget/bot 淺）
- Task 9：🔶 E2E——bot/probe login→charlist→select→world entry trigger 通（C）；**殘＝真 tw2.exe 截圖驗收＋dual-run wire diff（Windows 原版 vs Ubuntu 位元組比對報告）**
- 計劃外新 gap：G13 0082 charlist 空名根因、G14 shop wire 格式、G15 channel 16 GM、G16 装备属性 GM（見 PROBLEMS.md）
