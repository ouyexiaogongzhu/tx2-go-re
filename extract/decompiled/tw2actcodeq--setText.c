struct s_62fae0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_setText(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint64_t g_b9f1e0;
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
        v5 = *(uint64_t*)(unknown_rsp_62fb80 + 8);
        v4 = *(uint64_t*)(unknown_rsp_62fb80 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_62fb80 + 0x18);
        v1 = unknown_rsp_62fb80;
        v2 = unknown_r14_62fb80;
        v3 = unknown_rbp_62fb80;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v5;
    uint64_t v8;
    uint64_t v10;
    uint64_t v9 = syscall_UTF16FromString(v4, v6, v6, &rbx=v8, &rdi=v10) /* arguments inferred */;
    if (v10 != 0) {
        v9 = 0;
    } else if (v8 == 0) {
        runtime_panicIndex(0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    *(uint64_t*)(v1 - 0x18) = v9;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = v9;
    struct s_62fae0_1 *v12 = (struct s_62fae0_1 *)runtime_newobject(&g_64f560) /* arguments inferred */;
    v12->field_0 = *(uint64_t*)v7;
    v12->field_8 = *(uint64_t*)v11;
    return syscall___LazyProc__Call(g_b9f1e0, v12, 2, 2) /* arguments inferred */;
}
