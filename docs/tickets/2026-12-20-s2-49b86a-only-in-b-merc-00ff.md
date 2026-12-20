# Divergence [s2-49b86a]: merc/00ff (only_in_B)

- 生成: tools/ticket_pipeline.py census @ 2026-12-20T16:01:30
- inputs: A=capture/orig-live-20261218/orig_shop_world_entry.log B=evidence/49b86a/replay-full-20261220.log
- pipeline run: label=s2-49b86a

## 現象
frmcmp census: A=capture/orig-live-20261218/orig_shop_world_entry.log (688 frames)  B=evidence/49b86a/replay-full-20261220.log (1412 frames)
- `merc/00ff`: A=0  B=1  → **only_in_B**
- sample frame: `00ff00000009865d000084b106b1a5`

## 嫌疑
- src/internal/miniclient/session.go:120 — frames carrying IE 00ff
- src/internal/miniclient/types.go:25 — frames carrying IE 00ff
- src/internal/protocol/golden169b_test.go:34 — frames carrying IE 00ff
- src/internal/protocol/golden169_test.go:62 — frames carrying IE 00ff
- src/internal/protocol/ccp_modes_test.go:184 — frames carrying IE 00ff
- src/internal/protocol/ccp_golden_test.go:45 — frames carrying IE 00ff
- src/internal/protocol/wire_spec_test.go:424 — frames carrying IE 00ff
- src/internal/server/server_login.go:160 — frames carrying IE 00ff
- src/internal/session/types.go:18 — frames carrying IE 00ff

## 建議修法
<!-- triager fills in -->

ticket-sha256: 864955e48b2b
