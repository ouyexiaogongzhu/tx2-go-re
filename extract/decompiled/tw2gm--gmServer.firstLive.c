// assumes: go_internal_amd64 at 9 calls with inferred arguments
uint64_t main___gmServer__firstLive(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_e0ff30;
    uint64_t v9, v18;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rbx;
    uint64_t v6 = rax;
    uint64_t v7 = rcx;
    uint64_t v8 = rsi;
    while (true) {
        v9 = v1 - 0x10;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint64_t*)(v1 + 0x28) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_8b5b4c + 8);
        v5 = *(uint64_t*)(unknown_rsp_8b5b4c + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8b5b4c + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_8b5b4c + 0x20);
        v8 = *(uint64_t*)(unknown_rsp_8b5b4c + 0x28);
        v1 = unknown_rsp_8b5b4c;
        v2 = unknown_r14_8b5b4c;
        v3 = unknown_rbp_8b5b4c;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 0x20;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v6;
    uint64_t v13 = v1 + 0x18;
    *(uint64_t*)v13 = v7;
    uint64_t v14 = *(uint64_t*)(v6 + 0x18);
    uint64_t v15 = *(uint64_t*)(v6 + 0x10);
    if (v14 != 0) {
        uint64_t v16 = v1 + 0x28;
        *(uint64_t*)v16 = v8;
        *(uint64_t*)v10 = v4;
        uint64_t v17 = v1 - 0x48;
        *(uint64_t*)v17 = v14;
        v18 = 0;
        while (true) {
            uint64_t v19 = v1 - 0x50;
            *(uint64_t*)v19 = v18;
            uint64_t v20 = v1 - 0x40;
            *(uint64_t*)v20 = v15;
            uint64_t v21 = v1 - 0x30;
            *(uint64_t*)v21 = *(uint64_t*)v15;
            uint64_t v22 = v1 - 0x28;
            *(uint128_t*)v22 = *(uint128_t*)(v15 + 8);
            uint64_t v23 = v1 - 0x18;
            *(uint128_t*)v23 = *(uint128_t*)(v15 + 0x18);
            uint8_t v24;
            v6 = main___gmServer__getOne(v6, *(uint32_t*)v21, *(uint64_t*)v22, *(uint64_t*)(v1 - 0x20), *(uint64_t*)v23, *(uint64_t*)v9, v4, v8, v15, &rbx=v24) /* arguments inferred */;
            if (v24 != 0) {
                main___gmServer__writeJSON(*(uint64_t*)v12, *(uint64_t*)v11, *(uint64_t*)v13, 0xc8, &g_8fd7e0, v6) /* arguments inferred */;
                return 1;
            }
            v18 = *(uint64_t*)v19 + 1;
            if ((int64_t)*(uint64_t*)v17 <= (int64_t)v18) break;
            v15 = *(uint64_t*)v20 + 0x28;
            v6 = *(uint64_t*)v12;
            v8 = *(uint64_t*)v16;
            v4 = *(uint64_t*)v10;
        }
    }
    uint64_t v25 = runtime_makemap_small(v6) /* arguments inferred */;
    uint64_t v26 = v1 - 0x38;
    *(uint64_t*)v26 = v25;
    uint64_t *v27 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v25, &g_94c153, 2) /* arguments inferred */;
    *v27 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v27) /* arguments inferred */;
    } else {
        v27[1] = (uint64_t)&g_d81120;
    }
    uint64_t *v28 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v26, &g_94c540, 3) /* arguments inferred */;
    *v28 = (uint64_t)&g_8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v28) /* arguments inferred */;
    } else {
        v28[1] = (uint64_t)&g_aaac20;
    }
    main___gmServer__writeJSON(*(uint64_t*)v12, *(uint64_t*)v11, *(uint64_t*)v13, 0x1f7, &g_8fd7e0, *(uint64_t*)v26) /* arguments inferred */;
    return 0;
}
