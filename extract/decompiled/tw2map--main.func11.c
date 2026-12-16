// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_main_func11() {
    extern uint64_t g_16c5ef0;
    uint64_t v5, v32;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (true) {
        v5 = v1 - 0x78;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_af1835;
        v2 = unknown_r14_af1835;
        v3 = unknown_rbp_af1835;
        v4 = unknown_rdx_af1835;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x10;
    *(uint64_t*)v6 = 0;
    uint64_t v7 = v1 - 0xb9;
    *(uint8_t*)v7 = 0;
    uint64_t v8 = *(uint64_t*)(v4 + 0x38);
    uint64_t v9 = v1 - 0xb8;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = *(uint64_t*)(v4 + 0x28);
    uint64_t v11 = v1 - 0xb0;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = *(uint64_t*)(v4 + 0x10);
    uint64_t v13 = v1 - 0x98;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = *(uint64_t*)(v4 + 0x18);
    *(uint64_t*)v5 = v14;
    uint64_t v15 = *(uint64_t*)(v4 + 0x20);
    uint64_t v16 = v1 - 0x80;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = *(uint64_t*)(v4 + 0x30);
    uint64_t v18 = v1 - 0x90;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = v1 - 0x88;
    *(uint64_t*)v19 = *(uint64_t*)(v4 + 8);
    uint64_t v20 = time_NewTicker(0x77359400, v10, v8, v14, v12, v15, v17) /* arguments inferred */;
    uint64_t v21 = v1 - 0xa0;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = v1 - 0x70;
    *(uint128_t*)v22 = unknown_xmm15_af16a1;
    *(uint64_t*)v22 = (uint64_t)main_main_func11_1 /* 0xaf1840 */;
    *(uint64_t*)(v1 - 0x68) = v20;
    *(uint64_t*)v6 = v22;
    *(uint8_t*)v7 = 1;
    while (true) {
        uint64_t v23 = v1 - 0x60;
        uint64_t v24 = *(uint64_t*)v20;
        *(uint128_t*)v23 = unknown_xmm15_af16a1;
        uint64_t v25 = v1 - 0x50;
        *(uint128_t*)v25 = unknown_xmm15_af16a1;
        *(uint64_t*)v25 = *(uint64_t*)v19;
        *(uint64_t*)v23 = v24;
        uint64_t v27;
        uint64_t v26;
        uint64_t v29;
        uint64_t v28;
        uint64_t v30;
        uint64_t v31;
        v32 = runtime_selectgo(v23, v1 - 0xa8, 0, 0, 2, 1, *(uint64_t*)v19, &rbx=v27, &rcx=v26, &rdi=v29, &rsi=v28, &r8=v30, &r9=v31) /* arguments inferred */;
        if (v32 != 0) break;
        uint64_t v33 = tx2_internal_server___Server__worldLen(*(uint64_t*)v13, /*?*/ v27, /*?*/ v26, /*?*/ v29, /*?*/ v28, /*?*/ v30, /*?*/ v31) /* arguments inferred */;
        uint64_t v34 = v1 - 0x40;
        *(uint64_t*)v34 = 2;
        uint64_t v35 = v1 - 0x38;
        *(uint64_t*)v35 = 0;
        uint64_t v36 = v1 - 0x30;
        *(uint128_t*)v36 = unknown_xmm15_af1791;
        uint64_t v37 = v1 - 0x20;
        *(uint128_t*)v37 = unknown_xmm15_af1791;
        *(uint64_t*)v35 = *(uint64_t*)v16;
        *(uint64_t*)v36 = *(uint64_t*)v11;
        if (*(uint64_t*)v9 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        uint64_t v38 = v1 - 0x28;
        *(uint32_t*)v38 = *(uint32_t*)(*(uint64_t*)v18);
        *(uint64_t*)v37 = v33;
        uint64_t v39 = g_16c5ef0;
        *(uint64_t*)(v1 - 0x18) = v39;
        uint64_t v40 = *(uint64_t*)(*(uint64_t*)v5);
        tx2_internal_cluster___Node__ReportStats(v40, *(uint8_t*)v34, *(uint64_t*)v35, *(uint64_t*)v11, *(uint32_t*)v38, v33, v39, *(uint64_t*)v5, v40) /* arguments inferred */;
        v20 = *(uint64_t*)v21;
    }
    if (v32 != 1) {
        runtime_panicIndex(0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    *(uint8_t*)v7 = 0;
    uint64_t v41 = *(uint64_t*)(*(uint64_t*)v6);
    return ((uint64_t (*)())v41)(v41) /* arguments inferred */;
}
