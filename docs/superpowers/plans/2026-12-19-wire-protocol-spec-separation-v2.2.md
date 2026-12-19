# Wire Protocol Spec Separation — v2.2: BW-CKS-Seeded + Client-RE-Aware

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:subagent-driven-development or superpowers:executing-plans. Steps use checkbox (`- [ ]`).
> **v2.2 revision (2026-12-19); encryption section CORRECTED 2026-12-19 (re-examination: tx2 plaintext-by-design, zero cipher ops in ORIG decompile):** BW-CKS client-RE deep-dive (132 tables, 953K asset_manifest, 238K wdf_entries, 375K symbols, 2504 client_methods) → Layer V now verification-status-aware + client-side; encryption scope confirmed; this-session RE evidence flagged for BW-CKS backfill. Supersedes v2.1 (`2970ec0`).

**Goal:** Stop the Go port diverging from ORIG by seeding wire specs from BW-CKS's verified (定讞/re_static) protocol knowledge, byte-verifying each against ORIG live capture AND client-parse expectations, with verification status tracked per frame. Root cause of "Go 一直有問題" = **fabrication + no verification gate**, NOT missing knowledge.

## BW-CKS client-RE deep-dive result (the compression enabler, part 2)

BW-CKS (MCP 8791 + MySQL 3309 live) inventory — **132 tables**: asset_manifest 953K · relations 386K · symbols 375K · wdf_entries 238K · terrain_texture_refs 64K · cdata_rows 52K · doc_chunks 52K · emb 51K · files 30K · asset_chunks 17K · xml_nodes 13K · asset_textures 11K · item_attr 9K · **client_methods 2504** · property_data 948 · claims 952 · builds (tw2.exe tracking).

### Client-RE findings (定讞 unless noted)
- **`cpython-embedded-sampling`** (定讞): tw2.exe statically links **CPython 2.5**; runtime state read via `PyGILState_Ensure=0x61d570` / `Release=0x61d600` / `PyDict_GetItemString=0x61f590`, anchor `winmm!timeGetTime`. → lets us read client Python state at runtime to verify behavior.
- **`login-script-chain`** (部分解): logon.os login script chain; engine ref BW 1.9.1 + pyscript.
- **`chunk-naming`** (定讞): WDF chunk key = `ChunkFormat::outsideChunkIdentifier` + `.chunk` (jl 3150/3150); terrain height in same-name `.cdata`.
- **`table-names`** (定讞): `_filename_index.txt` = client's module-hash→filename index (341 rows); cdata **94 tables** decoded via `bw_decode_cdata` (item_data/item_icon_data/skillNameOrder…).
- **`decoder-oss-selection`** (選型): only 2 OSS levers (pycdc for Py2.5 decompile, codesight tree-sitter for call graph); **WDF container has NO ready OSS reader** (wg-toolkit res VFS only eats `.pkg`, tested fail); 6 custom decoders (stage-183-assets: anim_decoder/gap_fill/bake_anim_fbx…).
- **`bwcks-re-layer`** (設計定案): BW-CKS v1.2 handled source-versions + WDF-type-extraction but **RE/runtime evidence is NOT indexed** (only in L2 cards) — the exact gap this session's work must fill.

### Protocol findings — verification status is the key signal
| msg | name | verification | use |
|---|---|---|---|
| 0x07 | createCellPlayer | **re_static:rtti+stub_len+capstone** | Phase 1 CCP seed |
| 0x08 | spaceData | **re_static:rtti+stub_len+capstone** | Phase 1 world-entry seed |
| 0x82 | characterDetail | **re_static** | Phase 2 charlist seed |
| 0x40\|propertyDataID | propertyChannel(lv/aspect/physique) | **layout=ai_inferred** ⚠️ | Phase 3 AoI — **NOT verified, must ORIG-verify before pinning** |

