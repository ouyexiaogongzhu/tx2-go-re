meta:
  id: msg_0039_version_point_identity
  title: versionPointIdentity (0x39) u32 + u32
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=58 wire=0x39.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x39]
  - id: a
    type: u4
  - id: b
    type: u4
