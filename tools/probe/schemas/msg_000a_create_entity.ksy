meta:
  id: msg_000a_create_entity
  title: createEntity (0x0a) in 9c01 dispatch envelope
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: verified (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=11 wire=0x0a.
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
