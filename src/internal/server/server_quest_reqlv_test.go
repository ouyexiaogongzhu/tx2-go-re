package server

import (
	"slices"
	"testing"

	"tx2/internal/questdata"
)

// TestQuestAccept1301Lv1NotGated — player report (run/cluster-manual-1f59f0a
// .log 21:43:47: quest accept: level gate q=1301 req=10 lv=1): school:1301
// (云游 req_lv=10) shadowed quest:1301 (东海来客 req_lv=1) in the chain
// loader. With quest:* rows winning the local_id namespace, a lv-1
// character accepts 1301.
func TestQuestAccept1301Lv1NotGated(t *testing.T) {
	if rl := questdata.ReqLv(1301); rl != 1 {
		t.Fatalf("questdata.ReqLv(1301) = %d, want 1 (quest:* rows must win local_id collisions)", rl)
	}
	s, sess, rx := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)
	e.Level = 1

	s.questAccept(e, 1301)
	_ = key0Capture(t, rx) // drain loopback frames

	if !slices.Contains(e.Quests, 1301) {
		t.Fatalf("questAccept(1301) gated at lv=1 (req_lv=%d): held %v", questdata.ReqLv(1301), e.Quests)
	}
}
