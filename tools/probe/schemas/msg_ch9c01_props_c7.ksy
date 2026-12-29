meta:
  id: msg_ch9c01_props_c7
  title: ch9c01-data props op 0xc7 attackRange [eid u32][f32]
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
  - id: length
    type: be_u2
  - id: eid
    type: u4
  - id: val
    type: f4
  - id: ctr
    type: u4
  - id: seq
    type: u4
  - id: flag
    type: u1
types:
  be_u2:
    meta:
      endian: be
    seq:
      - id: value
        type: u2
