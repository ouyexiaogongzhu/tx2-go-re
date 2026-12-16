struct s_630880_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t main_acquireSingleInstance() {
    extern uint64_t g_b9f0e0, g_b9f118, g_b9f1e8, g_b9f1c8;
    uint64_t v13;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_630a8a;
        v2 = unknown_r14_630a8a;
        v3 = unknown_rbp_630a8a;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5;
    uint64_t v6;
    uint64_t v4 = syscall_UTF16FromString(&g_6a336f, 0x24, &rbx=v5, &rdi=v6) /* arguments inferred */;
    if (v6 == 0) {
        if (v5 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v6 = 0;
    } else {
        v4 = 0;
    }
    if (v6 != 0) return 1;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = runtime_newobject(&g_64f8c0) /* arguments inferred */;
    *(uint64_t*)(v8 + 0x10) = *(uint64_t*)v7;
    uint64_t v11;
    uint64_t v10;
    uint64_t v9 = syscall___LazyProc__Call(g_b9f0e0, v8, 3, 3, &rcx=v11, &rdi=v10) /* arguments inferred */;
    if (v9 == 0) return 1;
    bool v12 = v11 != (uint64_t)&g_711b20;
    v13 = (v12) ? 0 : *(uint64_t*)v10;
    if (v12 || v13 != 0xb7) return 1;
    uint64_t v15;
    uint64_t v16;
    uint64_t v14 = syscall_UTF16FromString(&g_69b074, 0x12, v13, /*?*/ v10, &rbx=v15, &rdi=v16) /* arguments inferred */;
    if (v16 == 0) {
        if (v15 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v16 = 0;
    } else {
        v14 = 0;
    }
    if (v16 != 0) return 0;
    uint64_t v17 = v1 - 0x20;
    *(uint64_t*)v17 = v14;
    uint64_t v18 = 0;
    while ((int64_t)v18 < 0x14) {
        uint64_t v19 = v1 - 0x30;
        *(uint64_t*)v19 = v18;
        uint64_t v20 = v1 - 0x18;
        *(uint64_t*)v20 = v14;
        uint64_t v21 = runtime_newobject(&g_64f560) /* arguments inferred */;
        *(uint64_t*)(v21 + 8) = *(uint64_t*)v20;
        uint64_t v23;
        uint64_t v25;
        uint64_t v24;
        uint64_t v22 = syscall___LazyProc__Call(g_b9f118, v21, 2, 2, &rbx=v23, &rcx=v25, &rdi=v24) /* arguments inferred */;
        if (v22 != 0) {
            uint64_t v26 = v1 - 0x28;
            *(uint64_t*)v26 = v22;
            struct s_630880_1 *v27 = (struct s_630880_1 *)runtime_newobject(&g_64f560) /* arguments inferred */;
            v27->field_0 = *(uint64_t*)v26;
            v27->field_8 = 9;
            syscall___LazyProc__Call(g_b9f1e8, v27, 2, 2) /* arguments inferred */;
            uint64_t v28 = runtime_newobject(&g_64ee40) /* arguments inferred */;
            *(uint64_t*)v28 = *(uint64_t*)v26;
            syscall___LazyProc__Call(g_b9f1c8, v28, 1, 1) /* arguments inferred */;
            return 0;
        }
        time_Sleep(0x5f5e100, /*?*/ v23, /*?*/ v25, /*?*/ v24) /* arguments inferred */;
        v18 = *(uint64_t*)v19 + 1;
        v14 = *(uint64_t*)v17;
    }
    return 0;
}
