struct s_62f9c0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 8 calls with inferred arguments
uint64_t main_getText(uint64_t rax) {
    extern uint64_t g_b9f140, g_b9f138;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_62fac0 + 8);
        v1 = unknown_rsp_62fac0;
        v2 = unknown_r14_62fac0;
        v3 = unknown_rbp_62fac0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint64_t v6 = runtime_newobject(&g_64ee40) /* arguments inferred */;
    *(uint64_t*)v6 = *(uint64_t*)v5;
    uint64_t v7 = syscall___LazyProc__Call(g_b9f140, v6, 1, 1) /* arguments inferred */;
    if ((int32_t)v7 <= 0) return 0;
    uint64_t v8 = v1 - 0x28;
    *(uint64_t*)v8 = v7;
    uint64_t v9 = v1 - 0x20;
    *(uint64_t*)v9 = v7 + 1;
    uint64_t v10 = runtime_makeslice(&g_64da80, v7 + 1, v7 + 1) /* arguments inferred */;
    if (*(uint64_t*)v9 == 0) {
        runtime_panicIndex(0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = v1 - 0x18;
    *(uint64_t*)v12 = v10;
    struct s_62f9c0_1 *v13 = (struct s_62f9c0_1 *)runtime_newobject(&g_64f8c0) /* arguments inferred */;
    v13->field_0 = *(uint64_t*)v5;
    v13->field_8 = *(uint64_t*)v12;
    v13->field_10 = *(uint64_t*)v8 + 1;
    syscall___LazyProc__Call(g_b9f138, v13, 3, 3) /* arguments inferred */;
    return syscall_UTF16ToString(*(uint64_t*)v11, *(uint64_t*)v9, *(uint64_t*)v9) /* arguments inferred */;
}
