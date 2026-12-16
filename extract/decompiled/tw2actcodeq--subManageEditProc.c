struct s_62a640_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
struct s_62a640_2 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_subManageEditProc(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint64_t g_bf65f8, g_bf65a8, g_b9f198, g_bf6630, g_b9f0c8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = rdi;
    uint64_t v7 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint32_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_62a763 + 8);
        v4 = *(uint32_t*)(unknown_rsp_62a763 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_62a763 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_62a763 + 0x20);
        v1 = unknown_rsp_62a763;
        v2 = unknown_r14_62a763;
        v3 = unknown_rbp_62a763;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint32_t v8 = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint32_t*)v9 = v8;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 0x20;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v7;
    if (v8 != 0x100 || v5 != 0xd) {
        struct s_62a640_2 *v13 = (struct s_62a640_2 *)runtime_newobject(&g_64fd40, v4, v5, v6) /* arguments inferred */;
        v13->field_0 = g_bf6630;
        v13->field_8 = *(uint64_t*)v12;
        v13->field_10 = *(uint32_t*)v9;
        v13->field_18 = *(uint64_t*)v10;
        v13->field_20 = *(uint64_t*)v11;
        return syscall___LazyProc__Call(g_b9f0c8, v13, 5, 5) /* arguments inferred */;
    }
    uint64_t v14 = g_bf65f8;
    uint64_t v15 = v1 - 0x10;
    *(uint64_t*)v15 = v14;
    struct s_62a640_1 *v16 = (struct s_62a640_1 *)runtime_newobject(&g_64faa0, v4, v14, v6) /* arguments inferred */;
    v16->field_0 = g_bf65a8;
    v16->field_8 = 0x111;
    v16->field_10 = (uint64_t)(*(uint64_t*)v15 == *(uint64_t*)v12 ? 0x7d8 : 0x7d2);
    v16->field_18 = 0;
    syscall___LazyProc__Call(g_b9f198, v16, 4, 4) /* arguments inferred */;
    return 0;
}
