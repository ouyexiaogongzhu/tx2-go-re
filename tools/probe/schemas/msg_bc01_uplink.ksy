meta:
  id: msg_bc01_uplink
  title: bc01 reliable uplink (seq mid-frame)
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=None wire=bc01.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0xBC, 0x01]
  - id: key
    type: u4
  - id: inner
    size-eos: true
