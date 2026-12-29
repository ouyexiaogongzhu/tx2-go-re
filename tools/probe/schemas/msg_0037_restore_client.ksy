meta:
  id: msg_0037_restore_client
  title: restoreClient (0x37) VARLEN u32 id u32 spaceID u32 vehicleID pos[3] dir[3] + rest
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=56 wire=0x37.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x37]
  - id: rest
    size-eos: true
