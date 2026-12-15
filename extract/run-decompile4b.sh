#!/bin/bash
cd /home/vincent/rea-work/tx2-go-re/extract
BIN=be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45
STORE=/home/vincent/rea-work/tx2-go-re/.zword
LOG=decompile4b.log
ok=0; fail=0
{ echo "# round-4B GM/HTTP/diag/grid/terrain/worldclock/console/actcode decompile (zword 0.2.2, tw2server.exe) $(date -u +%FT%TZ)"; } > $LOG
while IFS=$'\t' read -r sym fn; do
  [ -z "$sym" ] && continue
  if /home/vincent/bin/zword decompile --store $STORE $BIN "$sym" > "$fn" 2>>$LOG; then
    if head -c1 "$fn" | grep -q '{'; then ok=$((ok+1)); echo "OK $sym" >> $LOG; else fail=$((fail+1)); echo "BAD $sym" >> $LOG; rm -f "$fn"; fi
  else
    fail=$((fail+1)); echo "FAIL $sym" >> $LOG; rm -f "$fn"
  fi
done < /tmp/r4b_todo.txt
echo "# done ok=$ok fail=$fail" >> $LOG
echo "PROTOCOL_DECOMPILE_DONE" >> $LOG
tail -3 $LOG
