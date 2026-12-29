meta:
  id: msg_0009_space_viewport_info
  title: spaceViewportInfo (0x09) fixed 13B
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=10 wire=0x09.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x09]
  - id: id
    type: u4
  - id: space_id
    type: u4
  - id: viewport_id
    type: u4
  - id: flag
    type: u1
