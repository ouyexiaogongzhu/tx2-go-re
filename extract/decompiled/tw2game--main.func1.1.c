// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_main_func1_1() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_5177f2;
        v2 = unknown_r14_5177f2;
        v3 = unknown_rbp_5177f2;
        v4 = unknown_rdx_5177f2;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = *(uint64_t*)(v4 + 0x20);
    uint64_t v6 = v1 - 0x18;
    uint64_t v7 = *(uint64_t*)(v4 + 0x10);
    uint64_t v8 = *(uint64_t*)(v4 + 0x18);
    *(uint64_t*)v6 = v5;
    uint64_t v9 = v1 - 0x10;
    *(uint64_t*)v9 = *(uint64_t*)(v4 + 8);
    uint64_t v10 = runtime_concatstring3(0, &g_5511b5, 0x15, v7, v8, &g_55289b, 0x18, v5) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v9, v10) /* arguments inferred */;
    return runtime_closechan(*(uint64_t*)v6) /* arguments inferred */;
}
