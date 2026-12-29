# v7 marker 證據總表（T7 Step 4）

| marker_id | 結論 | 證據定位（錨點 file:line） |
|---|---|---|
| m01-spawn-order | resolved | `src/cmd/tw2cluster/supervisor.go:151` |
| m02-dialog-open-timing | resolved | `src/internal/dialogdb/dialogdb.go:62` |
| m03-gm-server-construct | resolved | `src/cmd/tw2gm/main.go:46` |
| m04-world-persist-knob | resolved | `src/internal/worldclock/clock.go:75` |
| m05-s1-variant-file | resolved | `src/cmd/svclib/svclib.go:75` |
| m06-gm-forward-write | resolved | `src/cmd/tw2gm/main.go:15` |
| m07-teamask-direction | resolved | `src/internal/cluster/impl.go:54` |
| m08-actcode-not-in-roster | resolved | `src/cmd/tw2cluster/supervisor.go:91` |
| m09-gjson-silent-load | resolved | `src/internal/itemdata/catalog.go:28` |
| m10-tlnavg-header-only | resolved | `src/internal/navgrid/navgrid_test.go:66` |

markers=10 resolved=10 unresolved=0 fileline_missing=0
