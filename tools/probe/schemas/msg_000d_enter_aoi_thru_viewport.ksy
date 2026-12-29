meta:
  id: msg_000d_enter_aoi_thru_viewport
  title: enterAoIThruViewport (0x0d) u32 id + u16
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=14 wire=0x0d.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x0D]
  - id: rest
    size-eos: true
