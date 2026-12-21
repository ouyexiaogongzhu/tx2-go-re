{
 "address": "0x539ce0",
 "analysis_status": "partial",
 "binary_id": "dc674ec4f7d9195c193798fdc56943a89c09fe7646e7093a868087de68845a3f",
 "complete_text": true,
 "decompilation": {
  "artifact_id": "f77ac6577e2b57a23fa5a3dd2f30bf79ed6d10e201f09a9cdd726105e50f3c8b",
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
  "graph_artifact_id": "279bcab509a383dbe31b92a4b3dce98f71f16d817854f1d249d28348cec0db72",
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
 "pseudocode": "// assumes: go_internal_amd64 at 2 calls with inferred arguments\nuint64_t tx2_internal_remotedb___Server__Owner_func1() {\n    uint64_t v1 = rsp;\n    uint64_t v2 = r14;\n    uint64_t v3 = rbp;\n    uint64_t v4 = rdx;\n    while (v1 <= *(uint64_t*)(v2 + 0x10)) {\n        runtime_morestack(/* unknown arguments */);\n        v1 = unknown_rsp_539d10;\n        v2 = unknown_r14_539d10;\n        v3 = unknown_rbp_539d10;\n        v4 = unknown_rdx_539d10;\n    }\n    uint64_t v5 = v1 - 0x10;\n    *(uint64_t*)(v1 - 8) = v3;\n    uint64_t *v6 = *(uint64_t **)(v2 + 0x20);\n    if (v6 != 0 && *v6 == v1 + 8) *v6 = v5;\n    return sync___Mutex__Unlock(*(uint64_t*)(v4 + 8)) /* arguments inferred */;\n}\n",
 "status": "partial"
}