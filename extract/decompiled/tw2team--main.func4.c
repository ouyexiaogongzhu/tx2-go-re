struct s_509ae0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 11 calls with inferred arguments
uint64_t main_main_func4() {
    uint64_t v5, v19;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (true) {
        v5 = v1 - 0x78;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_509d0c;
        v2 = unknown_r14_509d0c;
        v3 = unknown_rbp_509d0c;
        v4 = unknown_rdx_509d0c;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x10;
    *(uint64_t*)v6 = 0;
    uint64_t v7 = v1 - 0xc1;
    *(uint8_t*)v7 = 0;
    uint64_t v8 = *(uint64_t*)(v4 + 0x18);
    uint64_t v9 = v1 - 0x88;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = *(uint64_t*)(v4 + 0x10);
    uint64_t v11 = v1 - 0x90;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = v1 - 0x98;
    *(uint64_t*)v12 = *(uint64_t*)(v4 + 8);
    uint64_t v13 = time_NewTicker(0xdf8475800, v10, v8) /* arguments inferred */;
    uint64_t v14 = v1 - 0xa0;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = v1 - 0x80;
    *(uint128_t*)v15 = unknown_xmm15_509b40;
    *(uint64_t*)v15 = (uint64_t)main_main_func4_1 /* 0x509d20 */;
    *(uint64_t*)v5 = v13;
    *(uint64_t*)v6 = v15;
    *(uint8_t*)v7 = 1;
    while (true) {
        uint64_t v16 = v1 - 0x70;
        uint64_t v17 = *(uint64_t*)v13;
        *(uint128_t*)v16 = unknown_xmm15_509b40;
        uint64_t v18 = v1 - 0x60;
        *(uint128_t*)v18 = unknown_xmm15_509b40;
        *(uint64_t*)v18 = *(uint64_t*)v12;
        *(uint64_t*)v16 = v17;
        v19 = runtime_selectgo(v16, v1 - 0xa8, 0, 0, 2, 1, *(uint64_t*)v12) /* arguments inferred */;
        if (v19 != 0) break;
        struct s_509ae0_1 *v20 = (struct s_509ae0_1 *)*(uint64_t*)v9;
        uint64_t v21 = v20->field_8;
        uint64_t v22 = v1 - 0xb0;
        uint64_t v23 = v20->field_0;
        *(uint64_t*)v22 = v21;
        uint64_t v24 = v20->field_10;
        uint64_t v25 = v1 - 0xb8;
        *(uint64_t*)v25 = v24;
        uint64_t v26 = v20->field_18;
        uint64_t v27 = v1 - 0xc0;
        *(uint64_t*)v27 = v26;
        uint64_t v28 = v1 - 0x50;
        *(uint128_t*)v28 = unknown_xmm15_509cc0;
        uint64_t v29 = v1 - 0x40;
        *(uint128_t*)v29 = unknown_xmm15_509cc0;
        uint64_t v30 = v1 - 0x30;
        *(uint128_t*)v30 = unknown_xmm15_509cc0;
        uint64_t v31 = v1 - 0x20;
        *(uint128_t*)v31 = unknown_xmm15_509cc0;
        uint64_t v32 = runtime_convT64(v23, v21, v20, v26, v24) /* arguments inferred */;
        *(uint64_t*)v28 = (uint64_t)&g_5193c0;
        *(uint64_t*)(v1 - 0x48) = v32;
        uint64_t v33 = runtime_convT64(*(uint64_t*)v22) /* arguments inferred */;
        *(uint64_t*)v29 = (uint64_t)&g_5193c0;
        *(uint64_t*)(v1 - 0x38) = v33;
        uint64_t v34 = runtime_convT64(*(uint64_t*)v25) /* arguments inferred */;
        *(uint64_t*)v30 = (uint64_t)&g_5193c0;
        *(uint64_t*)(v1 - 0x28) = v34;
        uint64_t v35 = runtime_convT64(*(uint64_t*)v27) /* arguments inferred */;
        *(uint64_t*)v31 = (uint64_t)&g_5193c0;
        *(uint64_t*)(v1 - 0x18) = v35;
        uint64_t v36 = fmt_Sprintf(&g_54c2b0, 0x5a, v28, 4, 4) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v11, v36) /* arguments inferred */;
        v13 = *(uint64_t*)v14;
    }
    if (v19 != 1) {
        return runtime_deferreturn(v19) /* arguments inferred */;
    }
    *(uint8_t*)v7 = 0;
    uint64_t v37 = *(uint64_t*)(*(uint64_t*)v6);
    return ((uint64_t (*)())v37)(v37) /* arguments inferred */;
}
