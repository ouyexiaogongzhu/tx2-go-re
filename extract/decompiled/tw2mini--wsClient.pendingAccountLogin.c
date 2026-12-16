// assumes: go_internal_amd64 at 16 calls with inferred arguments
uint64_t main___wsClient__pendingAccountLogin(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint32_t g_d840a0;
    uint64_t v14, v18, v22, v23, v24;
    uint64_t *v25;
    uint64_t *v26;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rsi;
    uint64_t v6 = r8;
    uint64_t v7 = rax;
    uint64_t v8 = rbx;
    uint64_t v9 = rcx;
    while (true) {
        if (v1 - 0x10 > *(uint64_t*)(v2 + 0x10)) {
            uint64_t v10 = v1 - 0x90;
            *(uint64_t*)(v1 - 8) = v3;
            uint64_t v11 = v1 + 0x20;
            *(uint64_t*)v11 = v4;
            uint64_t v12 = v1 + 0x28;
            *(uint64_t*)v12 = v5;
            uint64_t v13 = v1 - 0x59;
            *(uint8_t*)v13 = v6;
            v14 = v1 + 8;
            *(uint64_t*)v14 = v7;
            uint64_t v15 = v1 + 0x10;
            *(uint64_t*)v15 = v8;
            uint64_t v16 = v1 + 0x18;
            *(uint64_t*)v16 = v9;
            uint64_t v17 = time_Now(v7, v8, v9, v4, v5, v6) /* arguments inferred */;
            uint64_t v19;
            uint64_t v20;
            v18 = time_Time_Add(v17, &rbx=v19, &rcx=v20) /* arguments inferred */;
            *(uint64_t*)(v1 - 0x50) = v18;
            *(uint64_t*)(v1 - 0x58) = v19;
            *(uint64_t*)(v1 - 0x30) = v20;
            while (true) {
                uint64_t v21 = time_Now(v18) /* arguments inferred */;
                v22 = time_Time_Before(v21) /* arguments inferred */;
                if ((uint8_t)v22 == 0) {
                    v23 = runtime_makemap_small(v22) /* arguments inferred */;
                    v24 = v1 - 0x40;
                    *(uint64_t*)v24 = v23;
                    v25 = (uint64_t *)runtime_mapassign_faststr(&g_8af4e0, v23, &g_8f3b68, 1) /* arguments inferred */;
                    *v25 = (uint64_t)&g_8a0de0;
                    if (g_d840a0 != 0) {
                        runtime_gcWriteBarrierDX(v25) /* arguments inferred */;
                    } else {
                        v25[1] = (uint64_t)&g_a26d80;
                    }
                    v26 = (uint64_t *)runtime_mapassign_faststr(&g_8af4e0, *(uint64_t*)v24, &g_8f4049, 3) /* arguments inferred */;
                    *v26 = (uint64_t)&g_8a0de0;
                    if (g_d840a0 != 0) {
                        runtime_gcWriteBarrierCX(v26) /* arguments inferred */;
                    } else {
                        v26[1] = (uint64_t)&g_a26db0;
                    }
                    return main___wsClient__send(*(uint64_t*)v14, *(uint64_t*)v24) /* arguments inferred */;
                }
                uint64_t v27 = v1 - 0x38;
                *(uint64_t*)v27 = *(uint64_t*)(*(uint64_t*)(*(uint64_t*)v14 + 8) + 0x128);
                uint64_t v28 = time_NewTimer(0x5f5e100) /* arguments inferred */;
                uint64_t v29 = v1 - 0x28;
                uint64_t v30 = *(uint64_t*)v28;
                *(uint128_t*)v29 = unknown_xmm15_880eb4;
                uint64_t v31 = v1 - 0x18;
                *(uint128_t*)v31 = unknown_xmm15_880eb4;
                *(uint64_t*)v31 = *(uint64_t*)v27;
                *(uint64_t*)v29 = v30;
                v7 = runtime_selectgo(v29, v1 - 0x48, 0, 0, 2, 1, &rbx=v8, &rcx=v9, &rdi=v4, &rsi=v5, &r8=v6) /* arguments inferred */;
                if (v7 != 0) break;
                v18 = tx2_internal_miniclient___Session__channelKey(*(uint64_t*)(*(uint64_t*)v14 + 8)) /* arguments inferred */;
                if ((uint32_t)v18 != 0) {
                    time_Sleep(0x7270e00) /* arguments inferred */;
                    return tx2_internal_miniclient___Session__SendAccountLogin(*(uint64_t*)(*(uint64_t*)v14 + 8), *(uint64_t*)v15, *(uint64_t*)v16, *(uint64_t*)v11, *(uint64_t*)v12, *(uint8_t*)v13) /* arguments inferred */;
                }
            }
            if (v7 == 1) return v7;
            v1 = v10;
        }
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v8;
        *(uint64_t*)(v1 + 0x18) = v9;
        *(uint64_t*)(v1 + 0x20) = v4;
        *(uint64_t*)(v1 + 0x28) = v5;
        *(uint8_t*)(v1 + 0x30) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_881066 + 8);
        v8 = *(uint64_t*)(unknown_rsp_881066 + 0x10);
        v9 = *(uint64_t*)(unknown_rsp_881066 + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_881066 + 0x20);
        v5 = *(uint64_t*)(unknown_rsp_881066 + 0x28);
        v6 = *(uint8_t*)(unknown_rsp_881066 + 0x30);
        v1 = unknown_rsp_881066;
        v2 = unknown_r14_881066;
        v3 = unknown_rbp_881066;
    }
    v23 = runtime_makemap_small(v22) /* arguments inferred */;
    v24 = v1 - 0x40;
    *(uint64_t*)v24 = v23;
    v25 = (uint64_t *)runtime_mapassign_faststr(&g_8af4e0, v23, &g_8f3b68, 1) /* arguments inferred */;
    *v25 = (uint64_t)&g_8a0de0;
    if (g_d840a0 != 0) {
        runtime_gcWriteBarrierDX(v25) /* arguments inferred */;
    } else {
        v25[1] = (uint64_t)&g_a26d80;
    }
    v26 = (uint64_t *)runtime_mapassign_faststr(&g_8af4e0, *(uint64_t*)v24, &g_8f4049, 3) /* arguments inferred */;
    *v26 = (uint64_t)&g_8a0de0;
    if (g_d840a0 != 0) {
        runtime_gcWriteBarrierCX(v26) /* arguments inferred */;
    } else {
        v26[1] = (uint64_t)&g_a26db0;
    }
    return main___wsClient__send(*(uint64_t*)v14, *(uint64_t*)v24) /* arguments inferred */;
}
