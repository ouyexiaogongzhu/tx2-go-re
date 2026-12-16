// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_cmdRun_func1() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_523c00;
        v2 = unknown_r14_523c00;
        v3 = unknown_rbp_523c00;
        v4 = unknown_rdx_523c00;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = *(uint64_t*)(v4 + 0x10);
    uint64_t v6 = v1 - 0x10;
    *(uint64_t*)v6 = v5;
    uint64_t v7 = v1 - 0x18;
    *(uint64_t*)v7 = *(uint64_t*)(v4 + 0x18);
    runtime_chanrecv1(*(uint64_t*)(v4 + 8), 0, v5) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v6, &g_57084b, 0x89) /* arguments inferred */;
    return runtime_closechan(*(uint64_t*)v7) /* arguments inferred */;
}
