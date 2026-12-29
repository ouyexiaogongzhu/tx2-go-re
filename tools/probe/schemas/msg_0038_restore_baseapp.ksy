meta:
  id: msg_0038_restore_baseapp
  title: restoreBaseApp/switchBaseApp(likely) (0x38) VARLEN unverified
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=57 wire=0x38.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x38]
  - id: rest
    size-eos: true
