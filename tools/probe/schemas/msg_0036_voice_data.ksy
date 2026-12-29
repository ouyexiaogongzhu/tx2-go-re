meta:
  id: msg_0036_voice_data
  title: voiceData (0x36) VARLEN(addr-prefixed)
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=55 wire=0x36.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x36]
  - id: rest
    size-eos: true
