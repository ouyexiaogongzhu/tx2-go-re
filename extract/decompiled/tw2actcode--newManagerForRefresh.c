// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_newManagerForRefresh(uint64_t rax) {
    extern uint64_t g_d399b0, g_d399b8, g_d399c0, g_d91640, g_d91648;
    uint64_t v5;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0x20;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c1b7a + 8);
        v1 = unknown_rsp_8c1b7a;
        v2 = unknown_r14_8c1b7a;
        v3 = unknown_rbp_8c1b7a;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 - 0x40;
    *(uint64_t*)v6 = *(uint64_t*)(v4 + 0x10);
    uint64_t v7 = runtime_newobject(&g_936980) /* arguments inferred */;
    uint64_t v8 = v1 - 0x48;
    *(uint64_t*)v8 = v7;
    uint64_t v9 = v1 - 0x50;
    *(uint64_t*)v9 = g_d399b0;
    uint64_t v10 = v1 - 0x58;
    *(uint64_t*)v10 = g_d399b8;
    uint64_t v11 = v1 - 0x60;
    *(uint64_t*)v11 = g_d399c0;
    uint64_t v12 = v1 - 0x38;
    *(uint128_t*)v12 = unknown_xmm15_8c1a97;
    uint64_t v13 = v1 - 0x28;
    *(uint128_t*)v13 = unknown_xmm15_8c1a97;
    uint64_t v14 = v1 - 0x18;
    *(uint128_t*)v14 = unknown_xmm15_8c1a97;
    uint64_t v15 = g_d91648;
    *(uint64_t*)v12 = g_d91640;
    *(uint64_t*)(v1 - 0x30) = v15;
    *(uint64_t*)v13 = (uint64_t)&g_949560;
    *(uint64_t*)v5 = 3;
    *(uint64_t*)v14 = (uint64_t)&g_94dab5;
    *(uint64_t*)(v1 - 0x10) = 0xb;
    uint64_t v16 = path_filepath_Join(v12, 3, 3, v15, (uint64_t)&g_94dab5) /* arguments inferred */;
    return tx2_internal_actcode_New(*(uint64_t*)v6, &g_a7fd68, *(uint64_t*)v8, *(uint64_t*)v9, *(uint64_t*)v10, *(uint64_t*)v11, v16) /* arguments inferred */;
}
