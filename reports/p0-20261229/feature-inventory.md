# Feature inventory (T1 Step 5.8, rev7)

Denominators labelled per GC11 — the two counts below use
different denominators and must not be mixed in one sentence.

## A. Golden-snapshot characterization coverage

- denominator: protocol.json registry families = 181
- covered (golden sample_hex + golden evidence): 181
- gaps (no golden snapshot): 0
- handler file:line filled (Go side, all `inferred`): 36

## B. Protocol message implementation coverage (capability matrix)

- denominator: protocol_messages = 73 (MCP matrix)
- covered (server_impl=1): 14
- gaps: 59

## Gap list (matrix, no server_impl)

- 1 0x00 authenticate (s2c, weak)
- 2 0x01 bandwidthNotification (s2c, weak)
- 3 0x02 updateFrequencyNotification (s2c, weak)
- 5 0x04 setGameTime (s2c, weak)
- 6 0x05 resetEntities (s2c, weak)
- 10 0x09 spaceViewportInfo (s2c, weak)
- 11 0x0a createEntity (s2c, weak)
- 12 0x0b updateEntity (s2c, weak)
- 13 0x0c enterAoI (s2c, none)
- 14 0x0d enterAoIThruViewport (s2c, weak)
- 15 0x0e enterAoIOnVehicle (s2c, weak)
- 16 0x0f leaveAoI (s2c, weak)
- 18 0x11 setSpaceViewport (s2c, weak)
- 19 0x12 setVehicle (s2c, none)
- 21 0x14 avatarUpdateNoAliasFullPosYawPitch (s2c, weak)
- 22 0x15 avatarUpdateNoAliasFullPosYaw (s2c, none)
- 23 0x16 avatarUpdateNoAliasFullPosNoDir (s2c, weak)
- 24 0x17 avatarUpdateNoAliasOnChunkYawPitchRoll (s2c, weak)
- 25 0x18 avatarUpdateNoAliasOnChunkYawPitch (s2c, weak)
- 26 0x19 avatarUpdateNoAliasOnChunkYaw (s2c, weak)
- 27 0x1a avatarUpdateNoAliasOnChunkNoDir (s2c, none)
- 28 0x1b avatarUpdateNoAliasOnGroundYawPitchRoll (s2c, none)
- 29 0x1c avatarUpdateNoAliasOnGroundYawPitch (s2c, none)
- 30 0x1d avatarUpdateNoAliasOnGroundYaw (s2c, none)
- 31 0x1e avatarUpdateNoAliasOnGroundNoDir (s2c, none)
- 32 0x1f avatarUpdateNoAliasNoPosYawPitchRoll (s2c, none)
- 33 0x20 avatarUpdateNoAliasNoPosYawPitch (s2c, weak)
- 34 0x21 avatarUpdateNoAliasNoPosYaw (s2c, none)
- 35 0x22 avatarUpdateNoAliasNoPosNoDir (s2c, weak)
- 36 0x23 avatarUpdateAliasFullPosYawPitchRoll (s2c, none)
- 37 0x24 avatarUpdateAliasFullPosYawPitch (s2c, none)
- 38 0x25 avatarUpdateAliasFullPosYaw (s2c, none)
- 39 0x26 avatarUpdateAliasFullPosNoDir (s2c, none)
- 40 0x27 avatarUpdateAliasOnChunkYawPitchRoll (s2c, none)
- 41 0x28 avatarUpdateAliasOnChunkYawPitch (s2c, none)
- 42 0x29 avatarUpdateAliasOnChunkYaw (s2c, none)
- 43 0x2a avatarUpdateAliasOnChunkNoDir (s2c, none)
- 44 0x2b avatarUpdateAliasOnGroundYawPitchRoll (s2c, none)
- 45 0x2c avatarUpdateAliasOnGroundYawPitch (s2c, none)
- 46 0x2d avatarUpdateAliasOnGroundYaw (s2c, none)
- 47 0x2e avatarUpdateAliasOnGroundNoDir (s2c, weak)
- 48 0x2f avatarUpdateAliasNoPosYawPitchRoll (s2c, none)
- 49 0x30 avatarUpdateAliasNoPosYawPitch (s2c, weak)
- 50 0x31 avatarUpdateAliasNoPosYaw (s2c, none)
- 51 0x32 avatarUpdateAliasNoPosNoDir (s2c, weak)
- 52 0x33 detailedPosition (s2c, weak)
- 54 0x35 controlEntity (s2c, weak)
- 55 0x36 voiceData (s2c, none)
- 56 0x37 restoreClient (s2c, weak)
- 57 0x38 restoreBaseApp (s2c, none)
- 58 0x39 versionPointIdentity (s2c, none)
- 59 0x3a versionPointSummary (s2c, none)
- 60 0x3b resourceFragment (s2c, none)
- 61 0x3c resourceVersionStatus (s2c, weak)
- 62 0x3d resourceVersionTag (s2c, none)
- 70 0xFF replyEnvelope (s2c, weak)
- 71 0xFF#install channelInstall(onBaseAppReply) (s2c, weak)
- 72 b8:0x02 avatarUpdateImplicit(b8-wrapped) (c2s, none)
- 73 b8:0x03 avatarUpdateExplicit(b8-wrapped) (c2s, none)
