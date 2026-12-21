#!/bin/sh
# Regression harness for the 2026-12-21 protocol panic fixes（批 B #7/#15/#23，
# 見 manual-report-ab.md「已發現但未改的 draft 內部 bug」三條，本次已修）。
# 從本池三份 draft + textenc harness stub 砌一個即棄 module 跑 in-file tests。
# 需要 go >= 1.21（min/max builtins）；離線友善（GOPROXY=off）。
set -e
export PATH="$HOME/opt/go/bin:$HOME/go/bin:$PATH"
DIR=$(mktemp -d /tmp/panicfix-harness.XXXX)
POOL=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$DIR/internal/textenc"
cat > "$DIR/go.mod" <<EOF
module tw2

go 1.22
EOF
cat > "$DIR/internal/textenc/textenc.go" <<'EOF'
package textenc

// harness stub：批 B 草稿假設的 textenc 介面。
// real：src/internal/textenc EncodeGBK(string) ([]byte, error)／DecodeGBK([]byte) string
// —— 併入 internal/protocol 時照 real 改 call site，stub 即棄。
func DecodeGBK(b []byte) string { return string(b) }

func EncodeGBK(b []byte) []byte { return b }
EOF
cp "$POOL/protocol--BuildLoginReply.go" "$DIR/zz_buildloginreply_test.go"
cp "$POOL/protocol--ParseConsignModify.go" "$DIR/zz_parseconsignmodify_test.go"
cp "$POOL/protocol--gbkishBytes.go" "$DIR/zz_gbkishbytes_test.go"
# go test 只收 *_test.go 的 Test 函式；draft 用普通 .go 名，copy 時加 _test 後綴。
cd "$DIR"
export GOPROXY=off
go vet ./...
go test -count=1 ./...
echo "PANICFIX-HARNESS PASS ($DIR)"
