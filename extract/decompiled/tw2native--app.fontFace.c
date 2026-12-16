// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t main___app__fontFace(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint8_t g_193afa6;
    extern uint64_t g_18e4428;
    uint64_t v9;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t v5 = rbx;
    uint64_t v6 = rdi;
    uint64_t v7 = rax;
    uint64_t v8 = rcx;
    while (true) {
        v9 = v1 - 0x50;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v6;
        *(uint8_t*)(v1 + 0x28) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_77906b + 8);
        v5 = *(uint64_t*)(unknown_rsp_77906b + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_77906b + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_77906b + 0x20);
        v4 = *(uint8_t*)(unknown_rsp_77906b + 0x28);
        v1 = unknown_rsp_77906b;
        v2 = unknown_r14_77906b;
        v3 = unknown_rbp_77906b;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 0x28;
    *(uint8_t*)v10 = v4;
    uint64_t v11 = v1 - 0x80;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 0x20;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 + 8;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = v1 + 0x18;
    *(uint64_t*)v14 = v8;
    uint64_t v15;
    uint64_t v16 = strconv_FormatInt(v5, 0xa, v8, v6, v4, &rbx=v15) /* arguments inferred */;
    uint64_t v17;
    uint64_t v18 = runtime_concatstring3(0, *(uint64_t*)v14, *(uint64_t*)v12, &g_7fab89, 1, v16, /*?*/ v15, &rbx=v17) /* arguments inferred */;
    if (*(uint8_t*)v10 != 0) v18 = runtime_concatstring2(0, v18, &rbx=v17) /* arguments inferred */;
    uint64_t v19 = v1 - 0x98;
    *(uint64_t*)v19 = v17;
    uint64_t v20 = v1 - 0x58;
    *(uint64_t*)v20 = v18;
    uint8_t v21;
    uint64_t v22 = runtime_mapaccess2_faststr(&g_7cdba0, *(uint64_t*)(*(uint64_t*)v13 + 0x50), v18, &rbx=v21) /* arguments inferred */;
    if (v21 != 0) return *(uint64_t*)v22;
    uint64_t v24;
    uint64_t v23;
    uint64_t v25 = main_createFontEx(*(uint64_t*)v11, *(uint8_t*)v10, 0, *(uint64_t*)v14, *(uint64_t*)v12, &rdi=v24, &rsi=v23) /* arguments inferred */;
    if (v25 == 0) v25 = main___app__fontInk(*(uint64_t*)v13, *(uint64_t*)v11, *(uint8_t*)v10, /*?*/ v24, /*?*/ v23) /* arguments inferred */;
    uint64_t v26 = v1 - 0x90;
    *(uint64_t*)v26 = v25;
    if (g_193afa6 != 0) {
        uint64_t v27;
        uint64_t v28 = main_faceOfFont(v25, &rbx=v27) /* arguments inferred */;
        *(uint64_t*)v9 = v28;
        uint64_t v29 = v1 - 0x88;
        *(uint64_t*)v29 = v27;
        uint64_t v30 = v1 - 0x48;
        *(uint128_t*)v30 = unknown_xmm15_778ec0;
        uint64_t v31 = v1 - 0x38;
        *(uint128_t*)v31 = unknown_xmm15_778ec0;
        uint64_t v32 = v1 - 0x28;
        *(uint128_t*)v32 = unknown_xmm15_778ec0;
        uint64_t v33 = v1 - 0x18;
        *(uint128_t*)v33 = unknown_xmm15_778ec0;
        uint64_t v34 = runtime_convTstring(*(uint64_t*)v14, *(uint64_t*)v12) /* arguments inferred */;
        *(uint64_t*)v30 = (uint64_t)&g_7c3440;
        *(uint64_t*)(v1 - 0x40) = v34;
        uint64_t v35 = runtime_convT64(*(uint64_t*)v11) /* arguments inferred */;
        *(uint64_t*)v31 = (uint64_t)&g_7c2cc0;
        *(uint64_t*)(v1 - 0x30) = v35;
        *(uint64_t*)v32 = (uint64_t)&g_7c1c40;
        uint64_t v36 = (uint64_t)*(uint8_t*)v10 * 8 + 0xce1040;
        *(uint64_t*)(v1 - 0x20) = v36;
        uint64_t v37 = runtime_convTstring(*(uint64_t*)v9, *(uint64_t*)v29, v36) /* arguments inferred */;
        *(uint64_t*)v33 = (uint64_t)&g_7c3440;
        *(uint64_t*)(v1 - 0x10) = v37;
        if (g_193afa6 != 0) {
            uint64_t v38 = runtime_concatstring3(v1 - 0x78, &g_7fc0a2, 6, &g_816460, 0x2e, &g_aaa5a0, 1) /* arguments inferred */;
            fmt_Fprintf(&g_aab880, g_18e4428, v38) /* arguments inferred */;
        }
    }
    uint64_t v39 = runtime_mapassign_faststr(&g_7cdba0, *(uint64_t*)(*(uint64_t*)v13 + 0x50), *(uint64_t*)v20, *(uint64_t*)v19) /* arguments inferred */;
    uint64_t v40 = *(uint64_t*)v26;
    *(uint64_t*)v39 = v40;
    return v40;
}
