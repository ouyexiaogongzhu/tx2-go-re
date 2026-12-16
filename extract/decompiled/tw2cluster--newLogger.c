// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_newLogger(uint64_t rax, uint64_t rbx) {
    extern uint64_t g_66b190;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    uint64_t v6 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_5232eb + 8);
        v6 = *(uint64_t*)(unknown_rsp_5232eb + 0x10);
        v1 = unknown_rsp_5232eb;
        v2 = unknown_r14_5232eb;
        v3 = unknown_rbp_5232eb;
        v5 = unknown_xmm15_5232eb;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v7 = v1 - 0x28;
    *(uint128_t*)v7 = v5;
    uint64_t v8 = v1 - 0x18;
    *(uint128_t*)v8 = v5;
    *(uint64_t*)v7 = v4;
    uint64_t v9 = v1 - 0x20;
    *(uint64_t*)v9 = v6;
    *(uint64_t*)v8 = (uint64_t)&g_5631c1;
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = 3;
    uint64_t v12;
    uint64_t v11 = path_filepath_Join(v7, 2, 2, &rbx=v12) /* arguments inferred */;
    uint64_t v13 = v1 - 0x40;
    *(uint64_t*)v13 = v11;
    uint64_t v14 = v1 - 0x48;
    *(uint64_t*)v14 = v12;
    uint64_t v16;
    uint64_t v15 = os_MkdirAll(v11, &rbx=v16) /* arguments inferred */;
    bool v17 = v15 == 0;
    if (!v17) {
        uint64_t v18 = v1 - 0x38;
        *(uint128_t*)v18 = unknown_xmm15_52322c;
        if (!v17) v15 = *(uint64_t*)(v15 + 8);
        *(uint64_t*)v18 = v15;
        *(uint64_t*)(v1 - 0x30) = v16;
        uint64_t v19;
        uint64_t v20;
        uint64_t v21;
        uint64_t v22;
        uint64_t v23;
        uint64_t v24;
        fmt_Fprintf(&g_59d468, g_66b190, &g_56a6a8, 0x1d, v18, 1, 1, &rbx=v19, &rcx=v20, &rdi=v21, &rsi=v22, &r8=v23, &r9=v24) /* arguments inferred */;
        tx2_internal_console_Exit(1, /*?*/ v19, /*?*/ v20, /*?*/ v21, /*?*/ v22, /*?*/ v23, /*?*/ v24) /* arguments inferred */;
    }
    *(uint128_t*)v7 = unknown_xmm15_52322c;
    *(uint128_t*)v8 = unknown_xmm15_52322c;
    *(uint64_t*)v7 = *(uint64_t*)v13;
    *(uint64_t*)v9 = *(uint64_t*)v14;
    *(uint64_t*)v8 = (uint64_t)&g_564938;
    *(uint64_t*)v10 = 0xb;
    uint64_t v25 = path_filepath_Join(v7, 2, 2) /* arguments inferred */;
    return tx2_internal_logg_New(v25) /* arguments inferred */;
}
