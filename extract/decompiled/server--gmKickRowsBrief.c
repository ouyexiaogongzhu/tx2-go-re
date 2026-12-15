// assumes: go_internal_amd64 at 10 calls with inferred arguments
uint64_t tx2_internal_server_gmKickRowsBrief(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    uint128_t v7 = xmm15;
    while (true) {
        v8 = v1 - 0x58;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a14b04 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a14b04 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_a14b04 + 0x18);
        v1 = unknown_rsp_a14b04;
        v2 = unknown_r14_a14b04;
        v3 = unknown_rbp_a14b04;
        v7 = unknown_xmm15_a14b04;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    if (v5 == 0) return (uint64_t)&g_cd0fd0;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = 0;
    uint64_t v11 = 0;
    uint64_t v12 = 0;
    while (true) {
        uint64_t v13 = v1 - 0x40;
        *(uint64_t*)v13 = *(uint64_t*)v4;
        uint64_t v14 = v1 - 0x38;
        *(uint128_t*)v14 = *(uint128_t*)(v4 + 8);
        uint64_t v15 = v1 - 0x28;
        *(uint128_t*)v15 = *(uint128_t*)(v4 + 0x18);
        *(uint128_t*)(v1 - 0x18) = *(uint128_t*)(v4 + 0x28);
        if (v10 == 5) break;
        uint64_t v16 = v1 - 0xa8;
        *(uint64_t*)v16 = v10;
        uint64_t v17 = v1 - 0x88;
        *(uint64_t*)v17 = v4;
        if ((int64_t)v10 > 0) {
            v12 = runtime_concatstring2(0, v12, &rbx=v11) /* arguments inferred */;
            v7 = unknown_xmm15_a14999;
        }
        uint64_t v18 = v1 - 0xb0;
        *(uint64_t*)v18 = v11;
        uint64_t v19 = v1 - 0x98;
        *(uint64_t*)v19 = v12;
        uint64_t v20 = v1 - 0x70;
        *(uint128_t*)v20 = v7;
        uint64_t v21 = v1 - 0x60;
        *(uint128_t*)v21 = v7;
        uint64_t v22 = v1 - 0x50;
        *(uint128_t*)v22 = v7;
        uint64_t v23 = runtime_convTstring(*(uint64_t*)v13, *(uint64_t*)v14) /* arguments inferred */;
        *(uint64_t*)v20 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x68) = v23;
        uint64_t v24 = runtime_convT64(*(uint64_t*)(v1 - 0x30)) /* arguments inferred */;
        *(uint64_t*)v21 = (uint64_t)&g_c42420;
        *(uint64_t*)v8 = v24;
        uint64_t v25 = runtime_convT64(*(uint64_t*)v15) /* arguments inferred */;
        *(uint64_t*)v22 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x48) = v25;
        uint64_t v26 = fmt_Sprintf(&g_ce1b3e, 0x12, v20, 3, 3) /* arguments inferred */;
        v12 = runtime_concatstring2(0, *(uint64_t*)v19, *(uint64_t*)v18, v26, &rbx=v11) /* arguments inferred */;
        v10 = *(uint64_t*)v16 + 1;
        if ((int64_t)*(uint64_t*)v9 <= (int64_t)v10) return v12;
        v4 = *(uint64_t*)v17 + 0x38;
        v5 = *(uint64_t*)v9;
        v7 = unknown_xmm15_a14a60;
    }
    uint64_t v27 = v1 - 0xa0;
    *(uint64_t*)v27 = v11;
    uint64_t v28 = v1 - 0x90;
    *(uint64_t*)v28 = v12;
    uint64_t v29 = v1 - 0x80;
    *(uint128_t*)v29 = v7;
    uint64_t v30 = runtime_convT64(v5, v5, v10) /* arguments inferred */;
    *(uint64_t*)v29 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x78) = v30;
    uint64_t v31 = fmt_Sprintf(&g_cde1c3, 0x10, v29, 1, 1) /* arguments inferred */;
    return runtime_concatstring2(0, *(uint64_t*)v28, *(uint64_t*)v27, v31) /* arguments inferred */;
}
