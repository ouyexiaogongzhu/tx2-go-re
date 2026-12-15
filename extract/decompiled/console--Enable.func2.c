// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t tx2_internal_console_Enable_func2() {
    extern uint64_t g_197e2a8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_4e3b35;
        v2 = unknown_r14_4e3b35;
        v3 = unknown_rbp_4e3b35;
        v4 = unknown_rdx_4e3b35;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = *(uint64_t*)(v4 + 8);
    uint64_t v6 = runtime_newobject(&g_c453c0) /* arguments inferred */;
    *(uint64_t*)v6 = *(uint64_t*)v5;
    return syscall___LazyProc__Call(g_197e2a8, v6, 1, 1) /* arguments inferred */;
}
