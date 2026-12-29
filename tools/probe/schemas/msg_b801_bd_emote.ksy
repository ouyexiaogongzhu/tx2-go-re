meta:
  id: msg_b801_bd_emote
  title: b801 inner op 0xbd emote candidate [u32 0][cmd u8]
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=None wire=b801.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0xB8, 0x01]
  - id: key
    type: u4
  - id: op
    type: u1
  - id: zero
    type: u4
  - id: cmd
    type: u1
  - id: tail_seq
    type: u4
