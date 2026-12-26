package server

// gmMapImgHandler 目录解析回归（fix/gm-mapimg，2026-12-27）：TW2_TERRAIN_RES
// 未设时旧逻辑解析 <TW2_ROOT>/res，但本部署资产在 <TW2_ROOT>/data/mapimg，
// E2E smoke 实测 /gm/mapimg/index.json 404。测试钉住：res 缺失时 fallback
// data/mapimg；env 指向存在的目录时行为不变。

import (
	"net/http/httptest"
	"os"
	"path/filepath"
	"testing"
)

func writeMapimgFixture(t *testing.T, dir string) {
	t.Helper()
	if err := os.MkdirAll(dir, 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(dir, "index.json"), []byte(`{"ok":true}`), 0o644); err != nil {
		t.Fatal(err)
	}
}

func TestGmMapImgHandlerFallsBackToDataMapimg(t *testing.T) {
	root := t.TempDir()
	writeMapimgFixture(t, filepath.Join(root, "data", "mapimg"))

	t.Setenv("TW2_TERRAIN_RES", "")
	t.Setenv("TW2_ROOT", root)

	w := httptest.NewRecorder()
	(&Server{}).gmMapImgHandler(w, httptest.NewRequest("GET", "/gm/mapimg/index.json", nil))
	if w.Code != 200 {
		t.Fatalf("code=%d body=%s", w.Code, w.Body.String())
	}
	if got := w.Body.String(); got != `{"ok":true}` {
		t.Fatalf("body=%q", got)
	}
}

func TestGmMapImgHandlerKeepsEnvDir(t *testing.T) {
	env := t.TempDir()
	writeMapimgFixture(t, env)

	t.Setenv("TW2_TERRAIN_RES", env)
	t.Setenv("TW2_ROOT", t.TempDir()) // 无 data/mapimg，不得误 fallback

	w := httptest.NewRecorder()
	(&Server{}).gmMapImgHandler(w, httptest.NewRequest("GET", "/gm/mapimg/index.json", nil))
	if w.Code != 200 {
		t.Fatalf("code=%d body=%s", w.Code, w.Body.String())
	}
}
