meta:
  id: msg_0005_reset_entities
  title: resetEntities (0x05) u8 keepPlayerOnBase
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: verified (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=None wire=0x05.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x05]
  - id: keep_player_on_base
    type: u1
  - id: rest
    size-eos: true
