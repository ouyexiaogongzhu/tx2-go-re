// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t main_evalHealth(uint64_t *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    extern uint32_t g_6c06f0;
    uint64_t v26, v27, v28, v29, v34, v35, v44, v45, v47;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint8_t v4 = rcx;
    uint64_t v5 = rdi;
    uint64_t v6 = rsi;
    uint64_t v7 = r8;
    uint64_t v8 = r9;
    uint128_t v9 = xmm15;
    uint8_t v10 = rbx;
    uint64_t *v11 = rax;
    while (v1 - 0xd8 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 0xd8) = (uint64_t)v11;
        *(uint8_t*)(v1 + 0xe0) = v10;
        *(uint8_t*)(v1 + 0xe8) = v4;
        *(uint64_t*)(v1 + 0xf0) = v5;
        *(uint64_t*)(v1 + 0xf8) = v6;
        *(uint64_t*)(v1 + 0x100) = v7;
        *(uint64_t*)(v1 + 0x108) = v8;
        runtime_morestack_noctxt(/* unknown arguments */);
        v11 = *(uint64_t **)(unknown_rsp_51ead7 + 0xd8);
        v10 = *(uint8_t*)(unknown_rsp_51ead7 + 0xe0);
        v4 = *(uint8_t*)(unknown_rsp_51ead7 + 0xe8);
        v5 = *(uint64_t*)(unknown_rsp_51ead7 + 0xf0);
        v6 = *(uint64_t*)(unknown_rsp_51ead7 + 0xf8);
        v7 = *(uint64_t*)(unknown_rsp_51ead7 + 0x100);
        v8 = *(uint64_t*)(unknown_rsp_51ead7 + 0x108);
        v1 = unknown_rsp_51ead7;
        v2 = unknown_r14_51ead7;
        v3 = unknown_rbp_51ead7;
        v9 = unknown_xmm15_51ead7;
    }
    uint64_t v12 = v1 - 8;
    *(uint64_t*)v12 = v3;
    uint64_t v13 = v1 + 0xe8;
    *(uint8_t*)v13 = v4;
    *(uint64_t*)(v1 + 0xf0) = v5;
    *(uint64_t*)(v1 + 0xf8) = v6;
    *(uint64_t*)(v1 + 0x100) = v7;
    *(uint64_t*)(v1 + 0x108) = v8;
    uint64_t v14 = v1 - 0x38;
    *(uint128_t*)v14 = v9;
    uint64_t v15 = v1 - 0x30;
    *(uint128_t*)v15 = v9;
    uint64_t v16 = v1 - 0x20;
    *(uint128_t*)v16 = v9;
    uint64_t v17 = v1 - 0x18;
    *(uint128_t*)v17 = v9;
    uint8_t v18 = v10;
    *(uint8_t*)v16 = v18;
    *(uint8_t*)(v1 - 0x1d) = *(uint8_t*)v13;
    if (v18 == 0) {
        *(uint64_t*)v17 = (uint64_t)&g_564f04;
        *(uint64_t*)(v1 - 0x10) = 0xc;
        *(uint64_t*)v14 = *(uint64_t*)v16;
        *(uint128_t*)v15 = *(uint128_t*)v17;
        return *(uint8_t*)v14;
    }
    uint64_t v19 = v1 + 0xd8;
    *(uint64_t*)v19 = (uint64_t)v11;
    uint64_t v20 = v11[0x17];
    uint64_t v21 = v11[0x16];
    if (v20 != 0) {
        *(uint8_t*)(v1 - 0x1f) = main_probeTCP(v21, v20, 0x11e1a300, v5, v6, v7, v8) /* arguments inferred */;
        v11 = *(uint64_t **)v19;
    } else {
        *(uint8_t*)(v1 - 0x1f) = 1;
    }
    if (*(uint8_t*)(v1 - 0x1f) == 0) {
        uint64_t v22;
        uint64_t v23 = runtime_concatstring2(0, &g_565236, 0xd, v11[0x16], v11[0x17], &rbx=v22) /* arguments inferred */;
        uint64_t v24 = v1 - 0x40;
        *(uint64_t*)v24 = v23;
        uint64_t v25 = v1 - 0x60;
        *(uint64_t*)v25 = v22;
        v28 = runtime_growslice(&g_53b540, 0, 0, 0, 1, &rbx=v27, &rcx=v26) /* arguments inferred */;
        *(uint64_t*)(v28 + 8) = *(uint64_t*)v25;
        if (g_6c06f0 != 0) {
            v28 = runtime_gcWriteBarrierDX(v28, &rbx=v27, &rcx=v26) /* arguments inferred */;
        } else {
            *(uint64_t*)v28 = *(uint64_t*)v24;
        }
        v29 = v27 + 1;
        v11 = *(uint64_t **)v19;
    } else {
        v26 = 0;
        v28 = 0;
        v29 = 0;
    }
    if (*(uint8_t*)(v11 + 0x15 /* 0xa8 bytes */) == 0) {
        *(uint8_t*)(v1 - 0x1e) = 1;
    } else {
        uint64_t v30 = v1 - 0x50;
        *(uint64_t*)v30 = v28;
        uint64_t v31 = v1 - 0x80;
        *(uint64_t*)v31 = v29;
        uint64_t v32 = v1 - 0x78;
        *(uint64_t*)v32 = v26;
        uint8_t v33 = main___registryView__lookup(v13, v11) /* arguments inferred */;
        *(uint8_t*)(v1 - 0x1e) = v33;
        if (*(uint8_t*)v13 == 0 || v33 != 0) {
            v34 = *(uint64_t*)v32;
            v29 = *(uint64_t*)v31;
            v28 = *(uint64_t*)v30;
        } else {
            v35 = *(uint64_t*)v31;
            v29 = v35 + 1;
            v34 = *(uint64_t*)v32;
            if (v34 < v29) {
                uint64_t v36;
                v28 = runtime_growslice(&g_53b540, *(uint64_t*)v30, v35, v34, v29, &rbx=v36, &rcx=v34) /* arguments inferred */;
                v29 = v36 + 1;
                v35 = *(uint64_t*)v31;
            } else {
                v28 = *(uint64_t*)v30;
            }
            uint64_t v37 = v28 + (v35 << 4);
            *(uint64_t*)(v37 + 8) = 0x1b;
            if (g_6c06f0 != 0) {
                v28 = runtime_gcWriteBarrierR8(v28, &rcx=v34, &rsi=v29) /* arguments inferred */;
            } else {
                *(uint64_t*)v37 = (uint64_t)&g_569c6c;
            }
        }
        if (*(uint8_t*)v13 != 0) {
            uint64_t v38 = v1 - 0x48;
            *(uint64_t*)v38 = v28;
            uint64_t v39 = v1 - 0x68;
            *(uint64_t*)v39 = v34;
            uint64_t v40 = v1 - 0x70;
            *(uint64_t*)v40 = v29;
            uint64_t v41 = v1 - 0x168;
            *(uint64_t*)v41 = v12;
            uint64_t v42 = sub_462b6c(v28) /* arguments inferred */;
            *(uint64_t*)v41 = *(uint64_t*)v41;
            uint64_t v43 = sub_462b5e(v42) /* arguments inferred */;
            uint8_t v46 = main_probeVerdict(v43, &rbx=v45, &rcx=v44) /* arguments inferred */;
            if (v46 == 0) {
                v29 = *(uint64_t*)v40;
                v28 = *(uint64_t*)v38;
            } else {
                v47 = *(uint64_t*)v40;
                v29 = v47 + 1;
                if (*(uint64_t*)v39 < v29) {
                    uint64_t v48 = v1 - 0x88;
                    *(uint64_t*)v48 = v44;
                    uint64_t v49 = v1 - 0x58;
                    *(uint64_t*)v49 = v45;
                    uint64_t v50;
                    v28 = runtime_growslice(&g_53b540, *(uint64_t*)v38, v47, *(uint64_t*)v39, v29, &rbx=v50) /* arguments inferred */;
                    v29 = v50 + 1;
                    v47 = *(uint64_t*)v40;
                    v45 = *(uint64_t*)v49;
                    v44 = *(uint64_t*)v48;
                } else {
                    v28 = *(uint64_t*)v38;
                }
                uint64_t v51 = v28 + (v47 << 4);
                *(uint64_t*)(v51 + 8) = v44;
                if (g_6c06f0 != 0) {
                    v28 = runtime_gcWriteBarrierBX(v28, &rsi=v29) /* arguments inferred */;
                } else {
                    *(uint64_t*)v51 = v45;
                }
            }
        }
    }
    *(uint8_t*)(v1 - 0x1c) = v29 == 0;
    uint64_t v52;
    uint64_t v53 = strings_Join(v28, &rbx=v52) /* arguments inferred */;
    *(uint64_t*)v17 = v53;
    *(uint64_t*)(v1 - 0x10) = v52;
    *(uint64_t*)v14 = *(uint64_t*)v16;
    *(uint128_t*)v15 = *(uint128_t*)v17;
    return *(uint8_t*)v14;
}
