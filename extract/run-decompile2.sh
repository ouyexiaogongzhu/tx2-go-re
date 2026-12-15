#!/bin/bash
# round-2 server decompile: zword decompile per symbol, JSON out
cd /home/vincent/rea-work/tx2-go-re/extract
BIN=be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45
STORE=/home/vincent/rea-work/tx2-go-re/.zword
LOG=decompile2.log
ok=0; fail=0
{ echo "# server decompile round 2 (zword 0.2.2, tw2server.exe, store .zword)"; echo "# job: round2 $(date -u +%FT%TZ)"; } > $LOG
while read -r sym; do
  [ -z "$sym" ] && continue
  # round-1 style name: strip pkg prefix, mangle parens
  short=${sym#tx2/internal/}
  pkg=${short%%.*}; rest=${short#*.}
  mangled=$(echo "$rest" | sed 's/(/__/g; s/)//g')
  out=decompiled/${pkg}--${mangled}.c
  if /home/vincent/bin/zword decompile --store $STORE $BIN "$sym" > "$out" 2>>$LOG; then
    if head -c1 "$out" | grep -q '{'; then ok=$((ok+1)); echo "$out" >> $LOG; else fail=$((fail+1)); echo "BAD $sym" >> $LOG; rm -f "$out"; fi
  else
    fail=$((fail+1)); echo "FAIL $sym" >> $LOG; rm -f "$out"
  fi
done < symbols2-server-clientpath.txt
echo "# done ok=$ok fail=$fail" >> $LOG
