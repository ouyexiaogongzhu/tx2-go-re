// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_main_func1() {
    extern uint64_t g_16cf6b8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint128_t v5 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_af3e60;
        v2 = unknown_r14_af3e60;
        v3 = unknown_rbp_af3e60;
        v4 = unknown_rdx_af3e60;
        v5 = unknown_xmm15_af3e60;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = *(uint64_t*)(v4 + 0x10);
    uint64_t v7 = *(uint64_t*)(v4 + 0x18);
    uint64_t v8 = *(uint64_t*)(v4 + 0x28);
    uint64_t v9 = *(uint64_t*)(v4 + 0x30);
    uint64_t *v10 = *(uint64_t **)(v4 + 8);
    uint64_t v11 = *v10 + 1;
    if ((int64_t)v7 <= (int64_t)v11) {
        uint64_t v12 = v1 - 0x18;
        *(uint128_t*)v12 = v5;
        uint64_t v13 = runtime_convTstring(v8, v9, v7, v11, v6) /* arguments inferred */;
        *(uint64_t*)v12 = (uint64_t)&g_b2b340;
        *(uint64_t*)(v1 - 0x10) = v13;
        fmt_Fprintf(&g_da71c0, g_16cf6b8, &g_bc5b55, 0x13, v12, 1, 1) /* arguments inferred */;
        tx2_internal_console_Exit(2) /* arguments inferred */;
        return 0;
    }
    *v10 = v11;
    if (v7 <= v11) {
        runtime_panicIndex(v11, v9, v7, v11, v6) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    return *(uint64_t*)(v6 + (v11 << 4));
}
