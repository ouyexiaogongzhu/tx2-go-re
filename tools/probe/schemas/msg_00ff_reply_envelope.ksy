meta:
  id: msg_00ff_reply_envelope
  title: replyEnvelope (0xFF) observed 15B
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=70 wire=0xFF.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0xFF]
  - id: rest
    size-eos: true
