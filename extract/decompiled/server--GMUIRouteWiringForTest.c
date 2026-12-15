// assumes: go_internal_amd64 at 22 calls with inferred arguments
uint64_t tx2_internal_server_GMUIRouteWiringForTest() {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1964460;
    uint64_t v27;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 - 0x150 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_9fcc75;
        v2 = unknown_r14_9fcc75;
        v3 = unknown_rbp_9fcc75;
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
    uint64_t v8 = runtime_slicebytetostring(v1 - 0x160, v5) /* arguments inferred */;
    uint64_t v10;
    uint64_t v9 = strings_Replace(v8, &rbx=v10) /* arguments inferred */;
    uint64_t v11 = v1 - 0x140;
    *(uint64_t*)v11 = v9;
    uint64_t v12 = v1 - 0x190;
    *(uint64_t*)v12 = v10;
    uint64_t v13 = v1 - 0xf8;
    uint64_t v14 = v1 - 0x108;
    *(uint64_t*)(v1 - 0x1e0) = v4;
    uint64_t v15 = sub_4655f8(v9) /* arguments inferred */;
    *(uint64_t*)v13 = (uint64_t)&g_ce0b53;
    *(uint64_t*)(v1 - 0xf0) = 0x11;
    *(uint64_t*)(v1 - 0xe8) = (uint64_t)&g_ce68dd;
    *(uint64_t*)(v1 - 0xe0) = 0x14;
    *(uint64_t*)(v1 - 0xd8) = (uint64_t)&g_ce68c9;
    *(uint64_t*)(v1 - 0xd0) = 0x14;
    *(uint64_t*)(v1 - 0xc8) = (uint64_t)&g_cf2274;
    *(uint64_t*)(v1 - 0xc0) = 0x1a;
    *(uint64_t*)(v1 - 0xb8) = (uint64_t)&g_d0f56f;
    *(uint64_t*)(v1 - 0xb0) = 0x31;
    *(uint64_t*)(v1 - 0xa8) = (uint64_t)&g_cdf493;
    *(uint64_t*)(v1 - 0xa0) = 0x10;
    *(uint64_t*)(v1 - 0x98) = (uint64_t)&g_cdd191;
    *(uint64_t*)(v1 - 0x90) = 0xf;
    *(uint64_t*)(v1 - 0x88) = (uint64_t)&g_cdf173;
    *(uint64_t*)(v1 - 0x80) = 0x10;
    *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_cdba90;
    *(uint64_t*)(v1 - 0x70) = 0xe;
    *(uint64_t*)(v1 - 0x68) = (uint64_t)&g_cffa97;
    *(uint64_t*)(v1 - 0x60) = 0x23;
    *(uint64_t*)(v1 - 0x58) = (uint64_t)&g_ce7e1d;
    *(uint64_t*)(v1 - 0x50) = 0x15;
    *(uint64_t*)(v1 - 0x48) = (uint64_t)&g_cecc0a;
    *(uint64_t*)(v1 - 0x40) = 0x17;
    *(uint64_t*)(v1 - 0x38) = (uint64_t)&g_cd7bbe;
    *(uint64_t*)(v1 - 0x30) = 0xb;
    *(uint64_t*)(v1 - 0x28) = (uint64_t)&g_cea2d6;
    *(uint64_t*)(v1 - 0x20) = 0x16;
    *(uint64_t*)(v1 - 0x18) = (uint64_t)&g_ce0900;
    *(uint64_t*)(v1 - 0x10) = 0x11;
    uint64_t v16 = 0;
    uint64_t v17 = 0;
    uint64_t v18 = 0;
    uint64_t v19 = 0;
    while (true) {
        uint64_t v20 = v1 - 0x178;
        *(uint64_t*)v20 = v17;
        uint64_t v21 = v1 - 0x180;
        *(uint64_t*)v21 = v16;
        uint64_t v22 = v1 - 0x130;
        *(uint64_t*)v22 = v18;
        uint64_t v23 = v1 - 0x168;
        *(uint64_t*)v23 = v19;
        uint64_t v24 = v1 - 0x120;
        *(uint64_t*)v24 = v13;
        uint64_t v25 = v1 - 0x128;
        *(uint64_t*)v25 = *(uint64_t*)v13;
        uint64_t v26 = v1 - 0x170;
        *(uint64_t*)v26 = *(uint64_t*)(v13 + 8);
        if ((int64_t)strings_Index(v15) /* arguments inferred */ < 0) {
            v27 = *(uint64_t*)v21;
            v16 = v27 + 1;
            v17 = *(uint64_t*)v20;
            if (v17 < v16) {
                uint64_t v28;
                v18 = runtime_growslice(&g_c42c20, *(uint64_t*)v22, v27, v17, v16, &rbx=v28, &rcx=v17) /* arguments inferred */;
                v16 = v28 + 1;
                v27 = *(uint64_t*)v21;
            } else {
                v18 = *(uint64_t*)v22;
            }
            uint64_t v29 = v18 + (v27 << 4);
            *(uint64_t*)(v29 + 8) = *(uint64_t*)v26;
            if (g_19d7cc0 != 0) {
                v18 = runtime_gcWriteBarrierR8(v18, &rcx=v17, &rsi=v16) /* arguments inferred */;
            } else {
                *(uint64_t*)v29 = *(uint64_t*)v25;
            }
        } else {
            v16 = *(uint64_t*)v21;
            v17 = *(uint64_t*)v20;
            v18 = *(uint64_t*)v22;
        }
        v19 = *(uint64_t*)v23 + 1;
        if ((int64_t)v19 >= 0xf) break;
        v13 = *(uint64_t*)v24 + 0x10;
        v15 = *(uint64_t*)v11;
    }
    if (v16 != 0) {
        uint64_t v30 = strings_Join(v18) /* arguments inferred */;
        runtime_concatstring2(0, &g_ce4a15, 0x13, v30) /* arguments inferred */;
        return 0;
    }
    uint64_t v31 = strings_Index(*(uint64_t*)v11, *(uint64_t*)v12, &g_cfb755, 0x20) /* arguments inferred */;
    if ((int64_t)v31 < 0) return 0;
    if (*(uint64_t*)v12 < v31) {
        runtime_panicSliceB(v31) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v32 = *(uint64_t*)v12 - v31;
    uint64_t v33 = v1 - 0x188;
    *(uint64_t*)v33 = v32;
    uint64_t v34 = (v31 & (uint64_t)((int64_t)(0 - v32) >> 63)) + *(uint64_t*)v11;
    uint64_t v35 = v1 - 0x138;
    *(uint64_t*)v35 = v34;
    uint64_t v36 = strings_Index(v34, v32, &g_cd0c5b, 3, *(uint64_t*)v11) /* arguments inferred */;
    if ((int64_t)v36 <= 0) {
        v36 = *(uint64_t*)v33;
    } else if (v36 > *(uint64_t*)v33) {
        runtime_panicSliceAlen(v36) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    *(uint64_t*)v33 = v36;
    if ((int64_t)strings_Index(*(uint64_t*)v35, v36, &g_cdf1a3, 0x10) /* arguments inferred */ < 0) return 0;
    if ((int64_t)strings_Index(*(uint64_t*)v35, *(uint64_t*)v33, &g_cd3fae, 7) /* arguments inferred */ < 0) return 0;
    if ((int64_t)strings_Index(*(uint64_t*)v11, *(uint64_t*)v12, &g_cf8b81, 0x1e) /* arguments inferred */ < 0) return 0;
    uint64_t v37 = v1 - 0x118;
    *(uint128_t*)v37 = unknown_xmm15_9fcb44;
    *(uint128_t*)v14 = unknown_xmm15_9fcb44;
    uint64_t v38 = runtime_convT64(0xf) /* arguments inferred */;
    *(uint64_t*)v37 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x110) = v38;
    uint64_t v39 = runtime_convT64(0xf) /* arguments inferred */;
    *(uint64_t*)v14 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x100) = v39;
    fmt_Sprintf(&g_d0cd60, 0x2f, v37, 2, 2) /* arguments inferred */;
    return 1;
}
