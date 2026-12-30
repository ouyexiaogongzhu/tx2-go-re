#!/usr/bin/env bash
# Lane 82 version-stamp-build: build the 7 service binaries with a link-time
# version stamp (git worktrees have no .git dir, so buildvcs never stamps) and
# write bin/build-manifest.json (file/sha256/commit/dirty/build_ts).
# Usage: scripts/build-all.sh
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
GO="${GO:-/home/vincent/go/bin/go}"
SERVICES="tw2cluster tw2gate tw2map tw2dbmgr tw2game tw2chat tw2team tw2actcode tw2gm"

COMMIT="$(git -C "$ROOT" rev-parse --short=12 HEAD)"
DIRTY=false
[ -n "$(git -C "$ROOT" status --porcelain --untracked-files=no)" ] && DIRTY=true
LDFLAGS="-X tx2/internal/obs.BuildCommit=$COMMIT -X tx2/internal/obs.BuildDirty=$DIRTY"
BUILD_TS="$(date -u +%Y-%m-%dT%H:%M:%SZ)"

mkdir -p "$ROOT/bin"
for svc in $SERVICES; do
	echo "build $svc (commit=$COMMIT dirty=$DIRTY)"
	"$GO" build -ldflags "$LDFLAGS" -o "$ROOT/bin/$svc" "$ROOT/src/cmd/$svc"
done

python3 - "$ROOT/bin" "$COMMIT" "$DIRTY" "$BUILD_TS" $SERVICES <<'PY'
import hashlib, json, pathlib, sys
bin_dir, commit, dirty, ts = sys.argv[1:5]
entries = []
for name in sys.argv[5:]:
    p = pathlib.Path(bin_dir) / name
    entries.append({"file": name, "sha256": hashlib.sha256(p.read_bytes()).hexdigest(),
                    "commit": commit, "dirty": dirty, "build_ts": ts})
out = pathlib.Path(bin_dir) / "build-manifest.json"
out.write_text(json.dumps({"commit": commit, "dirty": dirty, "build_ts": ts,
                           "binaries": entries}, indent=2) + "\n")
print(f"manifest: {out}")
PY
