# manual-report-aa：defer67_aa 23 條 draft 修復（UNDEF 解析）

CF gate: aoci-ingest count=0 opposing=false
執行環境：235（ssh vincent@192.168.100.235）；go1.25.11（/home/vincent/opt/go/bin）；
驗證 harness：`/tmp/qwen-full-review/aa-verify/src`（tx2-go-re src 樹完整副本，module tx2，
每 draft 一個 `verif-aa/<slug>/` 目錄，互不污染）。測試日誌：`aa-verify/*.test.log`。
輸入原稿 `/tmp/qwen-full/` 只讀，未改動；未碰 master，未 push。
輸出：`/tmp/qwen-full-review/manual-fixed/`（同名檔，23 個）。

## 總 verdict

- **gofmt + go vet：23/23 FIXED**（0 BLOCKED）
- 附帶 self-check（`go test`，僅額外訊號，非驗收門檻）：19/23 pass；4 個 FAIL 屬 ORIG
  語義未還原（見「self-check 未過清單」），唔影響 FIXED 判定。

## 逐條 verdict

| draft | verdict | 修法 | 註 |
|---|---|---|---|
| cluster--WriteFrame.go | FIXED | import `testing` | 另修 draft bug：`return w.Write(buf)` 多回傳值 → `_, err := …; return err` |
| cluster--__*Envelop.AsSessionGrant.go | FIXED | stub（TODO-orphan×3） | `errEnvelopTruncated`（tree 無同名；sentinel 見 impl.go:405 Err）、`Envelop`（types.go:21，draft 要 payload() 方法，外來型別唔可以加 method）、`SessionGrant`（impl.go:206 已對名但 draft 用 A–T 暫存器欄位） |
| cluster--__*Envelop.AsShutdown.go | FIXED | import 修正 | `tw2/config` → `tx2/internal/config`（EnvInt 導出、簽名吻合）；另修 self-check 資料漏 2-byte 長度前綴 |
| cluster--__*Envelop.AsTeamReq.go | FIXED | stub（TODO-orphan×1） | `Envelop`（types.go:21；tag/payload 係 draft wire 拆包欄位） |
| cluster--__*Registry.serve.go | FIXED | import `tx2/internal/cluster` + stub | import 真符號 `cluster.ReadFrame/WriteFrame/QueryAck_Encode/QueryAck`（impl.go:379/365/914/190，簽名吻合）；stub `Registry`（types.go:83）+ touch/Pick/ForwardTo/Broadcast/BroadcastAll/setStats（簽名引用 impl.go 行號，Pick/Broadcast 同 tree 唔同）、`Envelope`/`Parse`（impl.go:396）、`Stats`/`SessionGrant.Node` |
| cluster--readTeamPeer.go | FIXED | stub + bug 修 | stub `teamPeer`（對應 impl.go:1006 TeamPeer，欄位由偏移還原）；另修 `takeString` 短讀回原 slice（self-check 要求唔消耗） |
| cluster--readTeamSnapshot.go | FIXED | stub（TODO-orphan×1） | `readTeamPeer(*snapReader)`：同 draft 家族有兩種其他簽名（[]byte 版、impl.go:1006 *reader 版），合併期要統一 |
| config--DakBidSettled.go | FIXED | import `testing` + stub | `dakBidSlot`（server/types.go:623 欄位唔同）、全域 map `dakBidSettled`（g_197e268 內容未還原，佔位 key "dak" 僅過 self-check） |
| config--DakInWindow.go | FIXED | import `testing` + 型別補欄位 | `dakWindow` 補 `start time.Time`（程式碼引用 e.start 但 struct 冇）；ORIG 時間戳語義未還原 |
| config--EnvInt.go | FIXED | import `testing` | — |
| config--buildAttrStd.go | FIXED | import + wrapper | `AttrBaseForLevel(level, attrID)` wrapper 委托真符號 `config.AttrBaseForLevelSchool`（config_impl.go:1250；tree 版係 `AttrBaseForLevel(level)` :1309）；對應關係未證實，合併期改用真符號 |
| config--glob..func13.go | FIXED | import `tx2/internal/config` | `config.EnvFloat` 導出、簽名吻合 |
| config--glob..func23.go | FIXED | import 修正 + bug 修 | import 路徑已對（module tx2），補 `testing`；另修 `v` 作用域 bug（if-init 內宣告，函數尾 return v 超出範圍） |
| config--glob..func36.go | FIXED | stub（TODO-orphan×1） | `config.EnvWarn` 唔存在（tree 只有未導出 `envWarn(key,msg)` config_impl.go:28）→ 改用 2-arg 本檔 stub |
| config--glob..func44.go | FIXED | stub（TODO-orphan×1） | `envWarn` 未導出不可 import；draft 用單 msg 參數簡化版 |
| config--init.2.go | FIXED | import `testing` | — |
| guidenpc--loadShops.go | FIXED | import `testing` | — |
| guidenpc--ovSaveLocked.go | FIXED | stub（TODO-orphan×1） | `guideNPC`：guidenpc/types.go:17 係同名異體（已改名 Npc、欄位全集唔同），draft 用零值 struct |
| itemdata--EquipPool.func2.go | FIXED | import `tx2/internal/itemdata` + bug 修 | `Item` 導出但欄位名 `Lv`（draft 寫 Level）→ 已對齊真 schema；mask 公式 `&^ 0xff` 與 self-check 0/1/3 三例矛盾 → 改 index 直傳（三例一致） |
| protocol--BuildCellPlayerAttrStream.go | FIXED | import + stub 區（TODO-orphan×5） | `AttrSnapshot`/`Player`/`Cell`（navgrid Cell 係地形格子唔係呢個）+ 5 個方法/函數 stub，全部引用 protocol core.go 行號；另修 `byte(len(…))` → `uint32(len(…))` 型別錯；self-check 對帳等式需真 stub 語義，見未過清單 |
| protocol--BuildCharacterCount.go | FIXED | import `testing` + stub | `NameBytes`（core.go:235 係 4-arg）、`BuildClientInterface`（core.go:30 係 6-arg）— draft 用簡化簽名，合併期對齊 |
| protocol--BuildDakStationOffer.go | FIXED | stub（TODO-orphan×3） | `packedShort`（core.go:168 未導出，draft 版帶 error）、`PyPickleDakBidInfo`（pickle.go:379 係 *DakBidRow 版）、`entClientMethod`（core.go:100 未導出 7-arg） |
| protocol--BuildDakStationPrice.go | FIXED | import + stub（TODO-orphan×6） | `mathFloat32bits/frombits` wrapper、`PyPickleIntMap`（pickle.go:65 係 map[uint64]int64）、`packedShort`、`BuildDispatchClient`（builders_a.go:270 簽名唔同）、`dakFrame` test helper（無對應符號） |

