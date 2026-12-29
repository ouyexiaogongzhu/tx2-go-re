meta:
  id: msg_003a_version_point_summary
  title: versionPointSummary (0x3a) fixed 34B
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=59 wire=0x3a.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x3A]
  - id: rest
    size-eos: true
