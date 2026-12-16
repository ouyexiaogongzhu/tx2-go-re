// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_serveWS_func3() {
    uint64_t v5;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (true) {
        v5 = v1 - 0x10;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_880bc2;
        v2 = unknown_r14_880bc2;
        v3 = unknown_rbp_880bc2;
        v4 = unknown_rdx_880bc2;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)v5 = 0;
    uint64_t v6 = v1 - 0x59;
    *(uint8_t*)v6 = 0;
    uint64_t v7 = v1 - 0x48;
    *(uint64_t*)v7 = *(uint64_t*)(v4 + 8);
    uint64_t v8 = time_NewTicker(0x4c4b400) /* arguments inferred */;
    uint64_t v9 = v1 - 0x50;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = v1 - 0x40;
    *(uint128_t*)v10 = unknown_xmm15_880ae8;
    *(uint64_t*)v10 = (uint64_t)main_serveWS_func3_1 /* 0x880be0 */;
    *(uint64_t*)(v1 - 0x38) = v8;
    *(uint64_t*)v5 = v10;
    *(uint8_t*)v6 = 1;
    while (true) {
        uint64_t *v11 = *(uint64_t **)v7;
        uint64_t v12 = v11[0x25];
        uint64_t v13 = v1 - 0x30;
        uint64_t v14 = *(uint64_t*)v8;
        *(uint128_t*)v13 = unknown_xmm15_880ae8;
        uint64_t v15 = v1 - 0x20;
        *(uint128_t*)v15 = unknown_xmm15_880ae8;
        *(uint64_t*)v15 = v14;
        *(uint64_t*)v13 = v12;
        uint64_t v16 = runtime_selectgo(v13, v1 - 0x58, 0, 0, 2, 1, v11, v12) /* arguments inferred */;
        if (v16 == 0) break;
        if (v16 != 1) {
            return runtime_deferreturn(v16) /* arguments inferred */;
        }
        if ((uint8_t)tx2_internal_miniclient___Session__isInWorld(*(uint64_t*)v7) /* arguments inferred */ != 0) tx2_internal_miniclient___Session__SendAvatarUpdate(*(uint64_t*)v7) /* arguments inferred */;
        v8 = *(uint64_t*)v9;
    }
    *(uint8_t*)v6 = 0;
    uint64_t v17 = *(uint64_t*)(*(uint64_t*)v5);
    return ((uint64_t (*)())v17)(v17) /* arguments inferred */;
}
