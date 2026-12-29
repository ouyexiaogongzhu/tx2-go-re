# OBS triage pack：run=obs-6bb39c6c keyword=entry_decision

產生時間：2026-12-26T16:04:10Z

## L2 facts 匹配行
### facts-obs-6bb39c6c.jsonl
（檔案不存在：run/facts-obs-6bb39c6c.jsonl）

### facts-ent-obs-6bb39c6c.jsonl
{"action_id":"127.0.0.1:53688","attempt_id":"","character_ref":"d7ad3578bf43","decision":"deny","event":"entry_decision","event_seq":2,"reason":"no_char","session_epoch":1,"session_id":"127.0.0.1:53688"}

## L1 framelog 匹配行
### framelog-obs-6bb39c6c.log

## cluster log 匹配行
### cluster-manual-obs-6bb39c6c.log

## 後續查詢
- Jaeger：http://127.0.0.1:16686/trace?service=tx2-tw2gate
- L3：python3 tools/obs_diag.py --run-id obs-6bb39c6c run/test-obs-6bb39c6c.json（go test -json 輸出檔）
