meta:
  id: msg_0007_create_cell_player
  title: createCellPlayer (0x07) u32 id u32 spaceID pos[3] dir[3] props
  endian: le
doc: |
  W5/T5 probe schema skeleton — status: verified (refine in Task 6).
  candidate: staging/matrix_serverimpl_candidates.json id=None wire=0x07.
  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.
seq:
  - id: prefix
    contents: [0x00, 0x07]
  - id: id
    type: u4
  - id: space_id
    type: u4
  - id: pos_x
    type: f4
  - id: pos_y
    type: f4
  - id: pos_z
    type: f4
  - id: dir_x
    type: f4
  - id: dir_y
    type: f4
  - id: dir_z
    type: f4
  - id: props
    size-eos: true
