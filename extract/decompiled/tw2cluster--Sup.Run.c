struct s_51eb20_1 {
    uint8_t pad_0[0x50];
    uint8_t field_50;
    uint8_t pad_51[0x27];
    uint64_t field_78;
};
// assumes: go_internal_amd64 at 24 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main___Sup__Run(uint64_t rax, uint64_t rbx) {
    uint64_t v6, v34;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (true) {
        v6 = v1 - 0xa0;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_51eecb + 8);
        v5 = *(uint64_t*)(unknown_rsp_51eecb + 0x10);
        v1 = unknown_rsp_51eecb;
        v2 = unknown_r14_51eecb;
        v3 = unknown_rbp_51eecb;
    }
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)v8 = 0;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 - 0xe9;
    *(uint8_t*)v11 = 0;
    uint64_t v12 = *(uint64_t*)(v4 + 0x70);
    uint64_t v13 = main_topoSummary(v12, v5, v12) /* arguments inferred */;
    uint64_t v14 = v1 - 0xd8;
    *(uint64_t*)v14 = *(uint64_t*)(*(uint64_t*)v9 + 0x78);
    uint64_t v15 = runtime_concatstring2(0, &g_56cd57, 0x26, v13) /* arguments inferred */;
    uint64_t v16 = tx2_internal_logg___Logger__Info(*(uint64_t*)v14, v15) /* arguments inferred */;
    uint64_t v17 = v1 - 0xd0;
    *(uint64_t*)(v1 - 0x130) = v7;
    sub_4627f9(v16) /* arguments inferred */;
    uint64_t v18 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v9)) /* arguments inferred */;
    *(uint64_t*)v6 = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x98) = v18;
    uint64_t v19 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v9 + 8)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x90) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x88) = v19;
    uint64_t v20 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v9 + 0x10)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x80) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x78) = v20;
    uint64_t v21 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v9 + 0x18)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x70) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x68) = v21;
    uint64_t v22 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v9 + 0x20)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x60) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x58) = v22;
    uint64_t v23 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v9 + 0x28)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x50) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x48) = v23;
    uint64_t v24 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v9 + 0x30)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x40) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x38) = v24;
    uint64_t v25 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v9 + 0x38)) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x30) = (uint64_t)&g_53ae00;
    *(uint64_t*)(v1 - 0x28) = v25;
    uint64_t v26 = *(uint8_t*)(*(uint64_t*)v9 + 0x50);
    *(uint64_t*)(v1 - 0x20) = (uint64_t)&g_53a200;
    *(uint64_t*)(v1 - 0x18) = v26 * 8 + 0x65cbc0;
    uint64_t v27 = fmt_Sprintf(&g_5709ff, 0x98, v6, 9, 9) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v9 + 0x78), v27) /* arguments inferred */;
    main___Sup__adoptRunning(*(uint64_t*)v9) /* arguments inferred */;
    struct s_51eb20_1 *v28 = (struct s_51eb20_1 *)*(uint64_t*)v9;
    if (v28->field_50 == 0) {
        tx2_internal_logg___Logger__Info(v28->field_78, &g_570529, 0x6c) /* arguments inferred */;
    } else {
        main___Sup__bootstrap(v28) /* arguments inferred */;
    }
    uint64_t v29 = time_NewTicker(*(uint64_t*)(*(uint64_t*)v9) * 0xf4240) /* arguments inferred */;
    uint64_t v30 = v1 - 0xe0;
    *(uint64_t*)v30 = v29;
    *(uint128_t*)v17 = unknown_xmm15_51edd7;
    *(uint64_t*)v17 = (uint64_t)main___Sup__Run_func1 /* 0x51eee0 */;
    *(uint64_t*)(v1 - 0xc8) = v29;
    *(uint64_t*)v8 = v17;
    *(uint8_t*)v11 = 1;
    while (true) {
        uint64_t v31 = v1 - 0xc0;
        uint64_t v32 = *(uint64_t*)v29;
        *(uint128_t*)v31 = unknown_xmm15_51edd7;
        uint64_t v33 = v1 - 0xb0;
        *(uint128_t*)v33 = unknown_xmm15_51edd7;
        *(uint64_t*)v33 = *(uint64_t*)v10;
        *(uint64_t*)v31 = v32;
        v34 = runtime_selectgo(v31, v1 - 0xe8, 0, 0, 2, 1, *(uint64_t*)v10) /* arguments inferred */;
        if (v34 != 0) break;
        main___Sup__tick(*(uint64_t*)v9) /* arguments inferred */;
        v29 = *(uint64_t*)v30;
    }
    if (v34 != 1) {
        runtime_deferreturn(v34) /* arguments inferred */;
        return;
    }
    uint64_t v35 = tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v9 + 0x78), &g_570030, 0x53) /* arguments inferred */;
    *(uint8_t*)v11 = 0;
    ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v8))(v35) /* arguments inferred */;
}
