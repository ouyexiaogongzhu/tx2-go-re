package main

import (
	"bytes"
	"io"
	"log"
	"net/http"
	"net/http/httptest"
	"testing"

	"tx2/internal/server"
)

// TestGMStatsAndLogRedaction covers the task #19 monitoring path: denied
// requests must surface as 401 (and count), forwarded POSTs count as
// commands, and the shared token must never appear in the access line.
func TestGMStatsAndLogRedaction(t *testing.T) {
	t.Setenv("TW2_GM_TOKEN", "gmtoken123")
	backend := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		if r.URL.Path == "/healthz" {
			_, _ = io.WriteString(w, "ok")
			return
		}
		_, _ = io.WriteString(w, `{"ok":true,"chars":[]}`)
	}))
	defer backend.Close()
	var buf bytes.Buffer
	gms := &gmServer{
		targets: []string{backend.Listener.Addr().String()},
		client:  backend.Client(),
		access:  log.New(&buf, "", 0),
	}
	h := gms.accessLog(server.GMTokenAuth(gms.mux()))
	srv := httptest.NewServer(h)
	defer srv.Close()

	// 1. no token → 401 deny, counted.
	resp, err := http.Get(srv.URL + "/gm/api/online")
	if err != nil {
		t.Fatal(err)
	}
	io.Copy(io.Discard, resp.Body)
	resp.Body.Close()
	if resp.StatusCode != http.StatusUnauthorized {
		t.Fatalf("deny status = %d, want 401", resp.StatusCode)
	}
	if gms.denied.Load() != 1 {
		t.Fatalf("denied counter = %d, want 1", gms.denied.Load())
	}

	// 2. token via query → 200, counted as request; token redacted in log.
	resp, err = http.Get(srv.URL + "/gm/api/online?token=gmtoken123")
	if err != nil {
		t.Fatal(err)
	}
	io.Copy(io.Discard, resp.Body)
	resp.Body.Close()
	if resp.StatusCode != http.StatusOK {
		t.Fatalf("allow status = %d, want 200", resp.StatusCode)
	}
	if buf.String() == "" || !bytes.Contains(buf.Bytes(), []byte("token=***")) {
		t.Fatalf("access log missing redacted token=***; got: %s", buf.String())
	}
	if bytes.Contains(buf.Bytes(), []byte("gmtoken123")) {
		t.Fatalf("access log leaked the shared token: %s", buf.String())
	}

	// 3. POST with token → counted as command.
	resp, err = http.Post(srv.URL+"/gm/api/give?token=gmtoken123", "application/json", bytes.NewBufferString(`{}`))
	if err != nil {
		t.Fatal(err)
	}
	io.Copy(io.Discard, resp.Body)
	resp.Body.Close()
	if gms.cmds.Load() != 1 {
		t.Fatalf("cmds counter = %d, want 1", gms.cmds.Load())
	}
	if gms.reqs.Load() != 3 {
		t.Fatalf("reqs counter = %d, want 3", gms.reqs.Load())
	}
}
