// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t tx2_internal_actcode___Gen__Next(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    uint64_t v8, v32;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint128_t v7 = xmm15;
    while (true) {
        v8 = v1 - 0xe0;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_7d394e + 8);
        v5 = *(uint64_t*)(unknown_rsp_7d394e + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_7d394e + 0x18);
        v1 = unknown_rsp_7d394e;
        v2 = unknown_r14_7d394e;
        v3 = unknown_rbp_7d394e;
        v7 = unknown_xmm15_7d394e;
    }
    uint64_t v9 = v1 - 8;
    *(uint64_t*)v9 = v3;
    if (v4 - 8 > 0x18) {
        *(uint128_t*)v8 = v7;
        uint64_t v10 = runtime_convT64(v4, v5, v4) /* arguments inferred */;
        *(uint64_t*)v8 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xd8) = v10;
        fmt_Errorf(&g_d0520d, 0x27, v8, 1, 1) /* arguments inferred */;
        return 0;
    }
    if ((int64_t)v5 <= 0) {
        *(uint128_t*)v8 = v7;
        uint64_t v11 = runtime_convT64(v5, v5, v4) /* arguments inferred */;
        *(uint64_t*)v8 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0xd8) = v11;
        fmt_Errorf(&g_d02e79, 0x25, v8, 1, 1) /* arguments inferred */;
        return 0;
    }
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 - 0xe8;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 + 0x18;
    *(uint64_t*)v14 = v4;
    uint64_t v15 = runtime_makeslice(&g_c42c20, 0, v5) /* arguments inferred */;
    uint64_t v16 = v1 - 0xf0;
    *(uint64_t*)v16 = v15;
    *(uint128_t*)(v1 - 0xd0) = unknown_xmm15_7d366a;
    uint64_t v17 = v1 - 0xc0;
    *(uint128_t*)v17 = unknown_xmm15_7d366a;
    *(uint128_t*)(v1 - 0xb0) = unknown_xmm15_7d366a;
    if ((int64_t)*(uint64_t*)v12 <= 8) {
        uint64_t v18 = v1 - 0xa0;
        *(uint128_t*)v18 = unknown_xmm15_7d366a;
        *(uint64_t*)(v1 - 0x170) = v9;
        sub_465619(v15, *(uint64_t*)v12) /* arguments inferred */;
        *(uint64_t*)v17 = v18;
    }
    uint64_t v19 = runtime_makemap(&g_c5a680) /* arguments inferred */;
    uint64_t v20 = v1 - 0x108;
    *(uint64_t*)v20 = v19;
    uint64_t v21 = *(uint64_t*)v12;
    uint64_t v22 = *(uint64_t*)v16;
    uint64_t v23 = 0;
    while ((int64_t)*(uint64_t*)v12 > (int64_t)v23) {
        uint64_t v24 = v1 - 0x120;
        *(uint64_t*)v24 = v23;
        uint64_t v25 = v1 - 0x100;
        *(uint64_t*)v25 = v22;
        uint64_t v26 = v1 - 0x118;
        *(uint64_t*)v26 = v21;
        uint64_t v28;
        uint64_t v27;
        uint64_t v29 = tx2_internal_actcode___Gen__one(*(uint64_t*)v13, *(uint64_t*)v14, &rbx=v28, &rcx=v27) /* arguments inferred */;
        if (v27 != 0) return 0;
        uint64_t v30 = v1 - 0xf8;
        *(uint64_t*)v30 = v29;
        uint64_t v31 = v1 - 0x110;
        *(uint64_t*)v31 = v28;
        if (*(uint8_t*)runtime_mapaccess1_faststr(&g_c5a680, *(uint64_t*)v20, v29) /* arguments inferred */ == 0) {
            *(uint8_t*)runtime_mapassign_faststr(&g_c5a680, *(uint64_t*)v20, *(uint64_t*)v30, *(uint64_t*)v31) /* arguments inferred */ = 1;
            v32 = *(uint64_t*)v24;
            v23 = v32 + 1;
            v21 = *(uint64_t*)v26;
            if (v21 < v23) {
                uint64_t v33;
                v22 = runtime_growslice(&g_c42c20, *(uint64_t*)v25, v32, v21, v23, &rbx=v33, &rcx=v21) /* arguments inferred */;
                v23 = v33 + 1;
                v32 = *(uint64_t*)v24;
            } else {
                v22 = *(uint64_t*)v25;
            }
            uint64_t v34 = v22 + (v32 << 4);
            *(uint64_t*)(v34 + 8) = *(uint64_t*)v31;
            if (g_19d7cc0 != 0) {
                v22 = runtime_gcWriteBarrierR8(v22, &rcx=v21, &rsi=v23) /* arguments inferred */;
            } else {
                *(uint64_t*)v34 = *(uint64_t*)v30;
            }
        } else {
            v23 = *(uint64_t*)v24;
            v21 = *(uint64_t*)v26;
            v22 = *(uint64_t*)v25;
        }
    }
    return v22;
}
