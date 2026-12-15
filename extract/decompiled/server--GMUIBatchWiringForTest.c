// assumes: go_internal_amd64 at 22 calls with inferred arguments
uint64_t tx2_internal_server_GMUIBatchWiringForTest() {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1964460;
    uint64_t v22, v23, v26, v42, v44;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 - 0x130 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_9fc65a;
        v2 = unknown_r14_9fc65a;
        v3 = unknown_rbp_9fc65a;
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
    uint64_t v8 = runtime_slicebytetostring(v1 - 0x138, v5) /* arguments inferred */;
    uint64_t v10;
    uint64_t v9 = strings_Replace(v8, &rbx=v10) /* arguments inferred */;
    uint64_t v11 = v1 - 0x118;
    *(uint64_t*)v11 = v9;
    uint64_t v12 = v1 - 0x170;
    *(uint64_t*)v12 = v10;
    uint64_t v13 = v1 - 0x88;
    *(uint64_t*)(v1 - 0x1c0) = v4;
    uint64_t v14 = sub_465622(v9) /* arguments inferred */;
    *(uint64_t*)v13 = (uint64_t)&g_ce0b75;
    *(uint64_t*)(v1 - 0x80) = 0x11;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_cd8be7;
    *(uint64_t*)(v1 - 0x70) = 0xc;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_cee7fc;
    *(uint64_t*)(v1 - 0x60) = 0x18;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_cdba66;
    *(uint64_t*)(v1 - 0x50) = 0xe;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_ce68f1;
    *(uint64_t*)(v1 - 0x40) = 0x14;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_ce4a4e;
    *(uint64_t*)(v1 - 0x30) = 0x13;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_ce0b64;
    *(uint64_t*)(v1 - 0x20) = 0x11;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_ce7e08;
    *(uint64_t*)(v1 - 0x10) = 0x15;
    uint64_t v15 = 0;
    uint64_t v16 = 0;
    uint64_t v17 = 0;
    uint64_t v18 = 0;
    while (true) {
        uint64_t v19 = v1 - 0x150;
        *(uint64_t*)v19 = v16;
        uint64_t v20 = v1 - 0x158;
        *(uint64_t*)v20 = v15;
        uint64_t v21 = v1 - 0x108;
        *(uint64_t*)v21 = v17;
        v22 = v1 - 0x140;
        *(uint64_t*)v22 = v18;
        v23 = v1 - 0xf0;
        *(uint64_t*)v23 = v13;
        uint64_t v24 = v1 - 0x100;
        *(uint64_t*)v24 = *(uint64_t*)v13;
        uint64_t v25 = v1 - 0x148;
        *(uint64_t*)v25 = *(uint64_t*)(v13 + 8);
        if ((int64_t)strings_Index(v14) /* arguments inferred */ < 0) {
            v26 = *(uint64_t*)v20;
            v15 = v26 + 1;
            v16 = *(uint64_t*)v19;
            if (v16 < v15) {
                uint64_t v27;
                v17 = runtime_growslice(&g_c42c20, *(uint64_t*)v21, v26, v16, v15, &rbx=v27, &rcx=v16) /* arguments inferred */;
                v15 = v27 + 1;
                v26 = *(uint64_t*)v20;
            } else {
                v17 = *(uint64_t*)v21;
            }
            uint64_t v28 = v17 + (v26 << 4);
            *(uint64_t*)(v28 + 8) = *(uint64_t*)v25;
            if (g_19d7cc0 != 0) {
                v17 = runtime_gcWriteBarrierR8(v17, &rcx=v16, &rsi=v15) /* arguments inferred */;
            } else {
                *(uint64_t*)v28 = *(uint64_t*)v24;
            }
        } else {
            v15 = *(uint64_t*)v20;
            v16 = *(uint64_t*)v19;
            v17 = *(uint64_t*)v21;
        }
        v18 = *(uint64_t*)v22 + 1;
        if ((int64_t)v18 >= 8) break;
        v13 = *(uint64_t*)v23 + 0x10;
        v14 = *(uint64_t*)v11;
    }
    if (v15 != 0) {
        uint64_t v29 = strings_Join(v17) /* arguments inferred */;
        runtime_concatstring2(0, &g_ce4a15, 0x13, v29) /* arguments inferred */;
        return 0;
    }
    if ((int64_t)strings_Index(*(uint64_t*)v11, *(uint64_t*)v12, &g_d1acd0, 0x3e) /* arguments inferred */ < 0) return 0;
    uint64_t v30 = strings_Index(*(uint64_t*)v11, *(uint64_t*)v12, &g_cf1f4e, 0x1a) /* arguments inferred */;
    if ((int64_t)v30 < 0) return 0;
    if (*(uint64_t*)v12 < v30) {
        runtime_panicSliceB(v30) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v31 = *(uint64_t*)v12 - v30;
    uint64_t v32 = v1 - 0x160;
    *(uint64_t*)v32 = v31;
    uint64_t v33 = (v30 & (uint64_t)((int64_t)(0 - v31) >> 63)) + *(uint64_t*)v11;
    uint64_t v34 = v1 - 0x110;
    *(uint64_t*)v34 = v33;
    uint64_t v35 = strings_Index(v33, v31, &g_cd0c5b, 3) /* arguments inferred */;
    if ((int64_t)v35 <= 0) {
        v35 = *(uint64_t*)v32;
    } else if (v35 > *(uint64_t*)v32) {
        runtime_panicSliceAlen(v35) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    *(uint64_t*)v32 = v35;
    uint64_t v36 = v1 - 0xc8;
    *(uint128_t*)v36 = unknown_xmm15_9fc3cb;
    uint64_t v37 = v1 - 0xb8;
    *(uint128_t*)v37 = unknown_xmm15_9fc3cb;
    uint64_t v38 = v1 - 0xa8;
    *(uint128_t*)v38 = unknown_xmm15_9fc3cb;
    uint64_t v39 = v1 - 0x98;
    *(uint128_t*)v39 = unknown_xmm15_9fc3cb;
    *(uint64_t*)v36 = (uint64_t)&g_cea2aa;
    *(uint64_t*)(v1 - 0xc0) = 0x16;
    *(uint64_t*)v37 = (uint64_t)&g_cec211;
    *(uint64_t*)(v1 - 0xb0) = 0x17;
    *(uint64_t*)v38 = (uint64_t)&g_cea2c0;
    *(uint64_t*)(v1 - 0xa0) = 0x16;
    *(uint64_t*)v39 = (uint64_t)&g_ce5bbd;
    *(uint64_t*)(v1 - 0x90) = 0x14;
    uint64_t v40 = 0;
    while (true) {
        *(uint64_t*)v22 = v40;
        *(uint64_t*)v23 = v36;
        uint64_t v41 = *(uint64_t*)v36;
        v42 = v1 - 0xf8;
        *(uint64_t*)v42 = v41;
        uint64_t v43 = *(uint64_t*)(v36 + 8);
        v44 = v1 - 0x168;
        *(uint64_t*)v44 = v43;
        if ((int64_t)strings_Index(*(uint64_t*)v34, v35, v41, v43, v41) /* arguments inferred */ >= 0) break;
        v40 = *(uint64_t*)v22 + 1;
        if ((int64_t)v40 >= 4) {
            uint64_t v45 = v1 - 0xe8;
            *(uint128_t*)v45 = unknown_xmm15_9fc556;
            uint64_t v46 = v1 - 0xd8;
            *(uint128_t*)v46 = unknown_xmm15_9fc556;
            uint64_t v47 = runtime_convT64(8) /* arguments inferred */;
            *(uint64_t*)v45 = (uint64_t)&g_c42360;
            *(uint64_t*)(v1 - 0xe0) = v47;
            uint64_t v48 = runtime_convT64(8) /* arguments inferred */;
            *(uint64_t*)v46 = (uint64_t)&g_c42360;
            *(uint64_t*)(v1 - 0xd0) = v48;
            fmt_Sprintf(&g_d05714, 0x28, v45, 2, 2) /* arguments inferred */;
            return 1;
        }
        v36 = *(uint64_t*)v23 + 0x10;
        v35 = *(uint64_t*)v32;
    }
    runtime_concatstring3(0, &g_d03411, 0x26, *(uint64_t*)v42, *(uint64_t*)v44, &g_d322dd, 0x59) /* arguments inferred */;
    return 0;
}
