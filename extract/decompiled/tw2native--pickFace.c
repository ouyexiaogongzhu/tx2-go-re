// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_pickFace(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint8_t g_193afa6;
    extern uint64_t g_18e4428;
    uint64_t v7, v13, v15;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    while (v1 - 0x30 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_79f9c0 + 8);
        v5 = *(uint64_t*)(unknown_rsp_79f9c0 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_79f9c0 + 0x18);
        v1 = unknown_rsp_79f9c0;
        v2 = unknown_r14_79f9c0;
        v3 = unknown_rbp_79f9c0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    if (v5 == 0) {
        if (g_193afa6 != 0) {
            v7 = runtime_concatstring3(v1 - 0x68, &g_7fc0a2, 6, &g_8164ea, 0x2e, &g_aaa5a0, 1) /* arguments inferred */;
            fmt_Fprintf(&g_aab880, g_18e4428, v7) /* arguments inferred */;
        }
        return (uint64_t)&g_8016f6;
    }
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = 0;
    while (true) {
        uint64_t v10 = v1 - 0x70;
        *(uint64_t*)v10 = v9;
        uint64_t v11 = v1 - 0x20;
        *(uint64_t*)v11 = v4;
        uint64_t v12 = *(uint64_t*)v4;
        v13 = v1 - 0x28;
        *(uint64_t*)v13 = v12;
        uint64_t v14 = *(uint64_t*)(v4 + 8);
        v15 = v1 - 0x78;
        *(uint64_t*)v15 = v14;
        if ((uint8_t)main_faceInstalled(v12, v14, v9) /* arguments inferred */ != 0) break;
        v9 = *(uint64_t*)v10 + 1;
        if ((int64_t)*(uint64_t*)v8 <= (int64_t)v9) {
            if (g_193afa6 == 0) return (uint64_t)&g_8016f6;
            v7 = runtime_concatstring3(v1 - 0x68, &g_7fc0a2, 6, &g_8164ea, 0x2e, &g_aaa5a0, 1) /* arguments inferred */;
            fmt_Fprintf(&g_aab880, g_18e4428, v7) /* arguments inferred */;
            return (uint64_t)&g_8016f6;
        }
        v4 = *(uint64_t*)v11 + 0x10;
    }
    uint64_t v16 = v1 - 0x18;
    *(uint128_t*)v16 = unknown_xmm15_79f8d4;
    uint64_t v17 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v15) /* arguments inferred */;
    *(uint64_t*)v16 = (uint64_t)&g_7c3440;
    *(uint64_t*)(v1 - 0x10) = v17;
    if (g_193afa6 != 0) {
        uint64_t v18 = runtime_concatstring3(v1 - 0x48, &g_7fc0a2, 6, &g_8053aa, 0x12, &g_aaa5a0, 1) /* arguments inferred */;
        fmt_Fprintf(&g_aab880, g_18e4428, v18) /* arguments inferred */;
    }
    return *(uint64_t*)v13;
}