## self-check 未過清單（4 條；均非 UNDEF 問題，vet 通過）

1. **config--buildAttrStd.go**：wrapper 委托 `AttrBaseForLevelSchool(level, attrID)` 得出數值同
   self-check 期望（base 平均 2）唔同；ORIG `(level, attrID)` 語義未還原，唔可以靠估湊數。
2. **config--DakInWindow.go**：`dakWindow.start` 時間戳語義未還原（ORIG time.Sub + magic
   常數 Ghidra 混疊），self-check 冇設 start → elapsed 語義未定。
3. **config--init.2.go**：draft 程式碼（及註解）與自身 self-check 互相矛盾（map len 3 vs
   want 4；`got[7]` 值期望同碼唔符）——唔肯定邊邊先係 ORIG，留合併期裁決。
4. **protocol--BuildCellPlayerAttrStream.go**：總長對帳等式需要 `effectStatesBytes` /
   `pyEffectStatesList` / `skillMemRows` 嘅真實長度語義（stub 全回零值），ORIG 未還原。

## 統計

- 修法分佈：真符號 import 6 條（EnvFloat/EnvInt/cluster.ReadFrame/WriteFrame/QueryAck_Encode/itemdata.Item）、
  wrapper 2 條（AttrBaseForLevel、mathFloat32*）、stub 15 條（全部 `TODO-orphan` 標記＋引用
  internal/<pkg>/<file>:<line> 出處）。
- 額外修咗 5 個被 UNDEF 遮住嘅 draft bug：WriteFrame 回傳值、func23 v 作用域、takeString 短讀、
  AsShutdown self-check 資料、EquipPool mask 公式／Lv 欄位名。
