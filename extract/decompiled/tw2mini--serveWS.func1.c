// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main_serveWS_func1() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_880de3;
        v2 = unknown_r14_880de3;
        v3 = unknown_rbp_880de3;
        v4 = unknown_rdx_880de3;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6;
    uint64_t v5 = tx2_internal_miniclient___Session__Run(*(uint64_t*)(v4 + 8), &rbx=v6) /* arguments inferred */;
    bool v7 = v5 == 0;
    if (v7) return v5;
    uint64_t v8 = v1 - 0x18;
    *(uint128_t*)v8 = unknown_xmm15_880d98;
    if (!v7) v5 = *(uint64_t*)(v5 + 8);
    *(uint64_t*)v8 = v5;
    *(uint64_t*)(v1 - 0x10) = v6;
    return log_Printf(&g_8f64a7, 8, v8, 1, 1) /* arguments inferred */;
}
