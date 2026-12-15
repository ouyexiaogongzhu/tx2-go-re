// assumes: go_internal_amd64 at 18 calls with inferred arguments
uint64_t tx2_internal_server___Server__actCodeGate(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8) {
    extern uint8_t g_19d6bff;
    uint64_t v10;
    uint64_t *v28;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = r8;
    uint64_t v7 = rdi;
    uint64_t v8 = rcx;
    uint64_t v9 = rsi;
    while (true) {
        v10 = v1 - 0x60;
        if (v10 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v8;
        *(uint64_t*)(v1 + 0x20) = v7;
        *(uint64_t*)(v1 + 0x28) = v9;
        *(uint64_t*)(v1 + 0x30) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_93ead4 + 8);
        v5 = *(uint64_t*)(unknown_rsp_93ead4 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_93ead4 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_93ead4 + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_93ead4 + 0x28);
        v6 = *(uint64_t*)(unknown_rsp_93ead4 + 0x30);
        v1 = unknown_rsp_93ead4;
        v2 = unknown_r14_93ead4;
        v3 = unknown_rbp_93ead4;
    }
    uint64_t v11 = v1 - 0xe0;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v4;
    uint64_t v13 = v1 - 0x50;
    *(uint64_t*)v13 = v5;
    uint64_t v14 = v1 + 0x30;
    *(uint64_t*)v14 = v6;
    uint64_t v15 = v1 + 0x20;
    *(uint64_t*)v15 = v7;
    uint64_t v16 = v1 + 0x18;
    *(uint64_t*)v16 = v8;
    uint64_t v17 = v1 + 0x28;
    *(uint64_t*)v17 = v9;
    if ((uint8_t)tx2_internal_config_actCodeForceOff(v4, v5, v8, v7, v9, v6) /* arguments inferred */ != 0 || g_19d6bff == 0) return 1;
    uint64_t v18 = tx2_internal_server___Server__actCodeManager(*(uint64_t*)v12) /* arguments inferred */;
    if (v18 == 0) return 1;
    uint64_t v19 = v1 - 0x70;
    *(uint64_t*)v19 = v18;
    uint64_t v21;
    uint8_t v23;
    uint64_t v22;
    uint64_t v24;
    uint64_t v20 = tx2_internal_store___Db__AccountActCode(*(uint64_t*)(*(uint64_t*)(*(uint64_t*)v12 + 8) + 0x10), *(uint64_t*)v16, *(uint64_t*)v15, &rbx=v21, &rcx=v23, &rdi=v22, &rsi=v24) /* arguments inferred */;
    if (v22 != 0) {
        *(uint64_t*)(v1 - 0x68) = v24;
        *(uint64_t*)(v1 - 0x88) = v22;
        uint64_t v25 = v1 - 0x48;
        *(uint128_t*)v25 = unknown_xmm15_93e7a0;
        uint64_t v26 = runtime_convTstring(*(uint64_t*)v16, *(uint64_t*)v15) /* arguments inferred */;
        *(uint64_t*)v25 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x40) = v26;
        uint64_t v27 = fmt_Sprintf(&g_d1c8aa, 0x40, v25, 1, 1) /* arguments inferred */;
        v28 = *(uint64_t **)v12;
        uint64_t v29 = *v28;
        if (v29 != 0) {
            tx2_internal_logg___Logger__Error(v29, v27) /* arguments inferred */;
            v28 = *(uint64_t **)v12;
        }
        tx2_internal_server___Server__actCodeReject(v28, *(uint64_t*)v13, *(uint64_t*)v16, *(uint64_t*)v15, &g_ce373a, 0x12) /* arguments inferred */;
        return 0;
    }
    if (v23 == 0) {
        *(uint128_t*)v11 = unknown_xmm15_93e7a0;
        return tx2_internal_server___Server__actCodeConsumeFor(*(uint64_t*)v12, *(uint64_t*)v19, *(uint64_t*)v13, *(uint64_t*)v16, *(uint64_t*)v15, *(uint64_t*)v17, *(uint64_t*)v14, &g_cd32b1, 6) /* arguments inferred */;
    }
    if (v21 == 0) {
        *(uint64_t*)v11 = (uint64_t)&g_d099c4;
        *(uint64_t*)(v1 - 0xd8) = 0x2b;
        return tx2_internal_server___Server__actCodeConsumeFor(*(uint64_t*)v12, *(uint64_t*)v19, *(uint64_t*)v13, *(uint64_t*)v16, *(uint64_t*)v15, *(uint64_t*)v17, *(uint64_t*)v14, &g_cd9853, 0xc) /* arguments inferred */;
    }
    if (*(uint64_t*)v14 == 0) return 1;
    uint64_t v31;
    uint64_t v30 = tx2_internal_actcode_Mask(v20, /*?*/ v21, &rbx=v31) /* arguments inferred */;
    uint64_t v32 = v1 - 0x58;
    *(uint64_t*)v32 = v30;
    uint64_t v33 = v1 - 0x78;
    *(uint64_t*)v33 = v31;
    uint64_t v35;
    uint64_t v34 = tx2_internal_actcode_Normalize(*(uint64_t*)v17, *(uint64_t*)v14, &rbx=v35) /* arguments inferred */;
    uint64_t v37;
    uint64_t v36 = tx2_internal_actcode_Mask(v34, /*?*/ v35, &rbx=v37) /* arguments inferred */;
    *(uint64_t*)v10 = v36;
    uint64_t v38 = v1 - 0x80;
    *(uint64_t*)v38 = v37;
    uint64_t v39 = v1 - 0x38;
    *(uint128_t*)v39 = unknown_xmm15_93e7f7;
    uint64_t v40 = v1 - 0x28;
    *(uint128_t*)v40 = unknown_xmm15_93e7f7;
    uint64_t v41 = v1 - 0x18;
    *(uint128_t*)v41 = unknown_xmm15_93e7f7;
    uint64_t v42 = runtime_convTstring(*(uint64_t*)v16, *(uint64_t*)v15) /* arguments inferred */;
    *(uint64_t*)v39 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x30) = v42;
    uint64_t v43 = runtime_convTstring(*(uint64_t*)v32, *(uint64_t*)v33, (uint64_t)&g_c42c20) /* arguments inferred */;
    *(uint64_t*)v40 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x20) = v43;
    uint64_t v44 = runtime_convTstring(*(uint64_t*)v10, *(uint64_t*)v38, (uint64_t)&g_c42c20) /* arguments inferred */;
    *(uint64_t*)v41 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x10) = v44;
    uint64_t v45 = fmt_Sprintf(&g_d48230, 0x7b, v39, 3, 3) /* arguments inferred */;
    uint64_t v46 = *(uint64_t*)(*(uint64_t*)v12);
    if (v46 == 0) return 1;
    tx2_internal_logg___Logger__Info(v46, v45) /* arguments inferred */;
    return 1;
}
