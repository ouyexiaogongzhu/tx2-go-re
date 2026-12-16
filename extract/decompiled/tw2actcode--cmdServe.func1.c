// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_cmdServe_func1() {
    extern uint64_t g_d8ff60;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint128_t v5 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_8c3c37;
        v2 = unknown_r14_8c3c37;
        v3 = unknown_rbp_8c3c37;
        v4 = unknown_rdx_8c3c37;
        v5 = unknown_xmm15_8c3c37;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = *(uint64_t*)(v4 + 0x18);
    uint64_t v7 = *(uint64_t*)(v4 + 0x10);
    uint64_t v8 = *(uint64_t*)(v4 + 0x28);
    uint64_t v9 = *(uint64_t*)(v4 + 0x30);
    uint64_t *v10 = *(uint64_t **)(v4 + 8);
    uint64_t v11 = *v10 + 1;
    if ((int64_t)v6 <= (int64_t)v11) {
        uint64_t v12 = v1 - 0x20;
        *(uint64_t*)v12 = (uint64_t)v10;
        uint64_t v13 = v1 - 0x28;
        *(uint64_t*)v13 = v7;
        uint64_t v14 = v1 - 0x30;
        *(uint64_t*)v14 = v6;
        uint64_t v15 = v1 - 0x18;
        *(uint128_t*)v15 = v5;
        uint64_t v16 = runtime_convTstring(v8, v9, v6, v11, v7) /* arguments inferred */;
        *(uint64_t*)v15 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x10) = v16;
        uint64_t v19;
        uint64_t v17;
        uint64_t v20;
        uint64_t v18;
        uint64_t v21;
        uint64_t v22;
        fmt_Fprintf(&g_a7e520, g_d8ff60, &g_962d85, 0x1d, v15, 1, 1, &rbx=v19, &rcx=v17, &rdi=v20, &rsi=v18, &r8=v21, &r9=v22) /* arguments inferred */;
        tx2_internal_console_Exit(2, /*?*/ v19, /*?*/ v17, /*?*/ v20, /*?*/ v18, /*?*/ v21, /*?*/ v22) /* arguments inferred */;
        v6 = *(uint64_t*)v14;
        v10 = *(uint64_t **)v12;
        v7 = *(uint64_t*)v13;
    }
    uint64_t v23 = *v10 + 1;
    *v10 = v23;
    if (v6 <= v23) {
        runtime_panicIndex(v23) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    return *(uint64_t*)(v7 + (v23 << 4));
}
