# Lane 82 version-stamp-build：全套 binary 版本戳＋build-all＋部署驗證

CF gate: version-stamp-build count=0 opposing=false（無前例，屬新問題）
台帳：pk-ba9e09f0（部署缺口實錄）、pk-efb53323（修復批部署實核）

## 問題

服務行獨立 binary（bin/tw2cluster、tw2gate、tw2map、tw2dbmgr、tw2game、tw2chat、tw2team 共 7 條），
歷次「部署」只換 supervisor，binary 本體無版本憑據；startup manifest 的
`git_commit=unknown`（`src/internal/obs/manifest.go` vcsInfo() 讀 debug.ReadBuildInfo()
的 vcs.revision，但 buildvcs 從未櫻記）。

## buildvcs 失因（實測鑑別，2026-12-30）

| 樹 | build | `go version -m` vcs 行 |
|---|---|---|
| worktree `tx2-go-re-wt-vsb`（`.git` 是**檔案**） | `-buildvcs=true` BUILD_OK | 無任何 vcs 行 |
| 主 checkout `tx2-go-re`（`.git` 是**目錄**） | `-buildvcs=true` OK | vcs.revision=435a070… vcs.time=… vcs.modified=true |

同一 go 1.26.0、git 2.53.0、GOFLAGS 皆空。**結論：Go buildvcs 只認 `.git` 目錄；
git worktree 的 `.git` 是檔案，先天不滿足，換乾淨樹也救不了。**原判（不靠 buildvcs）成立，無 CORRECTION。

## 實現（ponytail 最小）

1. `src/internal/obs/manifest.go`：加兩個 link-time var `BuildCommit`/`BuildDirty`；
   `vcsInfo()` 先讀 ldflags var（BuildCommit 非空即用，BuildDirty 可選），空則 fallback
   ReadBuildInfo（原行為不動）。無新抽象、無設定項。
2. `src/internal/obs/manifest_stamp_test.go`：戳優先級單測（有戳蓋 ReadBuildInfo；清空後不殘留）——PASS。
3. `scripts/build-all.sh`：一鍵 build 7 binary，`-ldflags "-X tx2/internal/obs.BuildCommit=<sha12>
   -X tx2/internal/obs.BuildDirty=<true|false>"`，寫 `bin/build-manifest.json`
   （每 binary file/sha256/commit/dirty/build_ts＋頂層 commit/dirty/build_ts）。bash -n 過、實跑過。
4. `scripts/verify-deploy.sh`：對 manifest 逐 binary sha256 比對 bin/ 實檔；`--live` 加比對
   `/proc/<pid>/exe`（pgrep 每服務）；每項一行 PASS/FAIL，全過 exit 0。

## 實測證據

- ldflags 戳 manifest 實樣（probe binary 跑 obs.Build().JSON()）：
  ```
  有戳：{"run_id":"unknown","build_id":"5dcdb623d4c0","git_commit":"4bfc4f777ce9","dirty_state":"true",…}
  無戳：{"…","git_commit":"unknown","dirty_state":"unknown",…}   ← 今日監控批看到的現象
  ```
- build-all.sh 實跑：7 binary 落 `bin/`＋build-manifest.json（commit=4bfc4f777ce9 dirty=true）。
- verify-deploy.sh file 模式：**7/7 PASS**。
- verify-deploy.sh --live 對今日在線服務（235 pids 103008/103120/103194/103062/103393/103443/103475）：
  file 7/7 PASS，live **7/7 FAIL**——在線 7 條 process image 與新 build 全部 sha 不符，
  正面證實 pk-ba9e09f0 的部署缺口（在線係舊 build，且此前無任何自動比對機制）。

## 後綴 vs 版本戳＋manifest 驗證（直接回答）

**建議版本戳＋manifest 驗證，不用檔名後綴。**
- 檔名後綴（tw2gate-b82a238）破壞固定路徑：cluster.ini／supervisor／tx2ops.py 都寫死 `./bin/tw2gate`，
  每次部署要改 config＋launch 指令，改動面大且引入「config 與實檔不同步」的新缺口。
- manifest＋sha256＋/proc/exe 比對已覆蓋同一風險（檔案級＋process 級身份），零 config 改動；
  版本資訊本來就在 startup manifest 的 git_commit 欄，只是此前無人供數。

## 部署 SOP（此後）

1. worktree 內 `scripts/build-all.sh`；
2. 拷 `bin/`（7 binary＋build-manifest.json）到服務目錄；
3. 服務目錄 `scripts/verify-deploy.sh <服務bin目錄> --live` → 7/7 PASS 才算部署完成。

## NOT_RUN / 限制

- 未在真實部署流程（supervisor 重啟）驗證——契約禁止動在線服務；live FAIL 7/7 是預期的真實狀態。
- verify-deploy.sh 未處理一服務多實例（只比 pgrep 第一個 pid）；目前部署每服務單實例，夠用。
- build-all.sh 未串 go vet/test（Makefile `make gate` 已有，不重複）。
