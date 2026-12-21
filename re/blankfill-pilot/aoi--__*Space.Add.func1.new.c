{
 "address": "0x7d6a00",
 "analysis_status": "partial",
 "binary_id": "be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45",
 "complete_text": true,
 "decompilation": {
  "artifact_id": "1f47aa53783364fc0d72b256d6d5e95070e07be9f6c1800b77009bf32877faa8",
  "confidence": {
   "abi_assumed_calls": 2,
   "alias_assumptions": 0,
   "heuristic_arity_calls": 1,
   "live_unknown_values": 4,
   "min": "low",
   "prototype_calls": 0,
   "summary_calls": 0,
   "unstructured_edges": 0
  },
  "graph_artifact_id": "1a40433c82528ddb0d411173563150f2d73be94d90d37f5a8e7445cd9140b411",
  "ir_status": "partial",
  "line_count": 19,
  "note": "This status describes pseudocode coverage. Some calls use an inferred calling convention or argument count.",
  "status": "partial"
 },
 "detail": "brief",
 "graph": {
  "status": "complete"
 },
 "inferred": [
  "pseudocode"
 ],
 "partial": [
  "decompilation"
 ],
 "pdb": {
  "reason": "the PE has no CodeView (RSDS) debug record naming a PDB",
  "state": "unsupported"
 },
 "pseudocode": "// assumes: go_internal_amd64 at 2 calls with inferred arguments\nuint64_t tx2_internal_aoi___Space__Add_func1() {\n    uint64_t v1 = rsp;\n    uint64_t v2 = r14;\n    uint64_t v3 = rbp;\n    uint64_t v4 = rdx;\n    while (v1 <= *(uint64_t*)(v2 + 0x10)) {\n        runtime_morestack(/* unknown arguments */);\n        v1 = unknown_rsp_7d6a30;\n        v2 = unknown_r14_7d6a30;\n        v3 = unknown_rbp_7d6a30;\n        v4 = unknown_rdx_7d6a30;\n    }\n    uint64_t v5 = v1 - 0x10;\n    *(uint64_t*)(v1 - 8) = v3;\n    uint64_t *v6 = *(uint64_t **)(v2 + 0x20);\n    if (v6 != 0 && *v6 == v1 + 8) *v6 = v5;\n    return sync___Mutex__Unlock(*(uint64_t*)(v4 + 8)) /* arguments inferred */;\n}\n",
 "status": "partial"
}