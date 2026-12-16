// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main_spLoadTex(uint64_t rax, uint64_t rbx) {
    extern uint8_t g_193afa6;
    extern uint64_t g_18da110, g_18e4428;
    uint64_t v6;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 0x10;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_797c96 + 8);
        v4 = *(uint64_t*)(unknown_rsp_797c96 + 0x10);
        v1 = unknown_rsp_797c96;
        v2 = unknown_r14_797c96;
        v3 = unknown_rbp_797c96;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 0x10;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v5;
    uint64_t v10;
    uint64_t v11;
    uint64_t v9 = io_fs_ReadFile(&g_aaba40, g_18da110, v5, v4, &rdi=v10, &rsi=v11) /* arguments inferred */;
    if (v10 == 0) {
        return main_decodePNG(v9) /* arguments inferred */;
    }
    uint64_t v12 = v1 - 0x30;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = v1 - 0x58;
    *(uint64_t*)v13 = v10;
    uint64_t v14 = v1 - 0x28;
    *(uint128_t*)v14 = unknown_xmm15_797b8d;
    uint64_t v15 = v1 - 0x18;
    *(uint128_t*)v15 = unknown_xmm15_797b8d;
    uint64_t v16 = runtime_convTstring(*(uint64_t*)v8, *(uint64_t*)v7) /* arguments inferred */;
    *(uint64_t*)v14 = (uint64_t)&g_7c3440;
    *(uint64_t*)(v1 - 0x20) = v16;
    uint64_t v17 = *(uint64_t*)v13;
    if (v17 != 0) v17 = *(uint64_t*)(v17 + 8);
    *(uint64_t*)v15 = v17;
    *(uint64_t*)v6 = *(uint64_t*)v12;
    if (g_193afa6 != 0) {
        uint64_t v18 = runtime_concatstring3(v1 - 0x50, &g_7fc0a2, 6, &g_810b46, 0x1c, &g_aaa5a0, 1) /* arguments inferred */;
        fmt_Fprintf(&g_aab880, g_18e4428, v18) /* arguments inferred */;
    }
    return 0;
}
