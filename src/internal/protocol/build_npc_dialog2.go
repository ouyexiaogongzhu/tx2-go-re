// build_npc_dialog2.go — G5 tail: npc_dialog 0xA6 text channel.
//
// BW-CKS verified (claim dialog-data-pipeline; def 9c05fc29 Avatar
// ClientMethods idx 38 → wire 0x80|38 = 0xA6; client consumer
// 1fc1d337.py:2095 → tw2global.rds.gui.npcChat.setString(npc_id,
// question, layer, options)):
//
//	0xA6 body = [player_eid u32 LE][OBJECT_ID npc_eid u32 LE]
//	            [string packed GBK][QLAYER u8][PYTHON marshal v2 options]
//
// options = list of (id, text, window_flag, confirm_text) tuples; empty
// list = pure greeting (no clickable options). Framing is the tx2 client
// varlen message [mid][len BE16][body] (tx2_wire.varlen_msg), exactly
// tx2_shop_wire.build_npc_dialog — byte-parity golden in
// stall_golden_test.go.
//
// The zword 0x50 variant (g_17255fe, [u8 count][u32 npcID][pickle loot
// list]) stays in tagged.go BuildNpcDialog2 for the entClientMethod path.
package protocol

// BuildNpcDialog2Text encodes the 0xA6 npc_dialog text-channel frame.
// questionGBK is the packed-string payload source (raw GBK bytes; the
// length prefix is added here). opts marshal as PYTHON protocol-2 tuples.
func BuildNpcDialog2Text(playerEID, npcEID uint32, questionGBK []byte, layer uint8, opts []NpcOption) []byte {
	return BuildNpcDialogText(playerEID, npcEID, questionGBK, layer, opts)
}