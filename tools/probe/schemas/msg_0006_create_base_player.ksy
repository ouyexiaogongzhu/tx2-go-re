meta:
  id: msg_0006_create_base_player
  title: createBasePlayer (0x06) u16be len + u32 id + u16 typeID + props
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: verified (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=None wire=0x06.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x06]
  - id: length
    type: be_u2
  - id: id
    type: u4
  - id: type_id
    type: u2
  - id: props
    size-eos: true
types:
  be_u2:
    meta:
      endian: be
    seq:
      - id: value
        type: u2
