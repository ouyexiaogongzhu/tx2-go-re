package main

import (
	"io"
	"net/http"
	"net/http/httptest"
	"strings"
	"sync"
	"testing"
)

// TestGMProxyRoutesForward covers the 9 ORIG gmMux routes that were missing
// from the standalone proxy (gm-parity-inventory.md §4A): each route must
// reach the backend with the same method/path/query and return the backend's
// JSON (not the UI page).
func TestGMProxyRoutesForward(t *testing.T) {
	cases := []struct {
		name   string
		method string
		path   string
		body   string
	}{
		{"scenemap", http.MethodGet, "/gm/api/scenemap?space=mon", ""},
		{"spawn_area", http.MethodPost, "/gm/api/spawn_area", `{"space":"mon"}`},
		{"spawned_patrol", http.MethodPost, "/gm/api/spawned/patrol", ""},
		{"spawned_rest", http.MethodPost, "/gm/api/spawned/rest", ""},
		{"spawned_batch", http.MethodPost, "/gm/api/spawned/batch", ""},
		{"spawned_route", http.MethodPost, "/gm/api/spawned/route", ""},
		{"spawned_snap_y", http.MethodPost, "/gm/api/spawned/snap_y", ""},
		{"ratemul", http.MethodGet, "/gm/api/ratemul", ""},
		{"npc_models", http.MethodGet, "/gm/api/npc/models", ""},
	}
	var (
		mu   sync.Mutex
		seen []map[string]string
	)
	backend := httptest.NewServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		b, _ := io.ReadAll(r.Body)
		mu.Lock()
		seen = append(seen, map[string]string{
			"method": r.Method, "path": r.URL.Path, "query": r.URL.RawQuery, "body": string(b),
		})
		mu.Unlock()
		w.Header().Set("Content-Type", "application/json")
		if r.URL.Path == "/gm/api/scenemap" {
			// gather shape: handleGatherList merges the named array key.
			_, _ = w.Write([]byte(`{"ok":true,"scenes":[{"space":"mon"}]}`))
			return
		}
		_, _ = w.Write([]byte(`{"ok":true}`))
	}))
	defer backend.Close()
	gms := newGmServer([]string{backend.Listener.Addr().String()})
	front := httptest.NewServer(gms.mux())
	defer front.Close()

	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			req, err := http.NewRequest(tc.method, front.URL+tc.path, strings.NewReader(tc.body))
			if err != nil {
				t.Fatal(err)
			}
			resp, err := http.DefaultClient.Do(req)
			if err != nil {
				t.Fatal(err)
			}
			defer resp.Body.Close()
			raw, _ := io.ReadAll(resp.Body)
			if resp.StatusCode == http.StatusNotFound {
				t.Fatalf("got 404 for %s", tc.path)
			}
			if ct := resp.Header.Get("Content-Type"); !strings.Contains(ct, "application/json") {
				t.Fatalf("content-type %q, want application/json; body %.120s", ct, raw)
			}
			path, query := tc.path, ""
			if i := strings.IndexByte(tc.path, '?'); i >= 0 {
				path, query = tc.path[:i], tc.path[i+1:]
			}
			mu.Lock()
			defer mu.Unlock()
			for _, hit := range seen {
				if hit["path"] != path || hit["method"] != tc.method || hit["query"] != query {
					continue
				}
				if tc.body != "" && hit["body"] != tc.body {
					t.Fatalf("backend body %q, want %q", hit["body"], tc.body)
				}
				if !strings.Contains(string(raw), `"ok"`) {
					t.Fatalf("response missing backend payload: %.120s", raw)
				}
				if tc.name == "scenemap" && !strings.Contains(string(raw), `"scenes"`) {
					t.Fatalf("scenemap gather response missing scenes array: %.120s", raw)
				}
				return
			}
			t.Fatalf("backend never saw %s %s (query %q); hits: %v", tc.method, path, query, seen)
		})
	}
}
