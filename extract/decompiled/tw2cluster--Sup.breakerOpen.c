// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main___Sup__breakerOpen(uint64_t rax, uint64_t *rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi) {
    extern uint32_t g_6c06f0;
    uint64_t v9, v14, v15, v38;
    int64_t v22;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t v5 = rax;
    uint64_t *v6 = rbx;
    uint64_t v7 = rdi;
    uint64_t v8 = rcx;
    while (true) {
        v9 = v1 - 0x30;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = (uint64_t)v6;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_521b0c + 8);
        v6 = *(uint64_t **)(unknown_rsp_521b0c + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_521b0c + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_521b0c + 0x20);
        v4 = *(uint64_t*)(unknown_rsp_521b0c + 0x28);
        v1 = unknown_rsp_521b0c;
        v2 = unknown_r14_521b0c;
        v3 = unknown_rbp_521b0c;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x28) = v4;
    uint64_t v10 = *(uint64_t*)(v5 + 0x28);
    uint64_t v11 = v6[9];
    uint64_t v12 = v6[0xa];
    uint64_t v13 = v6[0xb];
    if (v12 == 0) {
        v14 = v11;
        v15 = 0;
    } else {
        uint64_t v16 = v1 + 8;
        *(uint64_t*)v16 = v5;
        uint64_t v17 = v1 + 0x10;
        *(uint64_t*)v17 = (uint64_t)v6;
        *(uint64_t*)v9 = v12;
        uint64_t v18 = v1 - 0x10;
        *(uint64_t*)v18 = v4;
        uint64_t v19 = v1 - 0x38;
        *(uint64_t*)v19 = v7;
        uint64_t v20 = v1 - 0x40;
        *(uint64_t*)v20 = v8;
        uint64_t v21 = v1 - 0x70;
        *(uint64_t*)v21 = v10 * 0x3b9aca00;
        v15 = 0;
        v22 = 0;
        v14 = v11;
        while (true) {
            uint64_t v23 = v1 - 0x60;
            *(uint64_t*)v23 = v13;
            uint64_t v24 = v1 - 0x68;
            *(uint64_t*)v24 = v15;
            uint64_t v25 = v1 - 0x48;
            *(uint64_t*)v25 = v22;
            uint64_t v26 = v1 - 0x18;
            *(uint64_t*)v26 = v11;
            uint64_t v27 = v1 - 0x28;
            *(uint64_t*)v27 = v14;
            uint64_t v28 = *(uint64_t*)(v11 + 0x10);
            uint64_t v29 = v1 - 0x20;
            *(uint64_t*)v29 = v28;
            uint64_t v30 = *(uint64_t*)(v11 + 8);
            uint64_t v31 = v1 - 0x50;
            *(uint64_t*)v31 = v30;
            uint64_t v32 = *(uint64_t*)v11;
            uint64_t v33 = v1 - 0x58;
            *(uint64_t*)v33 = v32;
            uint64_t v37;
            uint64_t v35;
            uint64_t v36;
            int64_t v34 = time_Time_Sub(v8, v7, v4, v32, v30, v28, v11, v30, &r8=v37, &r9=v35, &r10=v36) /* arguments inferred */;
            if (v34 > (int64_t)*(uint64_t*)v21) {
                v15 = *(uint64_t*)v24;
                v13 = *(uint64_t*)v23;
                v14 = *(uint64_t*)v27;
            } else {
                v38 = *(uint64_t*)v24;
                v15 = v38 + 1;
                v13 = *(uint64_t*)v23;
                if (v13 < v15) {
                    uint64_t v39;
                    v14 = runtime_growslice(&g_560480, *(uint64_t*)v27, v38, v13, v15, /*?*/ v37, /*?*/ v35, /*?*/ v36, &rbx=v39, &rcx=v13) /* arguments inferred */;
                    v15 = v39 + 1;
                    v38 = *(uint64_t*)v24;
                } else {
                    v14 = *(uint64_t*)v27;
                }
                uint64_t v40 = v14 + (v38 + v38 * 2) * 8;
                *(uint64_t*)v40 = *(uint64_t*)v33;
                *(uint64_t*)(v40 + 8) = *(uint64_t*)v31;
                if (g_6c06f0 != 0) {
                    v14 = runtime_gcWriteBarrierR9(v14, &rcx=v13, &rsi=v15) /* arguments inferred */;
                } else {
                    *(uint64_t*)(v40 + 0x10) = *(uint64_t*)v29;
                }
            }
            v22 = *(uint64_t*)v25 + 1;
            if ((int64_t)*(uint64_t*)v9 <= v22) break;
            v11 = *(uint64_t*)v26 + 0x18;
            v8 = *(uint64_t*)v20;
            v4 = *(uint64_t*)v18;
            v7 = *(uint64_t*)v19;
        }
        v6 = *(uint64_t **)v17;
        v5 = *(uint64_t*)v16;
    }
    v6[0xa] = v15;
    v6[0xb] = v13;
    if (g_6c06f0 != 0) {
        v5 = runtime_gcWriteBarrierR9(v5, v6, &rcx=v15) /* arguments inferred */;
        return (v5 & 0xffffffffffffff00) | ((int64_t)*(uint64_t*)(v5 + 0x30) <= (int64_t)v15);
    }
    v6[9] = v14;
    return (v5 & 0xffffffffffffff00) | ((int64_t)*(uint64_t*)(v5 + 0x30) <= (int64_t)v15);
}
