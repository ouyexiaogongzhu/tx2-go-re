meta:
  id: msg_b801_83_summoncast
  title: b801 inner op 0x83 summon cast (payload 11B UNKNOWN)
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
  - id: zero
    type: u4
  - id: pair
    type: u4
  - id: tail
    size-eos: true
