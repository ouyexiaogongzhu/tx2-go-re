#!/usr/bin/env bash
# Lane 82 version-stamp-build: verify deployed binaries against a
# build-manifest.json (sha256 per file); --live also checks the running
# process image via /proc/<pid>/exe (pgrep per service).
# Usage: scripts/verify-deploy.sh <manifest-or-bindir> [--live]
set -euo pipefail
LIVE=0; TARGET=""
for a in "$@"; do
	case "$a" in
		--live) LIVE=1 ;;
		*) TARGET="$a" ;;
	esac
done
[ -n "$TARGET" ] || { echo "usage: verify-deploy.sh <manifest-or-bindir> [--live]"; exit 2; }
[ -d "$TARGET" ] && TARGET="$TARGET/build-manifest.json"
[ -f "$TARGET" ] || { echo "FAIL manifest not found: $TARGET"; exit 1; }
BINDIR="$(dirname "$TARGET")"

FAIL=0
while IFS='|' read -r name want; do
	got="$(sha256sum "$BINDIR/$name" 2>/dev/null | cut -d' ' -f1 || true)"
	if [ "$got" = "$want" ]; then
		echo "PASS file $name"
	else
		echo "FAIL file $name (manifest=$want bin=${got:-missing})"; FAIL=1
	fi
	if [ "$LIVE" = 1 ]; then
		pid="$(pgrep -x "$name" | head -1 || true)"
		if [ -z "$pid" ]; then
			echo "FAIL live $name (not running)"; FAIL=1
		else
			exe="$(readlink "/proc/$pid/exe")"
			live="$(sha256sum "$exe" 2>/dev/null | cut -d' ' -f1 || true)"
			if [ "$live" = "$want" ]; then
				echo "PASS live $name pid=$pid"
			else
				echo "FAIL live $name pid=$pid (manifest=$want live=${live:-unreadable})"; FAIL=1
			fi
		fi
	fi
done < <(python3 - "$TARGET" <<'PY'
import json, sys
for b in json.load(open(sys.argv[1]))["binaries"]:
    print(f'{b["file"]}|{b["sha256"]}')
PY
)
if [ "$FAIL" = 0 ]; then echo "VERIFY: PASS"; else echo "VERIFY: FAIL"; exit 1; fi
