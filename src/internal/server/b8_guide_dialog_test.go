package server

// Guide-range 0x80 NPC-click fix (2026-12-26, live 21:55:44.830 trader
// 王得力, 江南 placeId=135, eid 0x210087):
//
//	frame b8 01 c3 0c 85 32 80 00 04 87 00 21 00 03 01 …
//
// The client's click on a shop/stall trader (guide eid 0x210000-0x210FFF)
// rides a headerless [id=0x80][len u16 BE=4][eid u32 LE] compound. The
// lenient [id][len u8] walk split it into phantom IE{0x80,len=0} →
// "onAcceptQuestIE: short body len=0" + phantom IE{0x04,len=135} →
// "unknown IE 0x04 len=135", and the tap never reached onGuideUse. Even
// with a clean split, onGuideUse was a log-only stub that never opened a
// dialog. The len4 rescue closes layer 1; the real dialog in onGuideUse
// closes layer 2. The 15B captured prefix below is verbatim; bytes past
// the excerpt are synthesized filler (the rescue drops them with an
// evidence log either way).
//
// The eid low bits are the npcdata placeId (135 = 王得力 SystemTrader 商人
// in data/npc/01-江南.json), NOT the BySpawnID key — his clientIndex is
// 122 — so the dialog row is looked up by placeId in the player's space.

import (
	"encoding/binary"
	"encoding/hex"
	"os"
	"strings"
	"testing"

	"tx2/internal/npcdata"
	"tx2/internal/protocol"
	"tx2/internal/textenc"
)

// guideWangFrame — the live 21:55:44.830 frame: verbatim 15B captured
// prefix + filler tail + trailing reliable-seq u32 (stripped as ieRegion
// tail before the rescue runs).
const guideWangFrame = "b801c30c8532800004870021000301" + "024348" + "2a000000"

// guideTestRoot makes the npcdata spawn tables load in the test process
// (lazy load; guidenpc missed its init-time load but the dialog falls back
// to the npcdata row Function, which is the family the client clicked).
func guideTestRoot(t *testing.T) {
	t.Helper()
	if os.Getenv("TW2_ROOT") == "" {
		t.Setenv("TW2_ROOT", "../../..")
	}
}

// guideSpawnByPlaceForTest mirrors the guide-eid lookup contract: npcdata
// rows keyed by clientIndex, guide eids carry the placeId — scan the
// player's space for the row with that placeId.
func guideSpawnByPlaceForTest(t *testing.T, space uint32, placeID int) npcdata.Spawn {
	t.Helper()
	for _, id := range npcdata.Spaces()[space] {
		if row, ok := npcdata.BySpawnID(id); ok && row.PlaceID == placeID {
			return row
		}
	}
	t.Fatalf("no npcdata row with placeId=%d in space %d", placeID, space)
	return npcdata.Spawn{}
}

// guideUseLen4Frame returns the captured frame with the eid field patched
// (bytes 9-12, right after the [80 00 04] headerless record header).
func guideUseLen4Frame(eid uint32) []byte {
	f, err := hex.DecodeString(guideWangFrame)
	if err != nil {
		panic(err)
	}
	binary.LittleEndian.PutUint32(f[9:13], eid)
	return f
}

// TestB8GuideUseTraderOpensDialog — the live repro packet: no phantom
// split logs, the rescued len=4 IE reaches onGuideUse, and the trader
// dialog opens (0xA6 text channel + shop-family options + place/role log).
func TestB8GuideUseTraderOpensDialog(t *testing.T) {
	guideTestRoot(t)
	logs := captureServerLogs(t)
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0x32850cc3, 7)
	e := d20WorldEntry(s, sess)

	s.onB8Channel(sess, guideUseLen4Frame(0x00210087))
	frames := key0Capture(t, rx)

	ls := logs.String()
	if strings.Contains(ls, "short body len=0") || strings.Contains(ls, "unknown IE 0x04") {
		t.Fatalf("phantom-split logs reproduced: %q", ls)
	}
	if !strings.Contains(ls, "onGuideUse") || !strings.Contains(ls, "len=4") {
		t.Fatalf("rescued len=4 IE never reached onGuideUse: %q", ls)
	}
	if !strings.Contains(ls, `npc dialog: place=135 role="王得力"`) {
		t.Fatalf("no trader dialog opened: %q", ls)
	}
	row := guideSpawnByPlaceForTest(t, e.SpaceID, 135)
	opts := s.npcDialogOptions(e, 135, row)
	shopOpt := false
	for _, o := range opts {
		if strings.Contains(o.Text, "打開商店") || strings.Contains(o.Text, "購買 #") {
			shopOpt = true
		}
	}
	if !shopOpt {
		t.Fatalf("no shop-family option for 王得力: %+v", opts)
	}
	grounded := dialogGreeting(135, row.RoleName)
	qGBK, err := textenc.EncodeGBK(grounded)
	if err != nil || len(qGBK) == 0 {
		qGBK = []byte(grounded)
	}
	want := protocol.BuildNpcDialog2Text(uint32(e.WireEID), uint32(e.WireEID), qGBK, 0, opts)
	found := false
	for _, f := range frames {
		if len(f) > 0 && f[0] == 0xa6 && hex.EncodeToString(f) == hex.EncodeToString(want) {
			found = true
			break
		}
	}
	if !found {
		t.Fatalf("no 0xA6 npc dialog frame on loopback (captured %d):\n want %s%s",
			len(frames), hex.EncodeToString(want), key0Hexes(frames))
	}
}

// TestGuideUseSkillMasterOpensDialog — same shape for the skill master
// (江南 placeId=1 华西柳 SkillMaster, eid 0x210001): dialog opens with the
// skill-family 學習技能 option.
func TestGuideUseSkillMasterOpensDialog(t *testing.T) {
	guideTestRoot(t)
	logs := captureServerLogs(t)
	s, sess, _ := c2c3AckHarness(t, "v", nil, 0x32850cc3, 7)
	e := d20WorldEntry(s, sess)

	s.onB8Channel(sess, guideUseLen4Frame(0x00210001))

	ls := logs.String()
	if strings.Contains(ls, "short body len=0") || strings.Contains(ls, "unknown IE 0x04") {
		t.Fatalf("phantom-split logs reproduced: %q", ls)
	}
	if !strings.Contains(ls, `npc dialog: place=1 role="华西柳"`) {
		t.Fatalf("no skill-master dialog opened: %q", ls)
	}
	row := guideSpawnByPlaceForTest(t, e.SpaceID, 1)
	opts := s.npcDialogOptions(e, 1, row)
	skillOpt := false
	for _, o := range opts {
		if o.Text == "學習技能" {
			skillOpt = true
		}
	}
	if !skillOpt {
		t.Fatalf("no 學習技能 option for 华西柳: %+v", opts)
	}
}
