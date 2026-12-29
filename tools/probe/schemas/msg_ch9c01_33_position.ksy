meta:
  id: msg_ch9c01_33_position
  title: 9c01 mid 0x33 detailedPosition 44B (eid+pos f32x3+dir u32x3+ctr+seq+01, NO len field)
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=None wire=9c01.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x9C, 0x01]
  - id: key
    type: u4
  - id: mid
    type: u1
  - id: eid
    type: u4
  - id: x
    type: f4
  - id: y
    type: f4
  - id: z
    type: f4
  - id: d0
    type: u4
  - id: d1
    type: u4
  - id: d2
    type: u4
  - id: ctr
    type: u4
  - id: seq
    type: u4
  - id: flag
    type: u1
