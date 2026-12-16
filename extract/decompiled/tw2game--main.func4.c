struct s_516e00_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 11 calls with inferred arguments
uint64_t main_main_func4() {
    uint64_t v5, v18;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (true) {
        v5 = v1 - 0x78;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_51702d;
        v2 = unknown_r14_51702d;
        v3 = unknown_rbp_51702d;
        v4 = unknown_rdx_51702d;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x10;
    *(uint64_t*)v6 = 0;
    uint64_t v7 = v1 - 0xc1;
    *(uint8_t*)v7 = 0;
    uint64_t v8 = *(uint64_t*)(v4 + 0x18);
    *(uint64_t*)v5 = v8;
    uint64_t v9 = *(uint64_t*)(v4 + 0x10);
    uint64_t v10 = v1 - 0x88;
    *(uint64_t*)v10 = v9;
    *(uint64_t*)(v1 - 0xc0) = *(uint64_t*)(v4 + 0x20);
    uint64_t v11 = v1 - 0x90;
    *(uint64_t*)v11 = *(uint64_t*)(v4 + 8);
    uint64_t v12 = time_NewTicker(0xdf8475800, v9, v8) /* arguments inferred */;
    uint64_t v13 = v1 - 0x98;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = v1 - 0x70;
    *(uint128_t*)v14 = unknown_xmm15_516e6d;
    *(uint64_t*)v14 = (uint64_t)main_main_func4_1 /* 0x517040 */;
    *(uint64_t*)(v1 - 0x68) = v12;
    *(uint64_t*)v6 = v14;
    *(uint8_t*)v7 = 1;
    while (true) {
        uint64_t v15 = v1 - 0x60;
        uint64_t v16 = *(uint64_t*)v12;
        *(uint128_t*)v15 = unknown_xmm15_516e6d;
        uint64_t v17 = v1 - 0x50;
        *(uint128_t*)v17 = unknown_xmm15_516e6d;
        *(uint64_t*)v17 = *(uint64_t*)v11;
        *(uint64_t*)v15 = v16;
        v18 = runtime_selectgo(v15, v1 - 0xa0, 0, 0, 2, 1, *(uint64_t*)v11) /* arguments inferred */;
        if (v18 != 0) break;
        struct s_516e00_1 *v19 = (struct s_516e00_1 *)*(uint64_t*)v5;
        uint64_t v20 = v1 - 0xa8;
        *(uint64_t*)v20 = v19->field_8;
        uint64_t v21 = v19->field_10;
        uint64_t v22 = v1 - 0xb0;
        *(uint64_t*)v22 = v21;
        uint64_t v23;
        uint64_t v24 = tx2_internal_worldclock_LogLine(0, v21, v19, &rbx=v23) /* arguments inferred */;
        uint64_t v25 = v1 - 0x80;
        *(uint64_t*)v25 = v24;
        uint64_t v26 = v1 - 0xb8;
        *(uint64_t*)v26 = v23;
        uint64_t v27 = v1 - 0x40;
        *(uint128_t*)v27 = unknown_xmm15_516ed3;
        uint64_t v28 = v1 - 0x30;
        *(uint128_t*)v28 = unknown_xmm15_516ed3;
        uint64_t v29 = v1 - 0x20;
        *(uint128_t*)v29 = unknown_xmm15_516ed3;
        uint64_t v30 = runtime_convT64(*(uint64_t*)v20) /* arguments inferred */;
        *(uint64_t*)v27 = (uint64_t)&g_5256c0;
        *(uint64_t*)(v1 - 0x38) = v30;
        uint64_t v31 = runtime_convT64(*(uint64_t*)v22) /* arguments inferred */;
        *(uint64_t*)v28 = (uint64_t)&g_5256c0;
        *(uint64_t*)(v1 - 0x28) = v31;
        uint64_t v32 = runtime_convTstring(*(uint64_t*)v25, *(uint64_t*)v26, (uint64_t)&g_5256c0) /* arguments inferred */;
        *(uint64_t*)v29 = (uint64_t)&g_525cc0;
        *(uint64_t*)(v1 - 0x18) = v32;
        uint64_t v33 = fmt_Sprintf(&g_559730, 0x45, v27, 3, 3) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v10, v33) /* arguments inferred */;
        v12 = *(uint64_t*)v13;
    }
    if (v18 != 1) {
        return runtime_deferreturn(v18) /* arguments inferred */;
    }
    *(uint8_t*)v7 = 0;
    uint64_t v34 = *(uint64_t*)(*(uint64_t*)v6);
    return ((uint64_t (*)())v34)(v34) /* arguments inferred */;
}
