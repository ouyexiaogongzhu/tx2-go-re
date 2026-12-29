meta:
  id: msg_003b_resource_fragment
  title: resourceFragment (0x3b) u16 rid u8 seq u8 flags + data
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=60 wire=0x3b.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x3B]
  - id: rid
    type: u2
  - id: seq
    type: u1
  - id: flags
    type: u1
  - id: data
    size-eos: true
