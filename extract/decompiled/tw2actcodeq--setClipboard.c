struct s_630500_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_630500_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 16 calls with inferred arguments
uint64_t main_setClipboard(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_b9f148, g_b9f150, g_b9f158, g_b9f190, g_b9f108, g_b9f1b8, g_b9f0d0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_630714 + 8);
        v4 = *(uint64_t*)(unknown_rsp_630714 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_630714 + 0x18);
        v1 = unknown_rsp_630714;
        v2 = unknown_r14_630714;
        v3 = unknown_rbp_630714;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v5;
    uint64_t v8;
    uint64_t v10;
    uint64_t v9 = syscall_UTF16FromString(v4, v6, v6, &rbx=v8, &rdi=v10) /* arguments inferred */;
    if (v10 != 0) return 0;
    uint64_t v11 = v1 - 0x28;
    *(uint64_t*)v11 = v8;
    uint64_t v12 = v1 - 0x10;
    *(uint64_t*)v12 = v9;
    struct s_630500_1 *v13 = (struct s_630500_1 *)runtime_newobject(&g_64f560) /* arguments inferred */;
    v13->field_0 = 0x42;
    v13->field_8 = *(uint64_t*)v11 << 1;
    uint64_t v14 = syscall___LazyProc__Call(g_b9f148, v13, 2, 2) /* arguments inferred */;
    if (v14 == 0) return 0;
    uint64_t v15 = v1 - 0x18;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = runtime_newobject(&g_64ee40) /* arguments inferred */;
    *(uint64_t*)v16 = *(uint64_t*)v15;
    uint64_t v18;
    uint64_t v17 = syscall___LazyProc__Call(g_b9f150, v16, 1, 1, &rdi=v18) /* arguments inferred */;
    if (v17 == 0) return 0;
    uint64_t v19 = v1 - 0x20;
    *(uint64_t*)v19 = v17;
    runtime_unsafeslice(&g_64da80, v17, *(uint64_t*)v11, /*?*/ v18) /* arguments inferred */;
    if (*(uint64_t*)v12 != *(uint64_t*)v19) runtime_memmove(*(uint64_t*)v19, *(uint64_t*)v12, *(uint64_t*)v11 << 1) /* arguments inferred */;
    uint64_t v20 = runtime_newobject(&g_64ee40) /* arguments inferred */;
    *(uint64_t*)v20 = *(uint64_t*)v15;
    syscall___LazyProc__Call(g_b9f158, v20, 1, 1) /* arguments inferred */;
    uint64_t v21 = runtime_newobject(&g_64ee40) /* arguments inferred */;
    *(uint64_t*)v21 = *(uint64_t*)v7;
    if (syscall___LazyProc__Call(g_b9f190, v21, 1, 1) /* arguments inferred */ == 0) return 0;
    syscall___LazyProc__Call(g_b9f108, 0, 0, 0) /* arguments inferred */;
    struct s_630500_2 *v22 = (struct s_630500_2 *)runtime_newobject(&g_64f560) /* arguments inferred */;
    v22->field_0 = 0xd;
    v22->field_8 = *(uint64_t*)v15;
    syscall___LazyProc__Call(g_b9f1b8, v22, 2, 2) /* arguments inferred */;
    syscall___LazyProc__Call(g_b9f0d0, 0, 0, 0) /* arguments inferred */;
    return 1;
}
