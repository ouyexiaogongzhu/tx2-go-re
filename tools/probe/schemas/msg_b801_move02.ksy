meta:
  id: msg_b801_move02
  title: b801 inner op 0x02 mouse-move 31B (body 20B no eid)
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=None wire=b801.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0xB8, 0x01]
  - id: key
    type: u4
  - id: op
    type: u1
  - id: x
    type: f4
  - id: y
    type: f4
  - id: z
    type: f4
  - id: tail
    size-eos: true
