struct s_7a9d20_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_drawText(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint64_t g_18e3da8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = rdi;
    uint64_t v7 = rax;
    uint64_t v8 = rsi;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint64_t*)(v1 + 0x28) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_7a9ded + 8);
        v4 = *(uint64_t*)(unknown_rsp_7a9ded + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_7a9ded + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_7a9ded + 0x20);
        v8 = *(uint64_t*)(unknown_rsp_7a9ded + 0x28);
        v1 = unknown_rsp_7a9ded;
        v2 = unknown_r14_7a9ded;
        v3 = unknown_rbp_7a9ded;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    if (v5 == 0) return;
    uint64_t v9 = v1 + 0x20;
    *(uint64_t*)v9 = v6;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v7;
    uint64_t v11 = v1 + 0x28;
    *(uint64_t*)v11 = v8;
    uint64_t v12 = syscall_StringToUTF16Ptr(v4, v5, v5, v6, v8) /* arguments inferred */;
    uint64_t v13 = v1 - 0x10;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = v1 - 0x18;
    *(uint64_t*)v14 = *(uint64_t*)v9;
    struct s_7a9d20_1 *v15 = (struct s_7a9d20_1 *)runtime_newobject(&g_7c5ec0) /* arguments inferred */;
    v15->field_0 = *(uint64_t*)v10;
    v15->field_8 = *(uint64_t*)v13;
    v15->field_10 = 0xffffffffffffffff;
    v15->field_18 = *(uint64_t*)v14;
    v15->field_20 = *(uint64_t*)v11;
    return syscall___LazyProc__Call(g_18e3da8, v15, 5, 5) /* arguments inferred */;
}
