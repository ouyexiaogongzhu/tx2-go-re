struct s_523880_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
};
// assumes: go_internal_amd64 at 12 calls with inferred arguments
uint64_t main_cmdRun_func2() {
    uint64_t v6, v32;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    uint64_t v5 = rdx;
    while (true) {
        v6 = v1 - 0x70;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_523ad5;
        v2 = unknown_r14_523ad5;
        v3 = unknown_rbp_523ad5;
        v4 = unknown_xmm15_523ad5;
        v5 = unknown_rdx_523ad5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 - 0x18;
    *(uint128_t*)v7 = v4;
    uint64_t v8 = v1 - 0xb9;
    *(uint8_t*)v8 = 0;
    struct s_523880_1 *v9 = (struct s_523880_1 *)*(uint64_t*)(v5 + 0x10);
    uint64_t v10 = *(uint64_t*)(v5 + 0x18);
    uint64_t v11 = v1 - 0x98;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = *(uint64_t*)(v5 + 0x20);
    uint64_t v13 = v1 - 0x90;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = v1 - 0x78;
    uint64_t v15 = *(uint64_t*)(v5 + 8);
    *(uint128_t*)v14 = v4;
    *(uint64_t*)v14 = (uint64_t)main_cmdRun_func2_1 /* 0x523b40 */;
    *(uint64_t*)v6 = v15;
    uint64_t v16 = v1 - 0x10;
    *(uint64_t*)v16 = v14;
    *(uint8_t*)v8 = 1;
    uint64_t v17 = v9->field_10;
    uint64_t v18 = v1 - 0x48;
    uint64_t v19 = v9->field_8;
    *(uint128_t*)v18 = v4;
    uint64_t v20 = v1 - 0x38;
    *(uint128_t*)v20 = v4;
    uint64_t v21 = v1 - 0x28;
    *(uint128_t*)v21 = v4;
    *(uint64_t*)v18 = v19;
    *(uint64_t*)(v1 - 0x40) = v17;
    *(uint64_t*)v20 = (uint64_t)&g_5631d6;
    *(uint64_t*)(v1 - 0x30) = 3;
    *(uint64_t*)v21 = (uint64_t)&g_56596c;
    *(uint64_t*)(v1 - 0x20) = 0xf;
    uint64_t v23;
    uint64_t v22 = path_filepath_Join(v18, 3, 3, v10, v17, v12, (uint64_t)main_cmdRun_func2_1 /* 0x523b40 */, &rbx=v23) /* arguments inferred */;
    uint64_t v24 = v1 - 0xa8;
    *(uint64_t*)v24 = v22;
    uint64_t v25 = v1 - 0xb8;
    *(uint64_t*)v25 = v23;
    uint64_t v26 = time_NewTicker(0x1dcd6500) /* arguments inferred */;
    uint64_t v27 = v1 - 0xa0;
    *(uint64_t*)v27 = v26;
    uint64_t v28 = v1 - 0x88;
    *(uint128_t*)v28 = unknown_xmm15_523987;
    *(uint64_t*)v28 = (uint64_t)main_cmdRun_func2_2 /* 0x523ae0 */;
    *(uint64_t*)(v1 - 0x80) = v26;
    *(uint64_t*)v7 = v28;
    *(uint8_t*)v8 = 3;
    while (true) {
        uint64_t v29 = v1 - 0x68;
        uint64_t v30 = *(uint64_t*)v26;
        *(uint128_t*)v29 = unknown_xmm15_523987;
        uint64_t v31 = v1 - 0x58;
        *(uint128_t*)v31 = unknown_xmm15_523987;
        *(uint64_t*)v31 = *(uint64_t*)v11;
        *(uint64_t*)v29 = v30;
        uint64_t v33;
        v32 = runtime_selectgo(v29, v1 - 0xb0, 0, 0, 2, 1, *(uint64_t*)v11, &rcx=v33) /* arguments inferred */;
        if (v32 != 0) break;
        uint64_t v34;
        os_Stat(*(uint64_t*)v24, *(uint64_t*)v25, /*?*/ v33, &rcx=v34) /* arguments inferred */;
        if (v34 == 0) {
            tx2_internal_logg___Logger__Info(*(uint64_t*)v13, &g_5701da, 0x58) /* arguments inferred */;
            uint64_t v35 = runtime_closechan(*(uint64_t*)v11) /* arguments inferred */;
            *(uint8_t*)v8 = 1;
            uint64_t v36 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v35) /* arguments inferred */;
            *(uint8_t*)v8 = 0;
            return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v16))(v36) /* arguments inferred */;
        }
        v26 = *(uint64_t*)v27;
    }
    if (v32 != 1) {
        return runtime_deferreturn(v32) /* arguments inferred */;
    }
    *(uint8_t*)v8 = 1;
    uint64_t v37 = *(uint64_t*)(*(uint64_t*)v7);
    ((uint64_t (*)())v37)(v37) /* arguments inferred */;
    *(uint8_t*)v8 = 0;
    uint64_t v38 = *(uint64_t*)(*(uint64_t*)v16);
    return ((uint64_t (*)())v38)(v38) /* arguments inferred */;
}
