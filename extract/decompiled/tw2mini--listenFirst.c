// assumes: go_internal_amd64 at 12 calls with inferred arguments
uint64_t main_listenFirst(uint64_t rax, uint64_t rbx) {
    uint64_t v6;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (true) {
        v6 = v1 - 8;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_87fcc4 + 8);
        v5 = *(uint64_t*)(unknown_rsp_87fcc4 + 0x10);
        v1 = unknown_rsp_87fcc4;
        v2 = unknown_r14_87fcc4;
        v3 = unknown_rbp_87fcc4;
    }
    *(uint64_t*)v6 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v8;
    uint64_t v9;
    uint64_t v7 = main_splitHostPort(v4, v5, &rbx=v8, &rcx=v9) /* arguments inferred */;
    uint64_t v10 = v1 - 0x38;
    *(uint64_t*)v10 = v7;
    uint64_t v11 = v1 - 0x50;
    *(uint64_t*)v11 = v8;
    uint64_t v12 = v1 - 0x60;
    *(uint64_t*)v12 = v9;
    uint64_t v13 = 0;
    while ((int64_t)v13 < 0xa) {
        uint64_t v14 = v1 - 0x58;
        *(uint64_t*)v14 = v13;
        uint64_t v15 = v1 - 0x28;
        *(uint128_t*)v15 = unknown_xmm15_87face;
        uint64_t v16 = v1 - 0x18;
        *(uint128_t*)v16 = unknown_xmm15_87face;
        uint64_t v17 = runtime_convTstring(v7) /* arguments inferred */;
        *(uint64_t*)v15 = (uint64_t)&g_8a0de0;
        uint64_t v18 = v1 - 0x20;
        *(uint64_t*)v18 = v17;
        uint64_t v19 = *(uint64_t*)v14 + *(uint64_t*)v12;
        uint64_t v20 = v1 - 0x48;
        *(uint64_t*)v20 = v19;
        uint64_t v21 = runtime_convT64(v19) /* arguments inferred */;
        *(uint64_t*)v16 = (uint64_t)&g_8a0560;
        uint64_t v22 = v1 - 0x10;
        *(uint64_t*)v22 = v21;
        uint64_t v24;
        uint64_t v25;
        uint64_t v23 = fmt_Sprintf(&g_8f47a6, 5, v15, 2, 2, &rbx=v24, &rsi=v25) /* arguments inferred */;
        uint64_t v27;
        uint64_t v28;
        uint64_t v26 = net_Listen(&g_8f40bb, 3, v23, /*?*/ v24, /*?*/ v25, &rbx=v27, &rcx=v28) /* arguments inferred */;
        if (v28 == 0) {
            uint64_t v29 = v1 - 0x30;
            *(uint64_t*)v29 = v26;
            *(uint64_t*)(v1 - 0x40) = v27;
            *(uint128_t*)v15 = unknown_xmm15_87fb8f;
            *(uint128_t*)v16 = unknown_xmm15_87fb8f;
            uint64_t v30 = runtime_convTstring(*(uint64_t*)v10, *(uint64_t*)v11) /* arguments inferred */;
            *(uint64_t*)v15 = (uint64_t)&g_8a0de0;
            *(uint64_t*)v18 = v30;
            uint64_t v31 = runtime_convT64(*(uint64_t*)v20) /* arguments inferred */;
            *(uint64_t*)v16 = (uint64_t)&g_8a0560;
            *(uint64_t*)v22 = v31;
            fmt_Sprintf(&g_8f47a6, 5, v15, 2, 2) /* arguments inferred */;
            return *(uint64_t*)v29;
        }
        v13 = *(uint64_t*)v14 + 1;
        v7 = *(uint64_t*)v10;
    }
    uint64_t v32 = v1 - 0x28;
    *(uint128_t*)v32 = unknown_xmm15_87face;
    uint64_t v33 = v1 - 0x18;
    *(uint128_t*)v33 = unknown_xmm15_87face;
    uint64_t v34 = runtime_convT64(/* unknown arguments */);
    *(uint64_t*)v32 = (uint64_t)&g_8a0560;
    *(uint64_t*)(v1 - 0x20) = v34;
    uint64_t v35 = runtime_convT64(*(uint64_t*)v12 + 9) /* arguments inferred */;
    *(uint64_t*)v33 = (uint64_t)&g_8a0560;
    *(uint64_t*)(v1 - 0x10) = v35;
    fmt_Errorf(&g_909ec5, 0x1a, v32, 2, 2) /* arguments inferred */;
    return 0;
}
