struct s_93e3c0_1 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
// assumes: go_internal_amd64 at 18 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void tx2_internal_server___Server__StartActCodes(uint64_t rax) {
    extern uint8_t g_19d6bff;
    extern uint64_t g_1964f30, g_1964f38, g_13e2a40, g_13e2a38;
    uint64_t v5, v12, v13, v33, v34;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (true) {
        v5 = v1 - 0x58;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_93e6ca + 8);
        v1 = unknown_rsp_93e6ca;
        v2 = unknown_r14_93e6ca;
        v3 = unknown_rbp_93e6ca;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = tx2_internal_server___Server__actCodeManager(v4) /* arguments inferred */;
    if (v7 == 0) return;
    uint64_t v8 = v1 - 0x80;
    *(uint64_t*)v8 = v7;
    uint64_t v9 = tx2_internal_actcode___Manager__Start(v7) /* arguments inferred */;
    if (v9 != 0) {
        uint64_t v10 = *(uint64_t*)(*(uint64_t*)v6);
        if (v10 != 0) tx2_internal_logg___Logger__Error(v10, &g_d1961d, 0x3c, v9) /* arguments inferred */;
        return;
    }
    uint64_t v11 = tx2_internal_config_actCodeForceOff(v9) /* arguments inferred */;
    if ((uint8_t)v11 == 0 && g_19d6bff != 0) {
        if ((uint8_t)tx2_internal_config_actCodeForceOff(v11) /* arguments inferred */ == 0) {
            v12 = g_1964f30;
            v13 = g_1964f38;
        } else {
            v13 = 0x17;
            v12 = (uint64_t)&g_cede30;
        }
        uint64_t v14 = g_13e2a40;
        uint64_t v15 = v1 - 0x90;
        *(uint64_t*)v15 = v14;
        uint64_t v16 = g_13e2a38;
        uint64_t v17 = v1 - 0x98;
        *(uint64_t*)v17 = v16;
        struct s_93e3c0_1 *v18 = (struct s_93e3c0_1 *)*(uint64_t*)v8;
        uint64_t v19 = v18->field_38;
        uint64_t v20 = v1 - 0x88;
        *(uint64_t*)v20 = v19;
        uint64_t v21 = v18->field_40;
        uint64_t v22 = v1 - 0xb0;
        *(uint64_t*)v22 = v21;
        uint64_t v23 = v1 - 0x48;
        *(uint128_t*)v23 = unknown_xmm15_93e555;
        uint64_t v24 = v1 - 0x38;
        *(uint128_t*)v24 = unknown_xmm15_93e555;
        uint64_t v25 = v1 - 0x28;
        *(uint128_t*)v25 = unknown_xmm15_93e555;
        uint64_t v26 = v1 - 0x18;
        *(uint128_t*)v26 = unknown_xmm15_93e555;
        uint64_t v27 = runtime_convTstring(v12, v13, v12, v16, v14, v21, v19) /* arguments inferred */;
        *(uint64_t*)v23 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x40) = v27;
        uint64_t v28 = runtime_convT64(*(uint64_t*)v15) /* arguments inferred */;
        *(uint64_t*)v24 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x30) = v28;
        uint64_t v29 = runtime_convT64(*(uint64_t*)v17) /* arguments inferred */;
        *(uint64_t*)v25 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x20) = v29;
        uint64_t v30 = runtime_convTstring(*(uint64_t*)v20, *(uint64_t*)v22, (uint64_t)&g_c42360) /* arguments inferred */;
        *(uint64_t*)v26 = (uint64_t)&g_c42c20;
        *(uint64_t*)(v1 - 0x10) = v30;
        uint64_t v31 = fmt_Sprintf(&g_d54560, 0x9f, v23, 4, 4) /* arguments inferred */;
        uint64_t v32 = *(uint64_t*)(*(uint64_t*)v6);
        if (v32 == 0) return;
        tx2_internal_logg___Logger__Info(v32, v31) /* arguments inferred */;
        return;
    }
    if ((uint8_t)tx2_internal_config_actCodeForceOff(v11) /* arguments inferred */ == 0) {
        v33 = g_1964f30;
        v34 = g_1964f38;
    } else {
        v34 = 0x17;
        v33 = (uint64_t)&g_cede30;
    }
    uint64_t v35 = g_13e2a40;
    uint64_t v36 = v1 - 0xa0;
    *(uint64_t*)v36 = v35;
    uint64_t v37 = g_13e2a38;
    uint64_t v38 = v1 - 0xa8;
    *(uint64_t*)v38 = v37;
    uint64_t v39 = v1 - 0x78;
    *(uint128_t*)v39 = unknown_xmm15_93e460;
    uint64_t v40 = v1 - 0x68;
    *(uint128_t*)v40 = unknown_xmm15_93e460;
    *(uint128_t*)v5 = unknown_xmm15_93e460;
    uint64_t v41 = runtime_convTstring(v33, v34, v33, v37, v35) /* arguments inferred */;
    *(uint64_t*)v39 = (uint64_t)&g_c42c20;
    *(uint64_t*)(v1 - 0x70) = v41;
    uint64_t v42 = runtime_convT64(*(uint64_t*)v36) /* arguments inferred */;
    *(uint64_t*)v40 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x60) = v42;
    uint64_t v43 = runtime_convT64(*(uint64_t*)v38) /* arguments inferred */;
    *(uint64_t*)v5 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x50) = v43;
    uint64_t v44 = fmt_Sprintf(&g_d44e5a, 0x75, v39, 3, 3) /* arguments inferred */;
    uint64_t v45 = *(uint64_t*)(*(uint64_t*)v6);
    if (v45 == 0) return;
    tx2_internal_logg___Logger__Info(v45, v44) /* arguments inferred */;
}