### Encryption — scope boundary (confirmed)
- BW 1.9 client docs (`cpp_client.md`): `Mercury::EncryptionFilter` = non-modal **Blowfish** (OpenSSL); `Mercury::PublicKeyCipher`; `LogOnParams::encryptionKey`.
- `refs/cimmeria/protocol/login-handshake.md`: baseAppLogin (0x00) = first+only unencrypted packet; then **AES-256-CBC, zero IV, PKCS#7**, session key = 64-hex (256-bit).
- **CORRECTION (re-examination 2026-12-19): tx2 is PLAINTEXT BY DESIGN, not "disabled encryption".** Full re-scan of zword decompile (2850 files) + Go port:
  - **ZERO real cipher ops** in all 2850 decompiled files (searched crypto/aes, crypto/cipher, blowfish, AESDecrypt/Encrypter, cipher.New, rc4, ChaCha → 0 hits). The ORIG server binary contains NO encryption code — not "disabled", never present.
  - `channelKey` (decompiled `miniclient--Session.channelKey.c`) = a **u32 session token** (lazy-init at Session+0x28, mutex), NOT a cipher key. Go port faithfully has it (`miniclient loginKey u32`, `tw2e2e channelKey u32`=0x51e55101). It appears ONLY in miniclient/test-client + login, never in server cipher path.
  - **Wire evidence (independent of zword):** origF capture frames are plaintext (frame 001 `a1` readable w/ "t10origF" label; CCP physique `090100000000000080` readable); probe has NO decrypt logic yet reads plaintext frames; real client tw2.exe crashed parsing PLAINTEXT CCP (0x849BB3), not at decrypt.
  - → **cimmeria login-handshake.md (AES-256-CBC) contradicts ORIG ground truth → it is a DIFFERENT-project / idealized-spec reference, NOT tx2-ORIG behavior. ORIG decompile + plaintext wire = ground truth: tx2 is plaintext.**
- **Plan consequence:** specs target plaintext frames (this is now grounded: tx2 has no encryption by design). channelKey/sessionKey u32 is a ported session token (Phase 2 login), keep as-is. Verification check becomes: confirm the Go port does NOT add encryption ORIG lacks (fidelity = plaintext like ORIG).

### Client builds (pin per spec)
- `tw2.exe` md5 `4e1c8ea5…` size 6823936 (ACTIVE, VM C:\game; differs from tw2p33 by 5 bytes @VA 0x481c8b). `tw2_b8.exe` same md5 (inactive). `c81f260b…` (login-script-chain target). → crash addresses (e.g. 0x849BB3) are **build-specific**; specs must record the build md5.

## Three-layer architecture (v2.2)

```
Layer R  Reference   COLLAPSED — BW-CKS has 定讞 protocol + client-RE knowledge; no Ghidra constant hunt
Layer V  Verification BW-CKS-seeded specs (verification-status-aware) + ORIG byte-diff + client-parse check  ← DECISIVE
Layer K  Knowledge   BW-CKS (central, 132 tables) + ContextForge/map cross-ref; backfill this-session RE evidence
Process  evidence-first; BW-CKS re_static/定讞 = seed, ai_inferred = must verify, ORIG capture = proof
```

---

# LAYER R — Reference: COLLAPSED

BW-CKS deep-dive (server protocol + client RE) removed the need for a Ghidra reference-recovery layer:
- **R.1 clamp constants — DROPPED.** Absent everywhere (BW-CKS/CF/zword) AND moot (建角恆 scale=1.0 → 0.0, BW-CKS 定讞 + OGT3 verified).
- **R.2 attrstream — CHECK BW-CKS `property_data` (948 rows) FIRST**, Ghidra headless (@0x7cf780) only if absent.
- **R.3 evidence-tag convention — KEEP** (observed/inferred/verified/unknown; sub-agent claims default `inferred`).

# LAYER V — Verification (BW-CKS-seeded, verification-status-aware)

### Seeding rule (verification-status-aware — the compression + the anti-fabrication guard)
Each phase seeds its spec from BW-CKS, but **only `re_static`/`定讞`/ORIG-verified layouts become specs**. `ai_inferred` layouts (e.g. 0x40 propertyChannel) are LEADS that MUST be ORIG-verified before pinning — never spec'd from inference alone.

| Phase | Family | BW-CKS seed (query first) | Verification gate |
|---|---|---|---|
| 1 | world-entry/CCP/physique | proto 0x07 (re_static), 0x08 (re_static); `property-id-map`(physique=23), `appearance-info-struct`(PHYSIQUE_INFO); create-format 9B; `exports/property_map.json` | ORIG OGT3 CCP capture (617B) — **reconcile 0x07 32B-vs-617B**; client-parse check (tw2.exe 4e1c8ea5) |
| 2 | login/charlist | 0x82 characterDetail (re_static: KEY_NAME,LEVEL,APPEARANCE_INFO,PHYSIQUE_INFO); `b3-role-driven-sheet` | ORIG charlist capture + `charlist_orig_golden_test.go` |
| 3 | AoI storm/channel | 0x40 propertyChannel (**ai_inferred ⚠️**); msg 0x56/0x57/0x41; client_methods | **ORIG-verify 0x40 layout FIRST** (no-fabrication); origF capture; TestNoB801ServerToClient |
| 4 | GM | BW-CKS gmchat/itemattr 0xE0; cdata item_attr (9379) | ORIG decompile + GM probe |
| 5 | stall/dak/shop/boat | BW-CKS stall/dak; cdata | ORIG; boat/dak PARKED per Vincent |
| 6 | npc/avatar/monster + pickle | `property_data` (948); attrstream widths; cdata skillNameOrder | ORIG @0x7cf780 decompile |

