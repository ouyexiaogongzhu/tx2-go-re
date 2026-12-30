package server

import (
	"net/http"
	"net/http/httptest"
	"strings"
	"testing"
)

// TestGMTokenAuth: query ?token= and Authorization: Bearer must accept the
// exact TW2_GM_TOKEN value; wrong/missing token must hit the gate.
func TestGMTokenAuth(t *testing.T) {
	cases := []struct {
		name   string
		env    string
		query  string // ?token= value ("" = absent)
		bearer bool
		wantOK bool
	}{
		{"env-unset-passthrough", "", "", false, true},
		{"query-ok", "gmtoken123", "gmtoken123", false, true},
		{"query-wrong", "gmtoken123", "nope", false, false},
		{"query-missing", "gmtoken123", "", false, false},
		{"bearer-ok", "gmtoken123", "", true, true},
		{"mixedcase-query-ok", "GmToken123", "GmToken123", false, true},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			if tc.env == "" {
				t.Setenv("TW2_GM_TOKEN", "")
			} else {
				t.Setenv("TW2_GM_TOKEN", tc.env)
			}
			next := http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
				w.WriteHeader(http.StatusOK)
			})
			url := "/gm/api/audit"
			if tc.query != "" {
				url += "?token=" + tc.query
			}
			req := httptest.NewRequest("GET", url, nil)
			if tc.bearer {
				req.Header.Set("Authorization", "Bearer "+tc.env)
			}
			rec := httptest.NewRecorder()
			GMTokenAuth(next).ServeHTTP(rec, req)
			gotOK := rec.Code == http.StatusOK && !strings.Contains(rec.Body.String(), "gm token required")
			if gotOK != tc.wantOK {
				t.Fatalf("wantOK=%v got code=%d body=%s", tc.wantOK, rec.Code, rec.Body.String())
			}
			if !tc.wantOK && rec.Code != http.StatusUnauthorized {
				t.Fatalf("deny code = %d, want 401", rec.Code)
			}
		})
	}
}
