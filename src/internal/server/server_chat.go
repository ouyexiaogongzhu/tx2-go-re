package server

// chat send path wiring (lane #23 chat-team-wiring, base abf0b6cb).
// ORIG parity sources (contract ⑮: ORIG tw2106serverc pseudo-code only):
//   - sendChatDisplayTo 0x954980 (BuildChatToView + chanWrap + rawSendQuiet)
//   - DeliverChatBcast  0x96e8a0 (chatAudienceFor loop of sendChatDisplayTo)
//   - chatAudienceFor   pseudo chatAudienceFor.c (same-space live entries)
//   - sendChatToPlayer  0x987310 (system-channel display to one session)
//   - relayWorldChat    0x96e160 (world-chat forward callback chain)
// The chat display builders (BuildChatToView 0x7e2fa8 / BuildChatByID
// 0x7e32d8) are the protocol lane's decompile-recovered wire shapes and are
// used unchanged — 幀形不改.

import (
	"tx2/internal/cluster"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/textenc"
)

// chatChannelByte maps the recovered channel-label family to the
// broadcastChatDisplay classification (gm=1 system=2 spec=3 space=4 world=5,
// else 0) for the cluster ChatFwd envelope. sig-inferred projection.
func chatChannelByte(channel string) cluster.ChatChannel {
	switch channel {
	case "gm":
		return 1
	case "system":
		return 2
	case "spec":
		return 3
	case "space":
		return 4
	case "world":
		return 5
	default:
		return 0
	}
}

// SetChatFwd wires the cluster chat-forward callback (ORIG relayWorldChat's
// entry+0x150 chain). nil (default) = local broadcast only, ORIG-faithful.
func (s *Server) SetChatFwd(fn func(cluster.ChatFwd) error) { s.onChatFwd = fn }

// SetTeamAsk wires the team-ask callback (ORIG Server+0x140). nil (default)
// = sendTeamAsk logs only, exactly the ORIG nil branch.
func (s *Server) SetTeamAsk(fn func(uint8, cluster.TeamPeer, string, uint32) error) {
	s.onTeamAsk = fn
}

// chatAudienceFor (ORIG chatAudienceFor.c): live entries in the sender's
// space with an attached session; sender included. The distance-gated branch
// (radius g_1974400) belongs to a mode the partial pseudo does not pin down
// — same-space is the recoverable filter (sig-inferred scope).
func (s *Server) chatAudienceFor(e *aoiEntry) []*aoiEntry {
	if e == nil {
		return nil
	}
	var out []*aoiEntry
	for _, o := range s.worldValues() {
		if o == nil || o.Sess == nil {
			continue
		}
		if o.SpaceID != e.SpaceID {
			continue
		}
		out = append(out, o)
	}
	return out
}

// sendChatDisplayTo (ORIG 0x954980): EncodeGBK(text) -> BuildChatToView ->
// chanWrap -> rawSendQuiet. Returns false when there is no live session.
func (s *Server) sendChatDisplayTo(sess *session.Session, channel string, targetID uint32, text, name string) bool {
	if sess == nil {
		return false
	}
	tb, err := textenc.EncodeGBK(text)
	if err != nil {
		tb = []byte(text)
	}
	pkt := protocol.BuildChatToView(channel, targetID, string(tb), name, 0, 0)
	s.rawSend(sess, s.chanWrap(pkt))
	return true
}

// DeliverChatBcast (ORIG 0x96e8a0; sig-inferred arg mapping — the scope u8
// gate selects the channel label upstream). Fans the message to
// chatAudienceFor(sender); spaceFilter mirrors ORIG: 0 = all, nonzero = that
// space only. Name defaults to "???" per ORIG g_cd071f. Returns the number
// of live deliveries (ORIG return value).
func (s *Server) DeliverChatBcast(e *aoiEntry, channel, name, text string, spaceFilter uint32) int {
	if e == nil {
		return 0
	}
	if name == "" {
		name = "???"
	}
	if spaceFilter != 0 && spaceFilter != e.SpaceID {
		return 0
	}
	n := 0
	for _, o := range s.chatAudienceFor(e) {
		if s.sendChatDisplayTo(o.Sess, channel, uint32(o.WireEID), text, name) {
			n++
		}
	}
	return n
}

// sendChatToPlayer (ORIG 0x987310): system-channel chat display to one
// entry's session. ORIG concatenates two unrecovered .rodata decorations
// (g_cd1812 len 4 / g_cd086e len 2) around name+text; composed here as
// "name: text" — inferred, zero golden chat frames exist in data/wire.
func (s *Server) sendChatToPlayer(e *aoiEntry, name, text string) bool {
	if e == nil || e.Sess == nil || text == "" {
		return false
	}
	composed := name + ": " + text // inferred composition
	return s.sendChatDisplayTo(e.Sess, "system", uint32(e.WireEID), composed, name)
}

// relayWorldChat (ORIG 0x96e160): hand world chat to the cluster forward
// callback when wired. err == nil -> handled upstream (true; ORIG stops the
// local path); err != nil or callback unset -> false, caller falls through
// to the local broadcast.
func (s *Server) relayWorldChat(e *aoiEntry, channel, text string) bool {
	if e == nil || s.onChatFwd == nil {
		return false
	}
	f := cluster.ChatFwd{
		SenderEID:  uint32(e.EID),
		SenderName: e.Name,
		Channel:    chatChannelByte(channel),
		Text:       text,
		Space:      e.SpaceID,
	}
	if err := s.onChatFwd(f); err != nil {
		return false
	}
	return true
}
