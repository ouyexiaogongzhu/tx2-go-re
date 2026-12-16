// assumes: go_internal_amd64 at 12 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main_printEnvWarnings(uint64_t rax) {
    extern uint64_t g_197dbe8;
    uint64_t v5, v18, v19;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0x20;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_c0867a + 8);
        v1 = unknown_rsp_c0867a;
        v2 = unknown_r14_c0867a;
        v3 = unknown_rbp_c0867a;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v8;
    uint64_t v7 = tx2_internal_config_EnvWarnings(v4, &rbx=v8) /* arguments inferred */;
    if (v8 == 0) return;
    uint64_t v9 = v1 - 0x78;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = v1 - 0x48;
    *(uint64_t*)v10 = v7;
    uint64_t v11 = v1 - 0x18;
    *(uint128_t*)v11 = unknown_xmm15_c0848e;
    uint64_t v12 = runtime_convT64(/* unknown arguments */);
    *(uint64_t*)v11 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x10) = v12;
    uint64_t v14;
    uint64_t v15;
    uint64_t v13 = fmt_Sprintf(&g_d4015d, 0x6c, v11, 1, 1, &rbx=v14, &rdi=v15) /* arguments inferred */;
    if (*(uint64_t*)v6 == 0) {
        uint64_t v16 = v1 - 0x28;
        *(uint128_t*)v16 = unknown_xmm15_c084ea;
        uint64_t v17 = runtime_convTstring(v13) /* arguments inferred */;
        *(uint64_t*)v16 = (uint64_t)&g_c42c20;
        *(uint64_t*)v5 = v17;
        fmt_Fprintln(&g_1011dc0, g_197dbe8, v16, 1, 1) /* arguments inferred */;
        v18 = *(uint64_t*)v10;
        v19 = 0;
        while (true) {
            uint64_t v20 = v1 - 0x70;
            *(uint64_t*)v20 = v19;
            uint64_t v21 = v1 - 0x40;
            *(uint64_t*)v21 = v18;
            uint64_t v22 = v1 - 0x38;
            uint64_t v23 = *(uint64_t*)v18;
            uint64_t v24 = *(uint64_t*)(v18 + 8);
            *(uint128_t*)v22 = unknown_xmm15_c08556;
            uint64_t v25 = runtime_concatstring2(0, &g_cd181a, 5, v23, v24) /* arguments inferred */;
            uint64_t v26 = runtime_convTstring(v25) /* arguments inferred */;
            *(uint64_t*)v22 = (uint64_t)&g_c42c20;
            *(uint64_t*)(v1 - 0x30) = v26;
            fmt_Fprintln(&g_1011dc0, g_197dbe8, v22, 1, 1) /* arguments inferred */;
            v19 = *(uint64_t*)v20 + 1;
            if ((int64_t)*(uint64_t*)v9 <= (int64_t)v19) break;
            v18 = *(uint64_t*)v21 + 0x10;
        }
        return;
    }
    tx2_internal_logg___Logger__Info(*(uint64_t*)v6, v13, /*?*/ v14, /*?*/ v15, /*?*/ v14) /* arguments inferred */;
    uint64_t v27 = *(uint64_t*)v10;
    uint64_t v28 = 0;
    while (true) {
        uint64_t v29 = v1 - 0x70;
        *(uint64_t*)v29 = v28;
        uint64_t v30 = v1 - 0x40;
        *(uint64_t*)v30 = v27;
        uint64_t v31 = runtime_concatstring2(v1 - 0x68, &g_cd181a, 5, *(uint64_t*)v27, *(uint64_t*)(v27 + 8)) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v6, v31) /* arguments inferred */;
        v28 = *(uint64_t*)v29 + 1;
        if ((int64_t)*(uint64_t*)v9 <= (int64_t)v28) break;
        v27 = *(uint64_t*)v30 + 0x10;
    }
}
