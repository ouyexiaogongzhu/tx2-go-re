// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t tx2_internal_server_GMUIRestWiringForTest() {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1964460;
    uint64_t v25;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 - 0xf0 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_9fb499;
        v2 = unknown_r14_9fb499;
        v3 = unknown_rbp_9fb499;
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
    uint64_t v8 = runtime_slicebytetostring(v1 - 0x108, v5, &rbx=v9) /* arguments inferred */;
    uint64_t v10 = v1 - 0xd8;
    *(uint64_t*)v10 = v8;
    *(uint64_t*)(v1 - 0x118) = v9;
    uint64_t v11 = v1 - 0xa8;
    uint64_t v12 = v1 - 0xc8;
    *(uint64_t*)(v1 - 0x180) = v4;
    uint64_t v13 = sub_465614(v8) /* arguments inferred */;
    *(uint64_t*)v11 = (uint64_t)&g_cdf163;
    *(uint64_t*)(v1 - 0xa0) = 0x10;
    *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_cdba82;
    *(uint64_t*)(v1 - 0x90) = 0xe;
    *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_cd8daf;
    *(uint64_t*)(v1 - 0x80) = 0xc;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_cdd083;
    *(uint64_t*)(v1 - 0x70) = 0xf;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_ce5bbd;
    *(uint64_t*)(v1 - 0x60) = 0x14;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_ce8afe;
    *(uint64_t*)(v1 - 0x50) = 0x15;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_cdbc96;
    *(uint64_t*)(v1 - 0x40) = 0xe;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_cd93f7;
    *(uint64_t*)(v1 - 0x30) = 0xc;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_cd5cea;
    *(uint64_t*)(v1 - 0x20) = 9;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_cd8e7b;
    *(uint64_t*)(v1 - 0x10) = 0xc;
    uint64_t v14 = 0;
    uint64_t v15 = 0;
    uint64_t v16 = 0;
    uint64_t v17 = 0;
    while (true) {
        uint64_t v18 = v1 - 0x120;
        *(uint64_t*)v18 = v17;
        uint64_t v19 = v1 - 0x128;
        *(uint64_t*)v19 = v14;
        uint64_t v20 = v1 - 0xe8;
        *(uint64_t*)v20 = v16;
        uint64_t v21 = v1 - 0x110;
        *(uint64_t*)v21 = v15;
        uint64_t v22 = v1 - 0xd0;
        *(uint64_t*)v22 = v11;
        uint64_t v23 = v1 - 0xe0;
        *(uint64_t*)v23 = *(uint64_t*)v11;
        uint64_t v24 = v1 - 0x130;
        *(uint64_t*)v24 = *(uint64_t*)(v11 + 8);
        if ((int64_t)strings_Index(v13) /* arguments inferred */ < 0) {
            v25 = *(uint64_t*)v19;
            v14 = v25 + 1;
            v17 = *(uint64_t*)v18;
            if (v17 < v14) {
                uint64_t v26;
                v16 = runtime_growslice(&g_c42c20, *(uint64_t*)v20, v25, v17, v14, &rbx=v26, &rcx=v17) /* arguments inferred */;
                v14 = v26 + 1;
                v25 = *(uint64_t*)v19;
            } else {
                v16 = *(uint64_t*)v20;
            }
            uint64_t v27 = v16 + (v25 << 4);
            *(uint64_t*)(v27 + 8) = *(uint64_t*)v24;
            if (g_19d7cc0 != 0) {
                v16 = runtime_gcWriteBarrierR8(v16, &rcx=v17, &rsi=v14) /* arguments inferred */;
            } else {
                *(uint64_t*)v27 = *(uint64_t*)v23;
            }
        } else {
            v14 = *(uint64_t*)v19;
            v17 = *(uint64_t*)v18;
            v16 = *(uint64_t*)v20;
        }
        v15 = *(uint64_t*)v21 + 1;
        if ((int64_t)v15 >= 0xa) break;
        v11 = *(uint64_t*)v22 + 0x10;
        v13 = *(uint64_t*)v10;
    }
    if (v14 == 0) {
        *(uint128_t*)v12 = unknown_xmm15_9fb30c;
        uint64_t v28 = v1 - 0xb8;
        *(uint128_t*)v28 = unknown_xmm15_9fb30c;
        uint64_t v29 = runtime_convT64(0xa) /* arguments inferred */;
        *(uint64_t*)v12 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xc0) = v29;
        uint64_t v30 = runtime_convT64(0xa) /* arguments inferred */;
        *(uint64_t*)v28 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xb0) = v30;
        fmt_Sprintf(&g_d040d6, 0x27, v12, 2, 2) /* arguments inferred */;
        return 1;
    }
    uint64_t v31 = strings_Join(v16) /* arguments inferred */;
    runtime_concatstring2(0, &g_ce4a15, 0x13, v31) /* arguments inferred */;
    return 0;
}