### Phase 0: wireproto foundation (DETAILED — executable now, unchanged)
0.1 spec data model + JSON loader; 0.2 transform registry; 0.3 generic frame validator (fail-loud); 0.4 frmcmp `validate` mode.
**Gate:** validates physique good/bad; `go test ./internal/wireproto/` green.

### Phase 1: world-entry/CCP/physique regression gate (DETAILED — executable now)
- [ ] 1.0 Seed from BW-CKS: `property-id-map` + `appearance-info-struct` + create-format + 0x07/0x08 (re_static); reconcile 0x07 32B-vs-617B vs ORIG OGT3.
- [ ] 1.1 physique9 + CCP frame spec data (seeded).
- [ ] 1.2 `buildCharCreateBlob` regression gate == `090100000000000080`; verify FAILS on pre-fa00a4a verbatim.
**Gate:** gate green; CCP spec validates ORIG OGT3; 32B-vs-617B reconciled; build md5 recorded.

### Phases 2-6: SCOPED — seed from BW-CKS (re_static only), ORIG-verify, expand to TDD sub-plan. ai_inferred layouts verified before spec.

# LAYER K — Knowledge (BW-CKS central + ContextForge/map)

- **BW-CKS is the central RE knowledge base** (132 tables: protocol_messages, client_methods 2504, cdata_rows 52K, property_data 948, symbols 375K, wdf_entries 238K, builds). Specs cross-ref BW-CKS slugs.
- **Backfill this-session RE/runtime evidence into BW-CKS** (fills `bwcks-re-layer` gap — currently only in L2/session):
  - [ ] Crash C0000005@0x849BB3 (RVA 0x449BB3) analysis → BW-CKS address index (currently 0x849BB3=0).
  - [ ] CCP physique byte-diff + ORIG OGT3 capture + verified specs → BW-CKS/CF (verified tag).
- Store **only** `verified` ground truth (ORIG byte-diff/capture handle). BW-CKS re_static = seed; ai_inferred = lead; ORIG capture = proof.
- cfgate before each phase.

## Scope boundary (what this plan does NOT cover)
- **WDF/asset decryption** (238K wdf_entries, 953K asset_manifest, custom decoders, chunk-naming, CPython-2.5 sampling, texture/asset extraction) = **separate workstream** (game-client-porting / client asset RE). BW-CKS is its knowledge base, but the wire-protocol-spec plan covers protocol frames only.
- **Encryption layer** — tx2 has NONE by design (zero cipher ops in ORIG decompile; channelKey = u32 session token, not crypto). BigWorld Blowfish/AES is an engine feature tx2 does not use; cimmeria AES doc = different-project reference. Out of scope.

## Execution order & compression (v2.2)

1. **Layer V Phase 0-1** (stop bleeding; fabrication→red), BW-CKS-seeded (0x07/0x08/physique=23/PHYSIQUE_INFO), ORIG-verified. Native, ~1h.
2. **Phase 2-6** BW-CKS-seeded (re_static only) + ORIG-verified, ≤2 subagents. **Phase 3 must ORIG-verify 0x40 propertyChannel (ai_inferred) first.**
3. **Layer K backfill** — this-session RE evidence (crash, CCP byte-diff, verified specs) → BW-CKS.

壓縮：全覆蓋 v2.1 ~0.5-1 日 → **v2.2 ~0.5 日**｜依據：BW-CKS 132 表（protocol re_static 0x07/0x08/0x82 直接 seed、property_data 948、client_methods 2504、cdata 94 表）＋ verification-status-aware seeding 避免由 ai_inferred 捏造

压缩偵察：L2=BW-CKS MCP（132 表；protocol re_static/ai_inferred 狀態、client-RE 定讞卡、builds）｜網上=Ghidra headless（降級：常量不需要）、protodissect（仍採用做 PCAP 幀提取）、BW-CKS MCP（採用做 spec seed + client-RE 源）