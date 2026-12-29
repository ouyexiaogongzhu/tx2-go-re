# Task③ 回歸閘（2026-12-20）：build + vet + test + parity_diff，fail-fast，一鍵 <3 分鐘。
# 用法：  cd /home/vincent/rea-work/tx2-go-re && make gate
# 日誌：  make gate > /home/vincent/rea-work/map-pm-api/make-gate-run.log 2>&1
#
# parity 步：python3 tools/parity_diff.py 重算 parity（psql 走 MAP_PM_PSQL 隧道到 183
# 的 map-pm-pg），輸出寫 run/parity-gate/，再同 docs/parity.json 基準比對；
# 基準檔本身唔會被覆寫。閘條件：orig_total 不變、matched 不跌、parity_metric 不跌；
# go_total 只警告唔閘（graph DB 重索引會令佢漂移：11482 -> 5708 已屬此類）。
#
# ticket 管道（2026-12-20）：任何 gate stage FAIL（build/vet/test/parity）或 parity
# metric 跌過閾值 → tools/ticket_pipeline.py 自動出 divergence ticket 到 docs/tickets/。

GO              ?= /home/vincent/go/bin/go
# staticcheck shells out to `go` — keep the go bin dir on PATH for recipes.
export PATH := $(PATH):/home/vincent/go/bin
SRC             := src
PARITY_TOOL     := tools/parity_diff.py
PARITY_CHECK    := tools/parity_gate_check.py
PARITY_BASELINE := docs/parity.json
PARITY_OUT      := run/parity-gate
TICKET_TOOL     := tools/ticket_pipeline.py

# parity_diff.py 預設 docker exec map-pm-pg（喺 183）；由 235 走 ssh 隧道。
MAP_PM_PSQL ?= ssh -o BatchMode=yes vincent@192.168.100.183 docker exec -i map-pm-pg psql -U postgres -d map_platform_dev -At
export MAP_PM_PSQL

.PHONY: gate build vet test parity tickets ticket-build ticket-vet ticket-test clean

gate:
	@echo "=== [1/4] go build ./... ==="
	@$(MAKE) --no-print-directory build   || { $(MAKE) --no-print-directory ticket-build;  echo "GATE: FAIL (build)";  exit 1; }
	@echo "=== [2/4] go vet ./... ==="
	@$(MAKE) --no-print-directory vet     || { $(MAKE) --no-print-directory ticket-vet;    echo "GATE: FAIL (vet)";    exit 1; }
	@echo "=== [3/4] go test ./... -count=1 -timeout 120s ==="
	@$(MAKE) --no-print-directory test    || { $(MAKE) --no-print-directory ticket-test;   echo "GATE: FAIL (test)";   exit 1; }
	@echo "=== [4/4] parity_diff vs docs/parity.json baseline ==="
	@$(MAKE) --no-print-directory parity  || { python3 $(TICKET_TOOL) gate --baseline $(PARITY_BASELINE) --fresh $(PARITY_OUT)/parity.json --out docs/tickets --label gate-fail --stage parity; echo "GATE: FAIL (parity)"; exit 1; }
	@echo "GATE: PASS (build OK, vet OK, test OK, parity OK vs docs/parity.json baseline)"

build:
	cd $(SRC) && $(GO) build ./...

vet:
	cd $(SRC) && $(GO) vet ./...

test:
	cd $(SRC) && $(GO) test ./... -count=1 -timeout 120s

parity:
	rm -rf $(PARITY_OUT) && mkdir -p $(PARITY_OUT)
	python3 $(PARITY_TOOL) --out-dir $(PARITY_OUT)
	python3 $(PARITY_CHECK) $(PARITY_BASELINE) $(PARITY_OUT)/parity.json

ticket-build ticket-vet ticket-test:
	python3 $(TICKET_TOOL) gate --baseline $(PARITY_BASELINE) --fresh $(PARITY_OUT)/parity.json --out docs/tickets --label gate-fail --stage $(@:ticket-%=%)

# divergence tickets straight from a fresh parity run (no gate needed)
tickets:
	python3 $(TICKET_TOOL) parity --baseline $(PARITY_BASELINE) --fresh $(PARITY_OUT)/parity.json --out docs/tickets --label parity

clean:
	rm -rf $(PARITY_OUT)

# T10 Step 9.6 (rev7): static analysis target — GC4 compatible, the gate
# targets above are untouched. lint = go vet (hard, whole tree) + staticcheck
# SA-class vs docs/lint-baseline.txt (new issues FAIL; the 11 legacy hits are
# decompile-port debt for a dedicated clearance ticket, not silently waived —
# the baseline file is the ledger). staticcheck reads src/staticcheck.conf.
STATICCHECK   ?= /home/vincent/go/bin/staticcheck
LINT_BASELINE := docs/lint-baseline.txt

.PHONY: lint
lint:
	@mkdir -p run
	@echo "=== [1/2] go vet ./... ==="
	@cd $(SRC) && $(GO) vet ./... || { echo "LINT: FAIL (vet)"; exit 1; }
	@echo "=== [2/2] staticcheck (SA-class) vs baseline ==="
	@cd $(SRC) && $(STATICCHECK) ./... > ../run/staticcheck.out 2>&1; true
	@total=$$(grep -c . run/staticcheck.out); \
	common=$$(grep -Fxf $(LINT_BASELINE) run/staticcheck.out | grep -c .); \
	new=$$((total - common)); \
	echo "lint_issues=$$total baseline=$$(grep -c . $(LINT_BASELINE)) new=$$new"; \
	if [ "$$new" -gt 0 ]; then \
		echo "LINT: FAIL (new staticcheck issues)"; grep -Fvxf $(LINT_BASELINE) run/staticcheck.out | head -5; exit 1; \
	fi; \
	echo "LINT: PASS (vet OK, staticcheck OK vs baseline)"

# T10 Step 9.7 (rev7): definition of done — one-shot machine-checkable list.
# Checks that don't exist yet report NOT_RUN and fail dod at delivery time
# (no silent skips); the check list itself lives in tools/obs/dod.py.
.PHONY: dod
dod:
	python3 tools/obs/dod.py
