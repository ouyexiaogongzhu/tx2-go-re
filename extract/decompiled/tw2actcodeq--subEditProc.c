struct s_626de0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_626de0_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_subEditProc(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint64_t g_bf6620, g_b9f198, g_bf6628, g_b9f0c8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rdi;
    uint64_t v6 = rax;
    uint64_t v7 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint32_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_626ee3 + 8);
        v4 = *(uint32_t*)(unknown_rsp_626ee3 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_626ee3 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_626ee3 + 0x20);
        v1 = unknown_rsp_626ee3;
        v2 = unknown_r14_626ee3;
        v3 = unknown_rbp_626ee3;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint32_t v8 = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint32_t*)v9 = v8;
    uint64_t v10 = v1 + 0x20;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v7;
    if (v8 != 0x100 || v7 != 0xd) {
        struct s_626de0_2 *v13 = (struct s_626de0_2 *)runtime_newobject(&g_64fd40, v4, v7, v5) /* arguments inferred */;
        v13->field_0 = g_bf6628;
        v13->field_8 = *(uint64_t*)v11;
        v13->field_10 = *(uint32_t*)v9;
        v13->field_18 = *(uint64_t*)v12;
        v13->field_20 = *(uint64_t*)v10;
        return syscall___LazyProc__Call(g_b9f0c8, v13, 5, 5) /* arguments inferred */;
    }
    struct s_626de0_1 *v14 = (struct s_626de0_1 *)runtime_newobject(&g_64faa0, v4, v7, v5) /* arguments inferred */;
    v14->field_0 = g_bf6620;
    v14->field_8 = 0x111;
    v14->field_10 = 0x3eb;
    v14->field_18 = 0;
    syscall___LazyProc__Call(g_b9f198, v14, 4, 4) /* arguments inferred */;
    return 0;
}
