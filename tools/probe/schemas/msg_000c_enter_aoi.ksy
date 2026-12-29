meta:
  id: msg_000c_enter_aoi
  title: enterAoI (0x0c) in 9c01 dispatch envelope
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=13 wire=0x0c.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x9C, 0x01]
  - id: session_key
    type: u4
  - id: op
    type: u1
  - id: body
    size-eos: true
