#!/bin/bash
cd /home/vincent/rea-work/tx2-go-re/extract
STORE=/home/vincent/rea-work/tx2-go-re/.zword
LOG=decompile5a.log
ok=0; fail=0
{ echo "# round-5A cluster/selfcheck/itemdata/team/questdata/guidenpc/skilldata/aoi decompile (zword 0.2.2) $(date -u +%FT%TZ)"; } > $LOG
while IFS=$'\t' read -r sym bin fn; do
  [ -z "$sym" ] && continue
  if /home/vincent/bin/zword decompile --store $STORE "$bin" "$sym" > "$fn" 2>>$LOG; then
    if head -c1 "$fn" | grep -q '{'; then ok=$((ok+1)); echo "OK $sym" >> $LOG; else fail=$((fail+1)); echo "BAD $sym" >> $LOG; rm -f "$fn"; fi
  else
    fail=$((fail+1)); echo "FAIL $sym" >> $LOG; rm -f "$fn"
  fi
done < /tmp/r5a_todo.tsv
echo "# done ok=$ok fail=$fail" >> $LOG
echo "PROTOCOL_DECOMPILE_DONE" >> $LOG
tail -3 $LOG
