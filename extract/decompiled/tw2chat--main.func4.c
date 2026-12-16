struct s_4ff5c0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 11 calls with inferred arguments
uint64_t main_main_func4() {
    uint64_t v5, v22;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (true) {
        v5 = v1 - 0x80;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_4ff837;
        v2 = unknown_r14_4ff837;
        v3 = unknown_rbp_4ff837;
        v4 = unknown_rdx_4ff837;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x10;
    *(uint64_t*)v6 = 0;
    uint64_t v7 = v1 - 0xc9;
    *(uint8_t*)v7 = 0;
    uint64_t v8 = *(uint64_t*)(v4 + 0x10);
    uint64_t v9 = v1 - 0x98;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = *(uint64_t*)(v4 + 0x18);
    uint64_t v11 = v1 - 0x88;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = v1 - 0x90;
    *(uint64_t*)v12 = *(uint64_t*)(v4 + 8);
    uint64_t v13 = time_NewTicker(0x77359400, v10, v8) /* arguments inferred */;
    uint64_t v14 = v1 - 0xa0;
    *(uint64_t*)v14 = v13;
    *(uint128_t*)v5 = unknown_xmm15_4ff61a;
    *(uint64_t*)v5 = (uint64_t)main_main_func4_1 /* 0x4ff860 */;
    *(uint64_t*)(v1 - 0x78) = v13;
    *(uint64_t*)v6 = v5;
    *(uint8_t*)v7 = 1;
    uint64_t v15 = 0;
    uint64_t v16 = 0;
    while (true) {
        uint64_t v17 = v1 - 0xc8;
        *(uint64_t*)v17 = v15;
        uint64_t v18 = v1 - 0xc0;
        *(uint64_t*)v18 = v16;
        uint64_t v19 = *(uint64_t*)v13;
        uint64_t v20 = v1 - 0x70;
        *(uint128_t*)v20 = unknown_xmm15_4ff61a;
        uint64_t v21 = v1 - 0x60;
        *(uint128_t*)v21 = unknown_xmm15_4ff61a;
        *(uint64_t*)v21 = *(uint64_t*)v12;
        *(uint64_t*)v20 = v19;
        v22 = runtime_selectgo(v20, v1 - 0xa8, 0, 0, 2, 1, v19, *(uint64_t*)v12) /* arguments inferred */;
        if (v22 != 0) break;
        struct s_4ff5c0_1 *v23 = (struct s_4ff5c0_1 *)*(uint64_t*)v9;
        uint64_t v24 = v23->field_0;
        uint64_t v25 = v23->field_8;
        uint64_t v26 = v1 - 0xb0;
        *(uint64_t*)v26 = v25;
        v16 = *(uint64_t*)v18;
        if (v24 != v16 || v25 != (v15 = *(uint64_t*)v17)) {
            uint64_t v27 = v1 - 0xb8;
            *(uint64_t*)v27 = v24;
            uint64_t v28 = v1 - 0x50;
            *(uint128_t*)v28 = unknown_xmm15_4ff6ba;
            uint64_t v29 = v1 - 0x40;
            *(uint128_t*)v29 = unknown_xmm15_4ff6ba;
            uint64_t v30 = v1 - 0x30;
            *(uint128_t*)v30 = unknown_xmm15_4ff6ba;
            uint64_t v31 = v1 - 0x20;
            *(uint128_t*)v31 = unknown_xmm15_4ff6ba;
            uint64_t v32 = runtime_convT64(v24) /* arguments inferred */;
            *(uint64_t*)v28 = (uint64_t)&g_50dfc0;
            *(uint64_t*)(v1 - 0x48) = v32;
            uint64_t v33 = runtime_convT64(*(uint64_t*)v27 - *(uint64_t*)v18) /* arguments inferred */;
            *(uint64_t*)v29 = (uint64_t)&g_50dfc0;
            *(uint64_t*)(v1 - 0x38) = v33;
            uint64_t v34 = runtime_convT64(*(uint64_t*)v26) /* arguments inferred */;
            *(uint64_t*)v30 = (uint64_t)&g_50dfc0;
            *(uint64_t*)(v1 - 0x28) = v34;
            uint64_t v35 = runtime_convT64(*(uint64_t*)v26 - *(uint64_t*)v17) /* arguments inferred */;
            *(uint64_t*)v31 = (uint64_t)&g_50dfc0;
            *(uint64_t*)(v1 - 0x18) = v35;
            uint64_t v36 = fmt_Sprintf(&g_53ed89, 0x37, v28, 4, 4) /* arguments inferred */;
            tx2_internal_logg___Logger__Info(*(uint64_t*)v11, v36) /* arguments inferred */;
            v16 = *(uint64_t*)v27;
            v15 = *(uint64_t*)v26;
        }
        v13 = *(uint64_t*)v14;
    }
    if (v22 != 1) {
        return runtime_deferreturn(v22) /* arguments inferred */;
    }
    *(uint8_t*)v7 = 0;
    uint64_t v37 = *(uint64_t*)(*(uint64_t*)v6);
    return ((uint64_t (*)())v37)(v37) /* arguments inferred */;
}
