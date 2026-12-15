#!/usr/bin/env bash
# tx2 Go server recovery — full extraction pipeline
# Runs on 235. Output: ~/rea-work/tx2-go-re/extract/
set -u
ROOT=/home/vincent/rea-work/tx2-go-re
BIN=/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin
GORESOM=/tmp/goresym/GoReSym
ZW=/home/vincent/bin/zword
STORE=$ROOT/.zword
mkdir -p $ROOT/extract $ROOT/tools $ROOT/docs $ROOT/src
cd $ROOT

EXES="tw2cluster tw2gate tw2map tw2server tw2dbmgr tw2gm tw2ctl tw2chat tw2mini tw2team tw2native tw2actcode tw2actcodeq"
# tw2game.exe too if present
[ -f $BIN/tw2game.exe ] && EXES="$EXES tw2game"

for name in $EXES; do
  exe=$BIN/$name.exe
  [ -f "$exe" ] || { echo "SKIP $name (no exe)"; continue; }
  echo "=== $name ==="

  # 1. GoReSym types
  if [ ! -s extract/types-$name.json ]; then
    timeout 600 $GORESOM -t "$exe" > extract/types-$name.json 2>extract/types-$name.err
    echo "goresym: $(wc -c < extract/types-$name.json) bytes"
  fi

  # 2. zword sweep (prepare + run all)
  SID=$($ZW sweep-prepare --store $STORE "$exe" 2>/dev/null | python3 -c 'import json,sys; print(json.load(sys.stdin)["sweep_id"])')
  BID=$($ZW sweep-prepare --store $STORE "$exe" 2>/dev/null | python3 -c 'import json,sys; print(json.load(sys.stdin)["binary_id"])')
  echo "sweep_id=$SID binary_id=$BID"
  echo "$name $BID $SID" >> extract/sweep-ids.txt
  timeout 900 $ZW sweep-run --all --store $STORE $BID $SID > extract/sweeprun-$name.json 2>&1
  echo "sweep done: $(python3 -c "import json;d=json.load(open('extract/sweeprun-$name.json'));p=d.get('progress',{});print(f\"published={d.get('published')} cand={p.get('candidate_count')}\")" 2>/dev/null || echo parse-fail)"

  # 3. symbol dump (tx2/* only, paginated)
  python3 - "$BID" "$SID" "$name" <<'PYEOF'
import subprocess, json, sys
BID, SID, name = sys.argv[1], sys.argv[2], sys.argv[3]
names, off = [], 0
while off < 40000:
    r = subprocess.run(['/home/vincent/bin/zword','sweep-page','--store','/home/vincent/rea-work/tx2-go-re/.zword','--offset',str(off),'--limit','128',BID,SID],capture_output=True,text=True)
    try: d = json.loads(r.stdout)
    except: break
    rows = d.get('entries', [])
    if not rows: break
    for row in rows:
        n = (row.get('candidate') or {}).get('name','')
        if n: names.append(n)
    off += len(rows)
tx2 = sorted(set(n for n in names if n.startswith('tx2/') or n.startswith('internal/')))
open(f'/home/vincent/rea-work/tx2-go-re/extract/symbols-{name}.txt','w').write('\n'.join(tx2))
print(f'{name}: {len(names)} candidates, {len(tx2)} tx2 symbols')
PYEOF
done
echo "=== EXTRACTION COMPLETE ==="
ls -lh $ROOT/extract/ | head -45