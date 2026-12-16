// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t main_inkFonts_func1() {
    extern uint8_t g_193afa6;
    extern uint32_t g_193bc50;
    extern uint64_t g_18dadb0, g_18dadb8, g_18dadc0, g_18e5208, g_18e5200, g_18dad70, g_18dad78, g_18dad80, g_18e51f8, g_18e51f0, g_18e5218, g_18e5210, g_18e4428;
    uint64_t v4;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (true) {
        v4 = v1 - 0x10;
        if (v4 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_7a00eb;
        v2 = unknown_r14_7a00eb;
        v3 = unknown_rbp_7a00eb;
    }
    *(uint64_t*)(v1 - 8) = v3;
    main_registerEmbeddedFonts(/* unknown arguments */);
    uint64_t v6;
    uint64_t v5 = main_pickFace(g_18dadb0, g_18dadb8, g_18dadc0, &rbx=v6) /* arguments inferred */;
    g_18e5208 = v6;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v5) /* arguments inferred */;
    } else {
        g_18e5200 = v5;
    }
    uint64_t v8;
    uint64_t v9;
    uint64_t v7 = main_pickFace(g_18dad70, g_18dad78, g_18dad80, &rbx=v8, &rcx=v9) /* arguments inferred */;
    g_18e51f8 = v8;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v7) /* arguments inferred */;
    } else {
        g_18e51f0 = v7;
    }
    uint64_t v11;
    uint64_t v10 = main_pickSeal(v7, /*?*/ v8, /*?*/ v9, &rbx=v11) /* arguments inferred */;
    g_18e5218 = v11;
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrier(v10) /* arguments inferred */;
    } else {
        g_18e5210 = v10;
    }
    uint64_t v12 = v1 - 0x38;
    *(uint128_t*)v12 = unknown_xmm15_79ffca;
    uint64_t v13 = v1 - 0x28;
    *(uint128_t*)v13 = unknown_xmm15_79ffca;
    uint64_t v14 = v1 - 0x18;
    *(uint128_t*)v14 = unknown_xmm15_79ffca;
    uint64_t v15 = runtime_convTstring(g_18e5200, g_18e5208) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_7c3440;
    *(uint64_t*)(v1 - 0x30) = v15;
    uint64_t v16 = runtime_convTstring(g_18e51f0, g_18e51f8, (uint64_t)&g_7c3440) /* arguments inferred */;
    *(uint64_t*)v13 = (uint64_t)&g_7c3440;
    *(uint64_t*)(v1 - 0x20) = v16;
    uint64_t v17 = runtime_convTstring(g_18e5210, g_18e5218, (uint64_t)&g_7c3440) /* arguments inferred */;
    *(uint64_t*)v14 = (uint64_t)&g_7c3440;
    *(uint64_t*)v4 = v17;
    if (g_193afa6 == 0) return v17;
    uint64_t v18 = runtime_concatstring3(v1 - 0x58, &g_7fc0a2, 6, &g_814c22, 0x26, &g_aaa5a0, 1) /* arguments inferred */;
    return fmt_Fprintf(&g_aab880, g_18e4428, v18) /* arguments inferred */;
}
