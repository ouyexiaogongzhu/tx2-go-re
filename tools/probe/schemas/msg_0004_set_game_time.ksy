meta:
  id: msg_0004_set_game_time
  title: setGameTime (0x04) u32 gameTime
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=5 wire=0x04.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x04]
  - id: game_time
    type: u4
