meta:
  id: msg_0040_property_channel
  title: propertyChannel (0x40|dataID) u8 msg u32 eid + value
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: inferred (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=63 wire=0x40.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: msg
    type: u1
  - id: eid
    type: u4
  - id: value
    size-eos: true
