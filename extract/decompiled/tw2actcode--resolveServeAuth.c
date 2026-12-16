// assumes: go_internal_amd64 at 8 calls with inferred arguments
uint64_t main_resolveServeAuth(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint64_t g_d399c8;
    uint8_t v16;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rsi;
    uint64_t v6 = rdi;
    uint64_t v7 = rcx;
    uint64_t v8 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v8;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint8_t*)(v1 + 0x28) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c20e7 + 8);
        v8 = *(uint64_t*)(unknown_rsp_8c20e7 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8c20e7 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_8c20e7 + 0x20);
        v5 = *(uint8_t*)(unknown_rsp_8c20e7 + 0x28);
        v1 = unknown_rsp_8c20e7;
        v2 = unknown_r14_8c20e7;
        v3 = unknown_rbp_8c20e7;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v9 = v1 + 0x28;
    *(uint8_t*)v9 = v5;
    uint64_t v10 = v1 + 0x20;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = v1 + 0x18;
    *(uint64_t*)v11 = v7;
    uint64_t v14;
    uint64_t v13;
    uint64_t v12;
    strings_TrimSpace(v4, v8, v7, v6, v5, &rbx=v14, &rdi=v13, &rsi=v12) /* arguments inferred */;
    if (v14 != 0) return *(uint64_t*)v11;
    uint8_t v15 = *(uint8_t*)v9;
    if (v15 != 0) {
        v16 = main_isLoopbackListenAddr(*(uint64_t*)v11, *(uint64_t*)v10, v15, /*?*/ v13, /*?*/ v12) /* arguments inferred */ ^ 1;
    } else {
        v16 = 0;
    }
    if (v16 != 0) {
        uint64_t v17 = g_d399c8;
        uint64_t v18 = v1 - 0x40;
        *(uint64_t*)v18 = v17;
        uint64_t v19 = v1 - 0x38;
        *(uint128_t*)v19 = unknown_xmm15_8c1f75;
        uint64_t v20 = v1 - 0x28;
        *(uint128_t*)v20 = unknown_xmm15_8c1f75;
        uint64_t v21 = v1 - 0x18;
        *(uint128_t*)v21 = unknown_xmm15_8c1f75;
        uint64_t v22 = runtime_convTstring(*(uint64_t*)v11, *(uint64_t*)v10, v17) /* arguments inferred */;
        *(uint64_t*)v19 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x30) = v22;
        *(uint64_t*)v20 = (uint64_t)&g_8e9340;
        *(uint64_t*)(v1 - 0x20) = (uint64_t)&g_a7d020;
        uint64_t v23 = runtime_convT64(*(uint64_t*)v18) /* arguments inferred */;
        *(uint64_t*)v21 = (uint64_t)&g_8e8a80;
        *(uint64_t*)(v1 - 0x10) = v23;
        fmt_Errorf(&g_972853, 0xa8, v19, 3, 3) /* arguments inferred */;
        return 0;
    }
    if ((uint8_t)main_isLoopbackListenAddr(*(uint64_t*)v11, *(uint64_t*)v10) /* arguments inferred */ == 0) {
        return main_loopbackListenAddr(*(uint64_t*)v11, *(uint64_t*)v10) /* arguments inferred */;
    }
    return *(uint64_t*)v11;
}
