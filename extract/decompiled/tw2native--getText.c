struct s_7793e0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 8 calls with inferred arguments
uint64_t main_getText(uint64_t rax) {
    extern uint64_t g_18e3e00, g_18e3e08;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7794e0 + 8);
        v1 = unknown_rsp_7794e0;
        v2 = unknown_r14_7794e0;
        v3 = unknown_rbp_7794e0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint64_t v6 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    *(uint64_t*)v6 = *(uint64_t*)v5;
    uint64_t v7 = syscall___LazyProc__Call(g_18e3e00, v6, 1, 1) /* arguments inferred */;
    if (v7 == 0) return 0;
    uint64_t v8 = v1 - 0x20;
    *(uint64_t*)v8 = v7 + 1;
    uint64_t v9 = runtime_makeslice(&g_7c3500, v7 + 1, v7 + 1) /* arguments inferred */;
    if (*(uint64_t*)v8 == 0) {
        runtime_panicIndex(0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = v1 - 0x18;
    *(uint64_t*)v11 = v9;
    struct s_7793e0_1 *v12 = (struct s_7793e0_1 *)runtime_newobject(&g_7c57a0) /* arguments inferred */;
    v12->field_0 = *(uint64_t*)v5;
    v12->field_8 = *(uint64_t*)v11;
    v12->field_10 = *(uint64_t*)v8;
    syscall___LazyProc__Call(g_18e3e08, v12, 3, 3) /* arguments inferred */;
    return syscall_UTF16ToString(*(uint64_t*)v10, *(uint64_t*)v8, *(uint64_t*)v8) /* arguments inferred */;
}
