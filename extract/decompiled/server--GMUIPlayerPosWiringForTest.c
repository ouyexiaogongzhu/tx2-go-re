// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t tx2_internal_server_GMUIPlayerPosWiringForTest() {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1964460;
    uint64_t v24;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 - 0xe0 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_9fbca7;
        v2 = unknown_r14_9fbca7;
        v3 = unknown_rbp_9fbca7;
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
    uint64_t v8 = runtime_slicebytetostring(v1 - 0xf8, v5, &rbx=v9) /* arguments inferred */;
    uint64_t v10 = v1 - 0xc8;
    *(uint64_t*)v10 = v8;
    *(uint64_t*)(v1 - 0x108) = v9;
    uint64_t v11 = v1 - 0x98;
    *(uint64_t*)(v1 - 0x170) = v4;
    uint64_t v12 = sub_465619(v8) /* arguments inferred */;
    *(uint64_t*)v11 = (uint64_t)&g_cd8da3;
    *(uint64_t*)(v1 - 0x90) = 0xc;
    *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_cdd173;
    *(uint64_t*)(v1 - 0x80) = 0xf;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_cdd182;
    *(uint64_t*)(v1 - 0x70) = 0xf;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_cdaece;
    *(uint64_t*)(v1 - 0x60) = 0xe;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_cd8c9b;
    *(uint64_t*)(v1 - 0x50) = 0xc;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_cd56e7;
    *(uint64_t*)(v1 - 0x40) = 9;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_cdba74;
    *(uint64_t*)(v1 - 0x30) = 0xe;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_cd7bea;
    *(uint64_t*)(v1 - 0x20) = 0xb;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_cd7c2c;
    *(uint64_t*)(v1 - 0x10) = 0xb;
    uint64_t v13 = 0;
    uint64_t v14 = 0;
    uint64_t v15 = 0;
    uint64_t v16 = 0;
    while (true) {
        uint64_t v17 = v1 - 0x110;
        *(uint64_t*)v17 = v16;
        uint64_t v18 = v1 - 0x118;
        *(uint64_t*)v18 = v13;
        uint64_t v19 = v1 - 0xd8;
        *(uint64_t*)v19 = v15;
        uint64_t v20 = v1 - 0x100;
        *(uint64_t*)v20 = v14;
        uint64_t v21 = v1 - 0xc0;
        *(uint64_t*)v21 = v11;
        uint64_t v22 = v1 - 0xd0;
        *(uint64_t*)v22 = *(uint64_t*)v11;
        uint64_t v23 = v1 - 0x120;
        *(uint64_t*)v23 = *(uint64_t*)(v11 + 8);
        if ((int64_t)strings_Index(v12) /* arguments inferred */ < 0) {
            v24 = *(uint64_t*)v18;
            v13 = v24 + 1;
            v16 = *(uint64_t*)v17;
            if (v16 < v13) {
                uint64_t v25;
                v15 = runtime_growslice(&g_c42c20, *(uint64_t*)v19, v24, v16, v13, &rbx=v25, &rcx=v16) /* arguments inferred */;
                v13 = v25 + 1;
                v24 = *(uint64_t*)v18;
            } else {
                v15 = *(uint64_t*)v19;
            }
            uint64_t v26 = v15 + (v24 << 4);
            *(uint64_t*)(v26 + 8) = *(uint64_t*)v23;
            if (g_19d7cc0 != 0) {
                v15 = runtime_gcWriteBarrierR8(v15, &rcx=v16, &rsi=v13) /* arguments inferred */;
            } else {
                *(uint64_t*)v26 = *(uint64_t*)v22;
            }
        } else {
            v13 = *(uint64_t*)v18;
            v16 = *(uint64_t*)v17;
            v15 = *(uint64_t*)v19;
        }
        v14 = *(uint64_t*)v20 + 1;
        if ((int64_t)v14 >= 9) break;
        v11 = *(uint64_t*)v21 + 0x10;
        v12 = *(uint64_t*)v10;
    }
    if (v13 == 0) {
        uint64_t v27 = v1 - 0xb8;
        *(uint128_t*)v27 = unknown_xmm15_9fbb11;
        uint64_t v28 = v1 - 0xa8;
        *(uint128_t*)v28 = unknown_xmm15_9fbb11;
        uint64_t v29 = runtime_convT64(9) /* arguments inferred */;
        *(uint64_t*)v27 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xb0) = v29;
        uint64_t v30 = runtime_convT64(9) /* arguments inferred */;
        *(uint64_t*)v28 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xa0) = v30;
        fmt_Sprintf(&g_d11df4, 0x34, v27, 2, 2) /* arguments inferred */;
        return 1;
    }
    uint64_t v31 = strings_Join(v15) /* arguments inferred */;
    runtime_concatstring2(0, &g_ce4a15, 0x13, v31) /* arguments inferred */;
    return 0;
}
