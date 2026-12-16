// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main___gmServer__anyLive(uint64_t rax) {
    uint64_t v6, v17, v18;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint128_t v4 = xmm15;
    uint64_t v5 = rax;
    while (true) {
        v6 = v1 - 0x30;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8b5d29 + 8);
        v1 = unknown_rsp_8b5d29;
        v2 = unknown_r14_8b5d29;
        v3 = unknown_rbp_8b5d29;
        v4 = unknown_xmm15_8b5d29;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 - 0x58;
    *(uint128_t*)v7 = v4;
    uint64_t v8 = v1 - 0x50;
    *(uint128_t*)v8 = v4;
    uint64_t v9 = v1 - 0x40;
    *(uint128_t*)v9 = v4;
    uint64_t v10 = *(uint64_t*)(v5 + 0x18);
    uint64_t v11 = *(uint64_t*)(v5 + 0x10);
    if (v10 == 0) {
        fmt_Errorf(&g_9725f4, 0x4a, 0, 0, 0) /* arguments inferred */;
        *(uint128_t*)v7 = unknown_xmm15_8b5be9;
        *(uint128_t*)v8 = unknown_xmm15_8b5be9;
        *(uint128_t*)v9 = unknown_xmm15_8b5be9;
        return *(uint32_t*)v7;
    }
    uint64_t v12 = v1 - 0x68;
    *(uint64_t*)v12 = v10;
    uint64_t v13 = v1 + 8;
    *(uint64_t*)v13 = v5;
    uint64_t v14 = 0;
    while (true) {
        uint64_t v15 = v1 - 0x70;
        *(uint64_t*)v15 = v14;
        uint64_t v16 = v1 - 0x60;
        *(uint64_t*)v16 = v11;
        *(uint64_t*)v6 = *(uint64_t*)v11;
        v17 = v1 - 0x28;
        *(uint128_t*)v17 = *(uint128_t*)(v11 + 8);
        v18 = v1 - 0x18;
        *(uint128_t*)v18 = *(uint128_t*)(v11 + 0x18);
        uint8_t v19;
        main___gmServer__getOne(v5, *(uint32_t*)v6, *(uint64_t*)v17, *(uint64_t*)(v1 - 0x20), *(uint64_t*)v18, *(uint64_t*)(v1 - 0x10), &g_952666, 0xe, v11, &rbx=v19) /* arguments inferred */;
        if (v19 != 0) break;
        v14 = *(uint64_t*)v15 + 1;
        if ((int64_t)*(uint64_t*)v12 <= (int64_t)v14) {
            fmt_Errorf(&g_9725f4, 0x4a, 0, 0, 0) /* arguments inferred */;
            *(uint128_t*)v7 = unknown_xmm15_8b5be9;
            *(uint128_t*)v8 = unknown_xmm15_8b5be9;
            *(uint128_t*)v9 = unknown_xmm15_8b5be9;
            return *(uint32_t*)v7;
        }
        v11 = *(uint64_t*)v16 + 0x28;
        v5 = *(uint64_t*)v13;
    }
    *(uint64_t*)v7 = *(uint64_t*)v6;
    *(uint128_t*)v8 = *(uint128_t*)v17;
    *(uint128_t*)v9 = *(uint128_t*)v18;
    return *(uint32_t*)v7;
}
