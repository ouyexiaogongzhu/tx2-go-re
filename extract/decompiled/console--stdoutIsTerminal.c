struct s_4e3bc0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t tx2_internal_console_stdoutIsTerminal() {
    extern uint64_t g_197dbe8, g_197e298;
    uint64_t v6;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_4e3c55;
        v2 = unknown_r14_4e3c55;
        v3 = unknown_rbp_4e3c55;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v4 = runtime_newobject(&g_c42e20) /* arguments inferred */;
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)v5 = v4;
    v6 = (g_197dbe8 == 0) ? 0xffffffffffffffff : *(uint64_t*)(*(uint64_t*)(g_197dbe8) + 0x10);
    uint64_t v7 = v1 - 0x18;
    *(uint64_t*)v7 = v6;
    struct s_4e3bc0_1 *v8 = (struct s_4e3bc0_1 *)runtime_newobject(&g_c463e0) /* arguments inferred */;
    v8->field_0 = *(uint64_t*)v7;
    v8->field_8 = *(uint64_t*)v5;
    uint64_t v9 = syscall___LazyProc__Call(g_197e298, v8, 2, 2) /* arguments inferred */;
    return (v9 & 0xffffffffffffff00) | (v9 != 0);
}
