meta:
  id: msg_0035_control_entity
  title: controlEntity (0x35) u32 id + u8 on
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=54 wire=0x35.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x35]
  - id: id
    type: u4
  - id: on
    type: u1
