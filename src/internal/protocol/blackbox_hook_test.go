package protocol

import (
	"os"
	"strings"
	"testing"

	"tx2/internal/blackbox"
)

// 黑盒 hook：wire-gate 違規事件進 GlobalSession 環；note 只帶違規摘要
// 不帶幀 hex（frame[2:6] 是 channel key 原值，不得入黑盒）；observe 模式
// 不出快照檔、enforce 真丟幀才出。
func TestBBWireViolationHook(t *testing.T) {
	t.Setenv("TW2_BLACKBOX", "1")
	dir := t.TempDir()
	t.Setenv("TW2_BLACKBOX_DIR", dir)
	invented := []byte{0xf0, 0x0f, 0x01, 0x02, 0x03, 0x04, 0x99, 0x99, 0xaa, 0xbb}

	t.Run("observe", func(t *testing.T) {
		t.Setenv("TX2_WIRE_GATE", "observe")
		viols, mode := CheckOutbound(invented)
		if mode != GateObserve {
			t.Fatalf("mode=%s, want %s", mode, GateObserve)
		}
		if len(viols) == 0 {
			t.Skip("形庫未載入，無違規可觸發")
		}
		evs, ok := blackbox.Export(blackbox.GlobalSession)
		if !ok || len(evs) != 1 {
			t.Fatalf("GlobalSession 環事件=%d ok=%v, want 1", len(evs), ok)
		}
		ev := evs[0]
		if ev.Dir != "tx" || ev.Len != len(invented) || !ev.Key {
			t.Fatalf("event %+v", ev)
		}
		for _, leak := range []string{"aabb", "01020304"} {
			if strings.Contains(ev.Note, leak) {
				t.Fatalf("note 洩漏幀 hex %q: %s", leak, ev.Note)
			}
		}
		if !strings.Contains(ev.Note, "nearest=") {
			t.Fatalf("note 缺違規摘要: %s", ev.Note)
		}
		if ents, _ := os.ReadDir(dir); len(ents) != 0 {
			t.Fatalf("observe 模式不應出快照檔: %v", ents)
		}
	})

	t.Run("enforce", func(t *testing.T) {
		t.Setenv("TX2_WIRE_GATE", "enforce")
		if _, mode := CheckOutbound(invented); mode != GateEnforce {
			t.Fatalf("mode=%s", mode)
		}
		ents, err := os.ReadDir(dir)
		if err != nil || len(ents) != 1 {
			t.Fatalf("enforce 應出 1 份快照, got %v err=%v", ents, err)
		}
		if !strings.HasPrefix(ents[0].Name(), "bb-"+blackbox.GlobalSession+"-") {
			t.Fatalf("快照檔名: %s", ents[0].Name())
		}
	})

	blackbox.Release(blackbox.GlobalSession)
}
