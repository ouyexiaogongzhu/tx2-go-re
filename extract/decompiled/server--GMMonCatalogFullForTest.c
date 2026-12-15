// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t tx2_internal_server_GMMonCatalogFullForTest() {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1964460;
    uint64_t v29;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 - 0x80 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_9fcfc7;
        v2 = unknown_r14_9fcfc7;
        v3 = unknown_rbp_9fcfc7;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5;
    uint64_t v4 = embed_FS_ReadFile(g_1964460, &g_cd6b12, 0xa, &rdi=v5) /* arguments inferred */;
    if (v5 != 0) {
        uint64_t v6 = ((uint64_t (*)())*(uint64_t*)(v5 + 0x18))(/* unknown arguments */);
        runtime_concatstring2(0, &g_cf66b2, 0x1c, v6) /* arguments inferred */;
        return 0;
    }
    uint64_t v8;
    uint64_t v7 = runtime_slicebytetostring(v1 - 0x98, v4, &rbx=v8) /* arguments inferred */;
    uint64_t v9 = v1 - 0x68;
    *(uint64_t*)v9 = v7;
    uint64_t v10 = v1 - 0xa8;
    *(uint64_t*)v10 = v8;
    if ((int64_t)strings_Index(v7) /* arguments inferred */ >= 0) return 0;
    uint64_t v11 = v1 - 0x38;
    *(uint128_t*)v11 = unknown_xmm15_9fccf2;
    uint64_t v12 = v1 - 0x28;
    *(uint128_t*)v12 = unknown_xmm15_9fccf2;
    uint64_t v13 = v1 - 0x18;
    *(uint128_t*)v13 = unknown_xmm15_9fccf2;
    *(uint64_t*)v11 = (uint64_t)&g_cdb88a;
    *(uint64_t*)(v1 - 0x30) = 0xe;
    *(uint64_t*)v12 = (uint64_t)&g_d0acb0;
    *(uint64_t*)(v1 - 0x20) = 0x2d;
    *(uint64_t*)v13 = (uint64_t)&g_cd4b66;
    *(uint64_t*)(v1 - 0x10) = 8;
    uint64_t v14 = 0;
    uint64_t v15 = 0;
    uint64_t v16 = 0;
    uint64_t v17 = 0;
    while (true) {
        uint64_t v18 = v1 - 0xa0;
        *(uint64_t*)v18 = v15;
        uint64_t v19 = v1 - 0x60;
        *(uint64_t*)v19 = v11;
        uint64_t v20 = v1 - 0xb8;
        *(uint64_t*)v20 = v16;
        uint64_t v21 = v1 - 0x78;
        *(uint64_t*)v21 = v17;
        uint64_t v22 = v1 - 0xb0;
        *(uint64_t*)v22 = v14;
        uint64_t v23 = *(uint64_t*)v11;
        uint64_t v24 = v1 - 0x70;
        *(uint64_t*)v24 = v23;
        uint64_t v25 = *(uint64_t*)(v11 + 8);
        uint64_t v26 = v1 - 0xc0;
        *(uint64_t*)v26 = v25;
        uint64_t v28;
        int64_t v27 = strings_Index(*(uint64_t*)v9, *(uint64_t*)v10, v23, v25, v17, v23, &r8=v28) /* arguments inferred */;
        if (v27 < 0) {
            v29 = *(uint64_t*)v20;
            v16 = v29 + 1;
            v14 = *(uint64_t*)v22;
            if (v14 < v16) {
                uint64_t v30;
                v17 = runtime_growslice(&g_c42c20, *(uint64_t*)v21, v29, v14, v16, /*?*/ v28, &rbx=v30, &rcx=v14) /* arguments inferred */;
                v16 = v30 + 1;
                v29 = *(uint64_t*)v20;
            } else {
                v17 = *(uint64_t*)v21;
            }
            uint64_t v31 = v17 + (v29 << 4);
            *(uint64_t*)(v31 + 8) = *(uint64_t*)v26;
            if (g_19d7cc0 != 0) {
                v17 = runtime_gcWriteBarrierR8(v17, &rcx=v14, &rsi=v16) /* arguments inferred */;
            } else {
                *(uint64_t*)v31 = *(uint64_t*)v24;
            }
        } else {
            v16 = *(uint64_t*)v20;
            v14 = *(uint64_t*)v22;
            v17 = *(uint64_t*)v21;
        }
        v15 = *(uint64_t*)v18 + 1;
        if ((int64_t)v15 >= 3) break;
        v11 = *(uint64_t*)v19 + 0x10;
    }
    if (v16 == 0) {
        uint64_t v32 = v1 - 0x58;
        *(uint128_t*)v32 = unknown_xmm15_9fce31;
        uint64_t v33 = v1 - 0x48;
        *(uint128_t*)v33 = unknown_xmm15_9fce31;
        uint64_t v34 = runtime_convT64(3) /* arguments inferred */;
        *(uint64_t*)v32 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x50) = v34;
        uint64_t v35 = runtime_convT64(3) /* arguments inferred */;
        *(uint64_t*)v33 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x40) = v35;
        fmt_Sprintf(&g_d18c81, 0x3c, v32, 2, 2) /* arguments inferred */;
        return 1;
    }
    uint64_t v36 = strings_Join(v17) /* arguments inferred */;
    runtime_concatstring2(0, &g_ce4a15, 0x13, v36) /* arguments inferred */;
    return 0;
}
