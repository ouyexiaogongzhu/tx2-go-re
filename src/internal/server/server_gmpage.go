package server

// gm_ui.html — the ORIG tw2server.exe embed.FS file served by the /gm page
// handler (ORIG gmMux.func2: embed.FS.ReadFile("gm_ui.html") behind
// GMUIHTML@0x9facc0). Extracted byte-exact from the PE (188662 bytes,
// sha256 54f6b1640ada3c8e4497d06c7177408ee8d5c3fed27fc7e4d45f8f11cf940f3f)
// for lane gm-orig-fullreplica.

import (
	_ "embed"
	"net/http"
)

//go:embed gm_ui.html
var gmUIHTML []byte

// gmOrigPageHandler — ORIG gmMux.func2 (0xa02740): serve the embedded
// gm_ui.html with Content-Type "text/html; charset=utf-8" and
// Cache-Control "no-store"; embed read failure -> http.Error("ui missing", 500).
func gmOrigPageHandler(w http.ResponseWriter, r *http.Request) {
	if len(gmUIHTML) == 0 {
		http.Error(w, "ui missing", http.StatusInternalServerError)
		return
	}
	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	w.Header().Set("Cache-Control", "no-store")
	w.WriteHeader(http.StatusOK)
	_, _ = w.Write(gmUIHTML)
}
