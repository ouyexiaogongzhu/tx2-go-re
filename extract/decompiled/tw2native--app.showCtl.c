struct s_779500_1 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_779500_2 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main___app__showCtl(uint64_t rax, uint64_t rbx, uint8_t *rcx, uint64_t rdi) {
    extern uint64_t g_18e3ef0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint8_t *v5 = rcx;
    uint64_t v6 = rdi;
    uint64_t v7 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v5;
        *(uint8_t*)(v1 + 0x20) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_7795d0 + 8);
        v4 = *(uint64_t*)(unknown_rsp_7795d0 + 0x10);
        v5 = *(uint8_t **)(unknown_rsp_7795d0 + 0x18);
        v6 = *(uint8_t*)(unknown_rsp_7795d0 + 0x20);
        v1 = unknown_rsp_7795d0;
        v2 = unknown_r14_7795d0;
        v3 = unknown_rbp_7795d0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (v4 == 0) return;
    uint8_t v8 = v6;
    if (*v5 == v8) return;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    *v5 = v8;
    if (v8 == 0) {
        struct s_779500_2 *v10 = (struct s_779500_2 *)runtime_newobject(&g_7c5260, v4, v5, v6) /* arguments inferred */;
        v10->field_0 = *(uint64_t*)v9;
        v10->field_8 = 0;
        return syscall___LazyProc__Call(g_18e3ef0, v10, 2, 2) /* arguments inferred */;
    }
    struct s_779500_1 *v11 = (struct s_779500_1 *)runtime_newobject(&g_7c5260, v4, v5, v6) /* arguments inferred */;
    v11->field_0 = *(uint64_t*)v9;
    v11->field_8 = 5;
    return syscall___LazyProc__Call(g_18e3ef0, v11, 2, 2) /* arguments inferred */;
}
