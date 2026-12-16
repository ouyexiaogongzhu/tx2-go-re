// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main_faceInstalled_func1() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_79f7c3;
        v2 = unknown_r14_79f7c3;
        v3 = unknown_rbp_79f7c3;
        v4 = unknown_rdx_79f7c3;
    }
    uint64_t v5 = v1 - 0x38;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t *v6 = *(uint64_t **)(v2 + 0x20);
    if (v6 != 0 && *v6 == v1 + 8) *v6 = v5;
    uint64_t v7 = v1 - 0x18;
    *(uint64_t*)v7 = *(uint64_t*)(v4 + 0x10);
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = *(uint64_t*)(v4 + 8);
    uint64_t v9 = runtime_newobject(&g_7c5260) /* arguments inferred */;
    *(uint64_t*)(v9 + 8) = *(uint64_t*)v7;
    return syscall___LazyProc__Call(*(uint64_t*)v8, v9, 2, 2) /* arguments inferred */;
}
