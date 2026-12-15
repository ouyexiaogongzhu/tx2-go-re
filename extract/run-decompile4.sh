#!/bin/bash
cd /home/vincent/rea-work/tx2-go-re/extract
BIN=be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45
STORE=/home/vincent/rea-work/tx2-go-re/.zword
LOG=decompile4.log
ok=0; fail=0
{ echo "# server space subsystem decompile round 4A (zword 0.2.2) $(date -u +%FT%TZ)"; } > $LOG
while read -r sym; do
  [ -z "$sym" ] && continue
  short=${sym#tx2/internal/}
  pkg=${short%%.*}; rest=${short#*.}
  mangled=$(echo "$rest" | sed 's/(/__/g; s/)//g')
  out=decompiled/${pkg}--${mangled}.c
  if /home/vincent/bin/zword decompile --store $STORE $BIN "$sym" > "$out" 2>>$LOG; then
    if head -c1 "$out" | grep -q '{'; then ok=$((ok+1)); else fail=$((fail+1)); echo "BAD $sym" >> $LOG; rm -f "$out"; fi
  else
    fail=$((fail+1)); echo "FAIL $sym" >> $LOG; rm -f "$out"
  fi
done < symbols4-run.txt
echo "# done ok=$ok fail=$fail" >> $LOG
echo PROTOCOL_DECOMPILE_DONE >> $LOG
