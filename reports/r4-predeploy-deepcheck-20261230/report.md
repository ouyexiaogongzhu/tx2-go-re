# Lane 65 r4-predeploy-deepcheck：parity 閘＋golden-registry 閘＋go vet（部署前深檢，零代碼改動）

CF gate: r4-predeploy-deepcheck count=1 opposing=false（pk-df6009c5 r4 五閘全綠部署候選）

- 樹：`~/rea-work/tx2-go-re-wt-r4` HEAD `c6a159b5`（r4 整合樹，未動）。全程零 tracked 檔改動：
  `git status --porcelain` 收尾僅兩個 untracked 目錄（`capture/golden-session-1222/` 唯讀複製的 frames.json、`run/parity-gate/` 閘輸出），無需 `git checkout --`。
- 五閘互補定位：r4 報告（lane 61）明記「本線五閘唔含 parity/golden-registry 閘、go vet 未跑」——本線補齊該三項。
- 離線約束：未掂 VM／主 checkout／wt-sbr／wt-srs／wt-svr，未重啟服務、未部署、未 push、未掂 protocol.json、未寫 CF/MCP。

## 1. 三閘結果（exit code 實測）

| 閘 | 入口（r3 前例 `reports/integrate-next-r3-20261230/report.md` §2） | exit | 結果 |
|----|------|------|------|
| parity | `make parity`（`Makefile:49`→`tools/parity_diff.py --out-dir run/parity-gate`＋`tools/parity_gate_check.py docs/parity.json run/parity-gate/parity.json`） | **0** | orig_total baseline=16585 fresh=16585 OK；matched baseline=2508 fresh=2538 OK；parity_metric baseline=0.8723 fresh=0.8828 OK；go_total 5708→11395 WARN(drift, not gated)。與 r3 跑值逐項一致（2538/0.8828） |
| golden-registry | `python3 tools/golden_registry_gate.py`（`tools/golden_registry_gate.py:21` main；SRC_REF `tools/golden_registry_gate.py:15`） | **0** | `OK: 181 families match the recomputed census of capture/golden-session-1222/analysis/frames.json (sha d8c16d73..., 72054 frames)`。frames.json 由 wt-int3 唯讀複製入本 worktree（untracked，無掂主 checkout），sha256 與 r3 pinned 值一致 `d8c16d73686a41b9…` |
| go vet | `cd src && GOWORK=off go vet ./...` | **0** | src 模組零投訴（見 §2） |

旁證（非本線三閘，如實記錄）：`tools/parity_gate.py`（framelog 對 protocol.json families 變體，`tools/parity_gate.py:22` main）存在但 r3 前例走 `make parity`，本線照前例，未跑該變體。

## 2. go vet 新舊投訴分野

- **src 模組（r4 合併熱區）**：exit 0，**0 投訴**（新舊皆零）。
- **tools/probe 模組**（`tools/probe/go.mod`，GOWORK=off vet）：exit 1，**33 條投訴**全部係 `fuzzgen/msg_*.go` self-assignment（如 `fuzzgen/msg_0004_set_game_time.go:37:2` … `fuzzgen/msg_b801_uplink.go:52:2`）。判 **HEAD 既有**：`git diff c0722e4..HEAD --stat -- tools/probe` 空（r4 四分支零觸碰 tools/probe），fuzzgen 最後改動 `d63ea60`／`719a203` 均早於本輪合併。**新改動引入投訴 = 0**。
- 倉庫根目錄 `go vet ./...` 結構性失敗（`pattern ./...: directory prefix . does not contain modules listed in go.work`）——根目錄無 go.mod，屬呼叫姿態問題非代碼投訴；有效範圍＝src＋tools/probe 兩模組。

## 3. 結論

三閘全綠（parity exit 0、golden-registry exit 0、src vet exit 0），無新投訴；部署候選資格不受質疑，**無 block**。

支持：pk-df6009c5（r4 五閘全綠 c6a159b5）＋pk-2c516e45＋pk-6e4af3f1
矛盾：無（三閘全數 exit 0）
證偽：閘工具存在且入口可跑，無 NOT_RUN
壓縮：30分 → 15分｜實測：閘定位＋frames 複製＋三閘＋報告 ~12 分
時間解剖：閘入口考古（r3 報告＋Makefile）~4 分、frames.json 唯讀複製＋sha 對照 ~1 分、parity 閘 ~3 分、golden 閘＋go vet ~2 分、報告＋commit ~2 分
TW2-RE-SWEEP: findings=81 via=contextforge kinds=address,format,key,patch,proto,struct
OLD-DIAL-REF: /home/vincent/rea-work/tx2/server-emu/bin/tx2_wire.py:478 MUX 欄序註釋
