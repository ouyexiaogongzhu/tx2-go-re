package questdata

import "testing"

// TestChainPrefixCollisionQuestWins pins the local_id namespace fix:
// quest_chain_graph.json holds two nodes with local_id=1301 — quest:1301
// (东海来客, req_lv=1) and school:1301 (云游, req_lv=10). Keying rows by
// LocalID alone let the school row overwrite the quest row, so ReqLv(1301)
// returned 10 and questAccept's level gate (rl > lv+2) rejected lv-1
// characters (run/cluster-manual-1f59f0a.log 21:43:46-47). quest:* rows
// must win the shared local_id namespace.
func TestChainPrefixCollisionQuestWins(t *testing.T) {
	t.Setenv("TW2_ROOT", "../../..")
	chainLoaded = false // reload from the repo root (init ran without it)
	loadChainsLocked()

	if got := ReqLv(1301); got != 1 {
		t.Fatalf("ReqLv(1301) = %d, want 1 (quest:1301 东海来客, not school:1301 云游)", got)
	}
	if got := Name(1301); got != "东海来客" {
		t.Fatalf("Name(1301) = %q, want 东海来客 (quest:* row)", got)
	}
}
