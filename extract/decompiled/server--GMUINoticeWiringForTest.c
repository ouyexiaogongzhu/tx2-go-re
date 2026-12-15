// assumes: go_internal_amd64 at 15 calls with inferred arguments
uint64_t tx2_internal_server_GMUINoticeWiringForTest() {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1964460;
    uint64_t v26;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 - 0x100 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_9fdce1;
        v2 = unknown_r14_9fdce1;
        v3 = unknown_rbp_9fdce1;
    }
    uint64_t v4 = v1 - 8;
    *(uint64_t*)v4 = v3;
    uint64_t v6;
    uint64_t v5 = embed_FS_ReadFile(g_1964460, &g_cd6b12, 0xa, &rdi=v6) /* arguments inferred */;
    if (v6 != 0) {
        uint64_t v7 = ((uint64_t (*)())*(uint64_t*)(v6 + 0x18))(/* unknown arguments */);
        runtime_concatstring2(0, &g_cf66b2, 0x1c, v7) /* arguments inferred */;
        return 0;
    }
    uint64_t v9;
    uint64_t v8 = runtime_slicebytetostring(v1 - 0x118, v5, &rbx=v9) /* arguments inferred */;
    uint64_t v10 = v1 - 0xe8;
    *(uint64_t*)v10 = v8;
    uint64_t v11 = v1 - 0x128;
    *(uint64_t*)v11 = v9;
    uint64_t v12 = v1 - 0xb8;
    uint64_t v13 = v1 - 0xc8;
    *(uint64_t*)(v1 - 0x190) = v4;
    uint64_t v14 = sub_46560f(v8) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_ce2918;
    *(uint64_t*)(v1 - 0xb0) = 0x12;
    *(uint64_t*)(v1 - 0xa8) = (uint64_t)&g_cdf183;
    *(uint64_t*)(v1 - 0xa0) = 0x10;
    *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_cdaec0;
    *(uint64_t*)(v1 - 0x90) = 0xe;
    *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_cd7bd4;
    *(uint64_t*)(v1 - 0x80) = 0xb;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_cd7bc9;
    *(uint64_t*)(v1 - 0x70) = 0xb;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_cda6e5;
    *(uint64_t*)(v1 - 0x60) = 0xd;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_cd8dbb;
    *(uint64_t*)(v1 - 0x50) = 0xc;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_ce9b12;
    *(uint64_t*)(v1 - 0x40) = 0x15;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_ce89d8;
    *(uint64_t*)(v1 - 0x30) = 0x15;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_cdbbe0;
    *(uint64_t*)(v1 - 0x20) = 0xe;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_ceacfa;
    *(uint64_t*)(v1 - 0x10) = 0x16;
    uint64_t v15 = 0;
    uint64_t v16 = 0;
    uint64_t v17 = 0;
    uint64_t v18 = 0;
    while (true) {
        uint64_t v19 = v1 - 0x138;
        *(uint64_t*)v19 = v18;
        uint64_t v20 = v1 - 0x140;
        *(uint64_t*)v20 = v15;
        uint64_t v21 = v1 - 0xf8;
        *(uint64_t*)v21 = v17;
        uint64_t v22 = v1 - 0x120;
        *(uint64_t*)v22 = v16;
        uint64_t v23 = v1 - 0xe0;
        *(uint64_t*)v23 = v12;
        uint64_t v24 = v1 - 0xf0;
        *(uint64_t*)v24 = *(uint64_t*)v12;
        uint64_t v25 = v1 - 0x130;
        *(uint64_t*)v25 = *(uint64_t*)(v12 + 8);
        if ((int64_t)strings_Index(v14) /* arguments inferred */ < 0) {
            v26 = *(uint64_t*)v20;
            v15 = v26 + 1;
            v18 = *(uint64_t*)v19;
            if (v18 < v15) {
                uint64_t v27;
                v17 = runtime_growslice(&g_c42c20, *(uint64_t*)v21, v26, v18, v15, &rbx=v27, &rcx=v18) /* arguments inferred */;
                v15 = v27 + 1;
                v26 = *(uint64_t*)v20;
            } else {
                v17 = *(uint64_t*)v21;
            }
            uint64_t v28 = v17 + (v26 << 4);
            *(uint64_t*)(v28 + 8) = *(uint64_t*)v25;
            if (g_19d7cc0 != 0) {
                v17 = runtime_gcWriteBarrierR8(v17, &rcx=v18, &rsi=v15) /* arguments inferred */;
            } else {
                *(uint64_t*)v28 = *(uint64_t*)v24;
            }
        } else {
            v15 = *(uint64_t*)v20;
            v18 = *(uint64_t*)v19;
            v17 = *(uint64_t*)v21;
        }
        v16 = *(uint64_t*)v22 + 1;
        if ((int64_t)v16 >= 0xb) break;
        v12 = *(uint64_t*)v23 + 0x10;
        v14 = *(uint64_t*)v10;
    }
    if (v15 != 0) {
        uint64_t v29 = strings_Join(v17) /* arguments inferred */;
        runtime_concatstring2(0, &g_ce4a15, 0x13, v29) /* arguments inferred */;
        return 0;
    }
    if ((uint8_t)tx2_internal_server_gmUIPageSiblingOK(*(uint64_t*)v10, *(uint64_t*)v11) /* arguments inferred */ == 0) return 0;
    uint64_t v30 = v1 - 0xd8;
    *(uint128_t*)v30 = unknown_xmm15_9fdbe9;
    *(uint128_t*)v13 = unknown_xmm15_9fdbe9;
    uint64_t v31 = runtime_convT64(0xb) /* arguments inferred */;
    *(uint64_t*)v30 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0xd0) = v31;
    uint64_t v32 = runtime_convT64(0xb) /* arguments inferred */;
    *(uint64_t*)v13 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0xc0) = v32;
    fmt_Sprintf(&g_d0dcfc, 0x30, v30, 2, 2) /* arguments inferred */;
    return 1;
}
