// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_serveWS_func2() {
    extern uint32_t g_d840a0;
    uint64_t v6, v14, v15, v16;
    uint64_t *v7;
    uint64_t *v17;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint128_t v5 = xmm15;
    while (true) {
        if (v1 > *(uint64_t*)(v2 + 0x10)) {
            *(uint64_t*)(v1 - 8) = v3;
            v6 = v1 - 0x40;
            *(uint64_t*)v6 = *(uint64_t*)(v4 + 0x10);
            v7 = *(uint64_t **)(v4 + 8);
            uint64_t v8 = v1 - 0x48;
            *(uint64_t*)v8 = (uint64_t)v7;
            while (true) {
                uint64_t v9 = v1 - 0x38;
                uint64_t v10 = v7[0x22];
                *(uint64_t*)v9 = 0;
                uint64_t v11 = v7[0x25];
                uint64_t v12 = v1 - 0x28;
                *(uint128_t*)v12 = v5;
                uint64_t v13 = v1 - 0x18;
                *(uint128_t*)v13 = v5;
                *(uint64_t*)v13 = v10;
                *(uint64_t*)(v1 - 0x10) = v9;
                *(uint64_t*)v12 = v11;
                v14 = runtime_selectgo(v12, v1 - 0x50, 0, 0, 2, 1, v9, v11) /* arguments inferred */;
                if (v14 == 0) {
                    v15 = runtime_makemap_small(v14) /* arguments inferred */;
                    v16 = v1 - 0x30;
                    *(uint64_t*)v16 = v15;
                    v17 = (uint64_t *)runtime_mapassign_faststr(&g_8af4e0, v15, &g_8f3b68, 1) /* arguments inferred */;
                    *v17 = (uint64_t)&g_8a0de0;
                    if (g_d840a0 != 0) {
                        runtime_gcWriteBarrierCX(v17) /* arguments inferred */;
                    } else {
                        v17[1] = (uint64_t)&g_a26da0;
                    }
                    return main___wsClient__send(*(uint64_t*)v6, *(uint64_t*)v16) /* arguments inferred */;
                }
                if (v14 != 1) break;
                main___wsClient__send(*(uint64_t*)v6, *(uint64_t*)v9) /* arguments inferred */;
                v7 = *(uint64_t **)v8;
                v5 = unknown_xmm15_880c77;
            }
        }
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_880d59;
        v2 = unknown_r14_880d59;
        v3 = unknown_rbp_880d59;
        v4 = unknown_rdx_880d59;
        v5 = unknown_xmm15_880d59;
    }
    v15 = runtime_makemap_small(v14) /* arguments inferred */;
    v16 = v1 - 0x30;
    *(uint64_t*)v16 = v15;
    v17 = (uint64_t *)runtime_mapassign_faststr(&g_8af4e0, v15, &g_8f3b68, 1) /* arguments inferred */;
    *v17 = (uint64_t)&g_8a0de0;
    if (g_d840a0 != 0) {
        runtime_gcWriteBarrierCX(v17) /* arguments inferred */;
    } else {
        v17[1] = (uint64_t)&g_a26da0;
    }
    return main___wsClient__send(*(uint64_t*)v6, *(uint64_t*)v16) /* arguments inferred */;
}
