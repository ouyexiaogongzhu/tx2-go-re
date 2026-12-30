package server

import "testing"

// Lane #8 quest-hygiene (2026-12-30): Lane 88 observed DB questFlags[39]
// = 23068672 and queue-20261230.md #8 asked whether it is the same-type
// pollution as DB id=13 questFlags=[0,0] (the legacy onQuestCompleteIE
// stub appending uint32(len(body))). Determination: 23068672 = 0x1600000
// = bits 21/22/24 of word[39] = qids 1269/1270/1272, all present in
// data/quest_chain_graph.json — pure bitmap semantics, NOT pollution.
// This test reproduces the exact word through the real turn-in path
// (server_quest.go questComplete: slot=qid>>5, bit=1<<(qid&31)) and pins
// that the len-append pollution stays dead on the IE path.

func TestQuestFlagsBitmapWord39IsPureBitmapNotLenAppend(t *testing.T) {
	s, sess, _ := c2c3AckHarness(t, "v", nil, key0TestKey, 7)
	e := d20WorldEntry(s, sess)

	// Turn in 1269, 1270, 1272 — exactly the qids behind word[39].
	for _, qid := range []int{1269, 1270, 1272} {
		e.Quests = []int{qid}
		s.questComplete(e, qid)
	}

	if len(e.QuestFlags) != 40 {
		t.Fatalf("QuestFlags len = %d, want 40 (slots 0..39)", len(e.QuestFlags))
	}
	if got := e.QuestFlags[39]; got != 23068672 {
		t.Fatalf("word[39] = %d (0x%x), want 23068672 (0x1600000 = qids 1269/1270/1272)", got, got)
	}
	for i, w := range e.QuestFlags {
		if i != 39 && w != 0 {
			t.Fatalf("word[%d] = %d, want 0 — non-bitmap value in flags", i, w)
		}
	}

	// IE turn-in with a non-empty padded body must never append
	// uint32(len(body)) (the DB id=13 questFlags=[0,0] shape). Complete
	// 1301 via the IE handler: slot grows to 40, word[40] = 1<<29, and
	// word[39] must be untouched by the 8-byte body length.
	e.Quests = []int{1301}
	s.onQuestCompleteReal(sess, []byte{0x01, 0x02, 0x03, 0x04, 0x15, 0x05, 0xAB, 0xCD})
	if len(e.QuestFlags) != 41 {
		t.Fatalf("after IE turn-in QuestFlags len = %d, want 41 (slots 0..40)", len(e.QuestFlags))
	}
	if got := e.QuestFlags[40]; got != 1<<21 {
		t.Fatalf("word[40] = %d, want %d (bit 21 = qid 1301)", got, 1<<21)
	}
	if got := e.QuestFlags[39]; got != 23068672 {
		t.Fatalf("word[39] polluted by IE turn-in: %d, want 23068672", got)
	}
}
