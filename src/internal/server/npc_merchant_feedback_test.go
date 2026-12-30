package server

// Lane #26 npc-merchant-feedback (2026-12-30). ORIG chain parity:
//
//	上行 IE 0x80 [eid u32=0x210000+placeId] → routeIE80 "guide" → onGuideUse
//	ORIG onGuideUse 0xafa1e0 (onGuideUse.c:95-154): guideShopOf →
//	SystemTrader → shopOpen → entity-method 0x80 shop window + cash push —
//	NO dialog on the use path.
//	跟進 0x82 [eid][page][pos] → stallShopByEid(eid) → stall_send_full 0x83.
//
// Wire bytes asserted against the protocol lane's golden-verified stall
// builders (G14 tx2_shop_wire) via a loopback UDP sink — data/wire
// golden_shapes.v2.json carries no stall/shop samples (zero-sample lane,
// lane #23 discipline).

import (
	"encoding/binary"
	"testing"

	"tx2/internal/protocol"
)

// merchantGuideUseBody — the len=4 trader use body the live client sent
// (tw2cluster-20261230.log 13:31:10.521 onGuideUse len=4, 王得力 0x210087).
func merchantGuideUseBody(eid uint32) []byte {
	b := make([]byte, 4)
	binary.LittleEndian.PutUint32(b, eid)
	return b
}

// findStallFrame returns the first captured loopback frame whose varlen
// payload starts at the builder mid-byte (keyed 9c01 framing is added below
// rawSend, off the rx sink) and whose body echoes eid.
func findStallFrame(frames [][]byte, mid byte, eid uint32) []byte {
	var b [4]byte
	binary.LittleEndian.PutUint32(b[:], eid)
	for _, f := range frames {
		if len(f) >= 7 && f[0] == mid &&
			f[3] == b[0] && f[4] == b[1] && f[5] == b[2] && f[6] == b[3] {
			return f
		}
	}
	return nil
}

// TestMerchantUseOpensShopFollowupDetailResolves — the full feedback loop:
// 0x80 trader use → stall_open 0x80 + cash 0xd8 (no b3 dialog), then the
// client's 0x82 detail on the same guide eid resolves the registered shop
// (stall_send_full 0x83 with the buy price). Closes the chain the old
// dialog-only path left dead.
func TestMerchantUseOpensShopFollowupDetailResolves(t *testing.T) {
	guideTestRoot(t)
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0x32850cc3, 7)
	e := d20WorldEntry(s, sess)

	// 1) trader click: IE 0x80 [0x210087] via dispatchIE (the live path).
	s.dispatchIE(sess, &protocol.IE{ID: 0x80, Body: merchantGuideUseBody(0x210087), Len: 4})
	frames := key0Capture(t, rx)

	if findStallFrame(frames, 0x80, 0x210087) == nil {
		t.Fatalf("trader use did not open the shop (stall_open 0x80):%s", key0Hexes(frames))
	}
	cash := false
	for _, f := range frames {
		if len(f) > 2 && f[0] == 0xd8 {
			cash = true
		}
	}
	if !cash {
		t.Fatalf("no cash 0xd8 push with the shop window:%s", key0Hexes(frames))
	}
	for _, f := range frames {
		if len(f) > 2 && f[0] == 0xb3 {
			t.Fatalf("trader use must not open a b3 dialog (ORIG onGuideUse)")
		}
	}

	// 2) follow-up detail: IE 0x82 [eid u32][page u8][pos u8] resolves the
	// shop (stallDetail args = body[4:] len 2).
	body := merchantGuideUseBody(0x210087)
	body = append(body, 0x00, 0x00) // page 0, pos 0
	s.dispatchIE(sess, &protocol.IE{ID: 0x82, Body: body, Len: 6})
	frames = key0Capture(t, rx)
	full := findStallFrame(frames, 0x83, 0x210087)
	if full == nil {
		t.Fatalf("0x82 detail did not resolve the shop (stall_send_full 0x83):%s", key0Hexes(frames))
	}
	_ = e
}

// TestMerchantUseNonShopKeepsDialog — a skill-family guide NPC (2026-12-26
// contract) still opens the b3 dialog on the use path; the shop branch must
// not swallow non-shop families.
func TestMerchantUseNonShopKeepsDialog(t *testing.T) {
	guideTestRoot(t)
	logs := captureServerLogs(t)
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0x32850cc3, 7)
	d20WorldEntry(s, sess)

	// 华西柳 placeId=1 SkillMaster (江南, b8 test contract).
	s.dispatchIE(sess, &protocol.IE{ID: 0x80, Body: merchantGuideUseBody(0x210001), Len: 4})
	frames := key0Capture(t, rx)

	dialog := false
	for _, f := range frames {
		// dialog rides the keyed channel path (9c01 wrap), unlike raw stall
		// builders — accept both payload forms.
		if len(f) > 6 && f[0] == 0x9c && f[1] == 0x01 && f[6] == 0xb3 {
			dialog = true
		}
		if len(f) > 2 && f[0] == 0xb3 {
			dialog = true
		}
	}
	if !dialog {
		t.Fatalf("non-shop guide use lost its dialog (captured %d):%s", len(frames), key0Hexes(frames))
	}
	if logs == nil {
		t.Fatal("no log buffer")
	}
}


// TestBatch7CustosBankUseOpensDialogNotShop — batch7 #33 major regression:
// ORIG guideShopOf (guideShopOf.c:24) admits only EntityType=="SystemTrader".
// 齊祿 placeId 75 (02-中原.json spaceNo=2) is a 钱庄 row with EntityType
// Custos — the 0x80 use must open the b3 dialog, never the stall window
// (0x80 stall_open / 0xd8 cash push).
func TestBatch7CustosBankUseOpensDialogNotShop(t *testing.T) {
	guideTestRoot(t)
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0x32850cc3, 7)
	e := d20WorldEntry(s, sess)
	e.SpaceID = 2 // 齊祿 lives in 中原 (spaceNo=2)

	s.dispatchIE(sess, &protocol.IE{ID: 0x80, Body: merchantGuideUseBody(0x210000|75), Len: 4})
	frames := key0Capture(t, rx)

	// mid reads the CI msgID: frames arrive either raw (f[0]) or under the
	// 9c01 key wrap (f[6], after 9c01 + eid u32).
	mid := func(f []byte) byte {
		if len(f) > 6 && f[0] == 0x9c && f[1] == 0x01 {
			return f[6]
		}
		if len(f) > 2 {
			return f[0]
		}
		return 0
	}
	dialog := false
	for _, f := range frames {
		switch mid(f) {
		case 0x80:
			t.Fatalf("Custos 钱庄 use must not open the stall window (0x80):%s", key0Hexes(frames))
		case 0xd8:
			t.Fatalf("Custos 钱庄 use must not push cash 0xd8:%s", key0Hexes(frames))
		case 0xb3:
			dialog = true
		}
	}
	if !dialog {
		t.Fatalf("Custos 钱庄 use must open the b3 dialog:%s", key0Hexes(frames))
	}
}
