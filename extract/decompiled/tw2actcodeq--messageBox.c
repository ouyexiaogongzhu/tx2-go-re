struct s_630740_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_messageBox(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint64_t g_b9f180;
    uint64_t v16, v17, v18, v19;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rdi;
    uint64_t v6 = rsi;
    uint64_t v7 = rax;
    uint64_t v8 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v5;
        *(uint64_t*)(v1 + 0x28) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_630842 + 8);
        v4 = *(uint64_t*)(unknown_rsp_630842 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_630842 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_630842 + 0x20);
        v6 = *(uint64_t*)(unknown_rsp_630842 + 0x28);
        v1 = unknown_rsp_630842;
        v2 = unknown_r14_630842;
        v3 = unknown_rbp_630842;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v9 = v1 + 0x20;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 0x28;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v7;
    uint64_t v12;
    uint64_t v15;
    uint64_t v13;
    uint64_t v14 = syscall_UTF16FromString(v4, v8, v8, v5, v6, &rbx=v12, &rcx=v15, &rdi=v13) /* arguments inferred */;
    if (v13 != 0) {
        v14 = 0;
        v16 = v1 - 0x20;
        *(uint64_t*)v16 = v14;
        v19 = syscall_UTF16FromString(*(uint64_t*)v9, *(uint64_t*)v10, /*?*/ v15, /*?*/ v13, &rbx=v17, &rdi=v18) /* arguments inferred */;
        if (v18 == 0) {
            if (v17 == 0) {
                runtime_panicIndex(0) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
            goto L_6307ae;
        }
        v19 = 0;
    } else {
        if (v12 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v16 = v1 - 0x20;
        *(uint64_t*)v16 = v14;
        v19 = syscall_UTF16FromString(*(uint64_t*)v9, *(uint64_t*)v10, /*?*/ v15, /*?*/ v13, &rbx=v17, &rdi=v18) /* arguments inferred */;
        if (v18 == 0) {
            if (v17 == 0) {
                runtime_panicIndex(0) /* arguments inferred */;
                __no_fallthrough(); /* inferred after call */
            }
        } else {
            v19 = 0;
        }
    }
L_6307ae:
    *(uint64_t*)(v1 - 0x28) = v19;
    uint64_t v20 = v1 - 0x10;
    *(uint64_t*)v20 = *(uint64_t*)v16;
    uint64_t v21 = v1 - 0x18;
    *(uint64_t*)v21 = v19;
    struct s_630740_1 *v22 = (struct s_630740_1 *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    v22->field_0 = *(uint64_t*)v11;
    v22->field_8 = *(uint64_t*)v20;
    v22->field_10 = *(uint64_t*)v21;
    v22->field_18 = 0x10;
    return syscall___LazyProc__Call(g_b9f180, v22, 4, 4) /* arguments inferred */;
}
