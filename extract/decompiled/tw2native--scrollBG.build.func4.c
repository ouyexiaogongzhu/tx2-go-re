// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main___scrollBG__build_func4() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint128_t v5 = xmm0;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        runtime_morestack(/* unknown arguments */);
        v5 = (uint128_t)*(uint64_t*)(unknown_rsp_78f140 + 8);
        v1 = unknown_rsp_78f140;
        v2 = unknown_r14_78f140;
        v3 = unknown_rbp_78f140;
        v4 = unknown_rdx_78f140;
    }
    *(uint64_t*)(v1 - 8) = v3;
    return main___scrollBG__peak(*(uint64_t*)(v4 + 8), *(uint64_t*)(v4 + 0x10), *(uint64_t*)(*(uint64_t*)(v4 + 0x28) + 0x18)) /* arguments inferred */;
}
