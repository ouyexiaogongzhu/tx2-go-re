meta:
  id: msg_0008_space_data
  title: spaceData (0x08) u16be len + u32 spaceID u64 entryID u16 key + value
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: verified (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=8 wire=0x08.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x08]
  - id: length
    type: be_u2
  - id: space_id
    type: u4
  - id: entry_id
    type: u8
  - id: key
    type: u2
  - id: value
    size-eos: true
types:
  be_u2:
    meta:
      endian: be
    seq:
      - id: value
        type: u2
