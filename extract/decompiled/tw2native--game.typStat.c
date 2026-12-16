// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t main___game__typStat(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint128_t v5 = xmm15;
    while (v1 - 0x188 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_79dd44 + 8);
        v1 = unknown_rsp_79dd44;
        v2 = unknown_r14_79dd44;
        v3 = unknown_rbp_79dd44;
        v5 = unknown_xmm15_79dd44;
    }
    uint64_t v6 = v1 - 0x208;
    uint64_t v7 = v1 - 8;
    *(uint64_t*)v7 = v3;
    uint64_t v8 = v1 + 8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 - 0xf8;
    *(uint128_t*)v9 = v5;
    uint64_t v10 = v1 - 0xe8;
    *(uint128_t*)v10 = v5;
    *(uint128_t*)(v1 - 0xd8) = v5;
    uint64_t v11 = v1 - 0x218;
    *(uint64_t*)v11 = v7;
    uint64_t v12 = sub_462ad9(v4) /* arguments inferred */;
    *(uint64_t*)v10 = v1 - 0x198;
    uint64_t v13 = *(uint64_t*)v11;
    *(uint32_t*)(v1 - 0xec) = runtime_fastrand(v12) /* arguments inferred */;
    uint64_t *v14 = *(uint64_t **)v8;
    uint64_t v15 = v1 - 0x68;
    uint64_t v16 = v14[0x1c];
    *(uint64_t*)v11 = v13;
    sub_462aeb(v14, v16) /* arguments inferred */;
    uint64_t v17 = *(uint64_t*)v11;
    uint64_t v18 = runtime_mapiterinit(&g_7cdc00) /* arguments inferred */;
    while (*(uint64_t*)v15 != 0) {
        uint64_t v21;
        uint64_t v20;
        uint64_t *v19 = (uint64_t *)runtime_mapassign_fast64(&g_7ccdc0, v9, *(uint64_t*)(*(uint64_t*)(*(uint64_t*)(v1 - 0x60)) + 8), &rbx=v21, &rcx=v20) /* arguments inferred */;
        *v19 = *v19 + 1;
        v18 = runtime_mapiternext(v15, /*?*/ v21, /*?*/ v20) /* arguments inferred */;
    }
    uint64_t v22 = v1 - 0xc8;
    *(uint64_t*)v11 = v17;
    sub_462aeb(v18) /* arguments inferred */;
    runtime_mapiterinit(&g_7ccdc0, v9, v22) /* arguments inferred */;
    uint64_t v23 = 0;
    uint64_t v24 = 0;
    while (true) {
        uint64_t *v25 = *(uint64_t **)v22;
        if (v25 == 0) break;
        uint64_t v26 = v1 - 0x1a8;
        *(uint64_t*)v26 = v23;
        uint64_t v27 = v1 - 0x100;
        *(uint64_t*)v27 = v24;
        uint64_t v28 = *(uint64_t*)(*(uint64_t*)(v1 - 0xc0));
        uint64_t v29 = v1 - 0x1a0;
        uint64_t v30 = *v25;
        *(uint64_t*)v29 = v28;
        uint64_t v32;
        uint64_t v31 = strconv_FormatInt(v30, 0xa, v28, &rbx=v32) /* arguments inferred */;
        uint64_t v33 = v1 - 0x108;
        *(uint64_t*)v33 = v31;
        uint64_t v34 = v1 - 0x1b0;
        *(uint64_t*)v34 = v32;
        uint64_t v35 = strconv_FormatInt(*(uint64_t*)v29, 0xa) /* arguments inferred */;
        *(uint64_t*)v6 = (uint64_t)&g_7fab68;
        *(uint64_t*)(v1 - 0x200) = 1;
        uint64_t v42;
        uint64_t v38;
        uint64_t v37;
        uint64_t v43;
        uint64_t v39;
        uint64_t v40;
        uint64_t v41;
        uint64_t v36 = runtime_concatstring5(0, *(uint64_t*)v27, *(uint64_t*)v26, *(uint64_t*)v33, *(uint64_t*)v34, &g_7fab73, 1, v35, &rbx=v42, &rcx=v38, &rdi=v37, &rsi=v43, &r8=v39, &r9=v40, &r10=v41) /* arguments inferred */;
        *(uint64_t*)v27 = v36;
        *(uint64_t*)v26 = v42;
        runtime_mapiternext(v22, /*?*/ v42, /*?*/ v38, /*?*/ v37, /*?*/ v43, /*?*/ v39, /*?*/ v40, /*?*/ v41) /* arguments inferred */;
        v23 = *(uint64_t*)v26;
        v24 = *(uint64_t*)v27;
    }
    return v24;
}
