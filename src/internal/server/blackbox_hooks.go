// blackbox_hooks.go：OBS-L4 黑盒 hook（本票新增）。server_core.go 屬 L1
// 禁改，session 關聯事件只掛在允許檔（server_login.go／server_gameplay.go）
// 的規則違規點；wire-gate 丟幀在 internal/protocol 層另掛（session 不可得，
// 歸 GlobalSession 環）。
package server

import (
	"fmt"

	"tx2/internal/blackbox"
	"tx2/internal/session"
)

// bbID：黑盒 session id；Tag 未定（登入極早期）時退回 request id 仍有鍵。
func bbID(sess *session.Session) string {
	if sess == nil {
		return blackbox.GlobalSession
	}
	if t := sessTag(sess); t != "" {
		return t
	}
	return fmt.Sprintf("req-%d", sess.RequestID)
}

// bbRecordAnomaly：規則違規 hook 點共用——記事件＋匯出該 session 快照；
// 匯出失敗只 log 不 panic（OBS-L4）。
func bbRecordAnomaly(sess *session.Session, op, note string) {
	id := bbID(sess)
	ev := blackbox.Event{Op: op, Dir: "ev", Flags: "anomaly", Note: note}
	if sess != nil {
		ev.ReqID = sess.RequestID
	}
	blackbox.Record(id, ev)
	if _, err := blackbox.Snapshot(id, op); err != nil {
		slog.Printf("blackbox snapshot %s: %v", id, err)
	}
}
