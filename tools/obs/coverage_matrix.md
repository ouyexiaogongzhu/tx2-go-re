# T10 coverage matrix (baseline, 2026-12-29 21:54)

服務｜svclib｜span 點（file:line）｜Jaeger trace｜fact writer｜blackbox
| tx2-tw2dbmgr | no | src/internal/remotedb/wire.go:547 ? | yes(1) | yes | off(unset) |
| tx2-tw2gate | no | src/internal/server/server_stall.go:264 game.stall_op<br>src/internal/server/server_gameplay.go:366 persist.role_save<br>src/internal/server/server_login.go:36 session.auth<br>src/internal/server/server_login.go:1207 game.ie_op<br>src/internal/server/server_login.go:2415 session.enter_world | yes(1) | yes | off(unset) |
| tx2-tw2map | no | src/internal/server/server_stall.go:264 game.stall_op<br>src/internal/server/server_gameplay.go:366 persist.role_save<br>src/internal/server/server_login.go:36 session.auth<br>src/internal/server/server_login.go:1207 game.ie_op<br>src/internal/server/server_login.go:2415 session.enter_world | no | yes | off(unset) |
| tx2-tw2game | no | src/internal/server/server_stall.go:264 game.stall_op<br>src/internal/server/server_gameplay.go:366 persist.role_save<br>src/internal/server/server_login.go:36 session.auth<br>src/internal/server/server_login.go:1207 game.ie_op<br>src/internal/server/server_login.go:2415 session.enter_world | no | yes | off(unset) |
| tx2-tw2chat | no | src/internal/cluster/impl.go:1314 cluster.ping | no | GAP(no writer) | off(unset) |
| tx2-tw2team | no | src/internal/cluster/impl.go:1314 cluster.ping | no | GAP(no writer) | off(unset) |
| tx2-tw2cluster | no | src/internal/cluster/impl.go:1314 cluster.ping | no | GAP(no writer) | off(unset) |
| tx2-tw2actcode | no | src/internal/cluster/impl.go:1314 cluster.ping | no | GAP(no writer) | off(unset) |
| tx2-tw2actcodeq | no | src/cmd/tw2actcodeq/main.go:49 svc.boot | no | GAP(no writer) | off(unset) |
| tx2-tw2gm | no | src/internal/cluster/impl.go:1314 cluster.ping | no | GAP(no writer) | off(unset) |
| tx2-tw2mini | no | src/internal/cluster/impl.go:1314 cluster.ping | no | GAP(no writer) | off(unset) |
| tx2-tw2native | no | src/internal/cluster/impl.go:1314 cluster.ping | no | GAP(no writer) | off(unset) |
| tx2-tw2ctl | no | src/internal/cluster/impl.go:1314 cluster.ping | no | GAP(no writer) | off(unset) |
| tx2-tw2server | no | src/internal/server/server_stall.go:264 game.stall_op<br>src/internal/server/server_gameplay.go:366 persist.role_save<br>src/internal/server/server_login.go:36 session.auth<br>src/internal/server/server_login.go:1207 game.ie_op<br>src/internal/server/server_login.go:2415 session.enter_world | no | yes | off(unset) |

基線覆蓋率：span site＋Jaeger trace 雙訊號齊先計 1；fact 缺口如實記，唔冒充覆蓋。
