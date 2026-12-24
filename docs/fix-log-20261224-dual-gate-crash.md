# 修復日誌：0x460CB3 復發根因＝雙 gate 綁同一 32200（2026-12-24）

## 邏輯（根因）
- cluster.ini `[gate] enable=1` 令 tw2cluster 自帶一個 gate（日誌→tw2cluster-manual.log，[gate] 前綴）；
  運維另手動 nohup 起第二個 gate（日誌→gate.log）。兩進程同時綁 0.0.0.0:32200/32201，
  客戶端 UDP 包被核心分發到兩個 gate，各自以獨立會話狀態回幀 →
  客戶端收到兩條互相衝突的下行流 → 協議失步 → 0x460CB3（vector realloc UAF）。
- 17:05 與 17:28 兩次崩潰均發生在雙 gate 並存窗口；17:29:15 手動 gate 退場後
  17:49 探針即正常，反證成立。
- 診斷誤區備案：兩個 gate 日誌檔不同，只翻 gate.log 會漏掉 cluster gate 的
  entryReplay/aoiStorm 行（本案 5 個「缺失 createEntity」實為日誌檔切片不全的假象）。

## 數據（證據）
- tw2cluster-manual.log: `17:28:23.424 entryReplay: loaded 720 frames`（cluster gate 服務了同一會話）
- gate.log.1: 同時段 selectCharacter/createCellPlayer/發 幀行（手動 gate 也在處理同一 peer :52288）
- 17:49 單 gate 後探針 RX 733 幀、entryReplay 載入、無崩潰徵兆
- probe3 (17:53): RX 733、RX tail 正常、actcode disabled

## 修法
1. cluster.ini: `TW2_ACTCODE = off`（原 =0 改 =off，EnvNotOff 語義）
2. 廢除手動 gate 慣例：gate 一律由 cluster 拉起，日誌統一 tw2cluster-manual.log
3. 運維鐵律：**起 cluster 前確認無殘留 tw2gate；永遠不手動起 gate**

## 遺留
- 17:28 會話「5 個缺失 createEntity」需在單 gate 環境重測確認是否為日誌切片假象
- 手動 gate 17:29:15 退場原因未查（崩潰/被殺），單 gate 後不再相關
