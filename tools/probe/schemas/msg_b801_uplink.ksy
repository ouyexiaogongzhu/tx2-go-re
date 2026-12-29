meta:
  id: msg_b801_uplink
  title: b801 reliable uplink (login/select)
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: verified (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=66 wire=b801.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0xB8, 0x01]
  - id: key
    type: u4
  - id: ies
    size-eos: true
