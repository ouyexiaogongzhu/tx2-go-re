// assumes: go_internal_amd64 at 13 calls with inferred arguments
void main_main_func10(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint8_t v4 = rax;
    uint64_t v5 = rdx;
    uint128_t v6 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint8_t*)(v1 + 0x58) = v4;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint8_t*)(unknown_rsp_af1b39 + 0x58);
        v1 = unknown_rsp_af1b39;
        v2 = unknown_r14_af1b39;
        v3 = unknown_rbp_af1b39;
        v5 = unknown_rdx_af1b39;
        v6 = unknown_xmm15_af1b39;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 0x58;
    *(uint8_t*)v7 = v4;
    uint64_t v8 = *(uint64_t*)(v5 + 0x10);
    uint64_t v9 = v1 - 0x50;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = v1 - 0x58;
    *(uint64_t*)v10 = *(uint64_t*)(v5 + 8);
    uint64_t v11 = v1 + 0xc;
    if (*(uint8_t*)v11 == 3 || *(uint8_t*)v11 == 1) {
        uint64_t v12 = v1 - 0x38;
        *(uint128_t*)v12 = v6;
        uint64_t v13 = v1 - 0x28;
        *(uint128_t*)v13 = v6;
        uint64_t v14 = v1 - 0x18;
        *(uint128_t*)v14 = v6;
        *(uint64_t*)v12 = (uint64_t)&g_b39500;
        uint64_t v15 = (uint64_t)*(uint8_t*)v11 * 8 + 0x11537a0;
        *(uint64_t*)(v1 - 0x30) = v15;
        uint64_t v16 = runtime_convTstring(*(uint64_t*)(v1 + 0x10), *(uint64_t*)(v1 + 0x18), v15) /* arguments inferred */;
        *(uint64_t*)v13 = (uint64_t)&g_b2b340;
        *(uint64_t*)(v1 - 0x20) = v16;
        uint64_t v17 = runtime_convTstring((uint64_t)(*(uint8_t*)v7 != 0 ? (uint64_t)&g_bb7a73 : (uint64_t)&g_bb7a7f), 6, (uint64_t)&g_b2b340) /* arguments inferred */;
        *(uint64_t*)v14 = (uint64_t)&g_b2b340;
        *(uint64_t*)(v1 - 0x10) = v17;
        uint64_t v20;
        uint64_t v21;
        uint64_t v19;
        uint64_t v18 = fmt_Sprintf(&g_bc5a12, 0x13, v12, 3, 3, &rbx=v20, &rdi=v21, &rsi=v19) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v10, v18, /*?*/ v20, /*?*/ v21, /*?*/ v19) /* arguments inferred */;
        v4 = *(uint8_t*)v7;
        v8 = *(uint64_t*)v9;
        v6 = unknown_xmm15_af1a0a;
    }
    if (*(uint8_t*)v11 == 6 && v4 != 0) {
        uint64_t v22 = v1 - 0x48;
        *(uint128_t*)v22 = v6;
        uint64_t v23 = runtime_convTstring(*(uint64_t*)(v1 + 0x10), *(uint64_t*)(v1 + 0x18), v8) /* arguments inferred */;
        *(uint64_t*)v22 = (uint64_t)&g_b2b340;
        *(uint64_t*)(v1 - 0x40) = v23;
        uint64_t v24 = fmt_Sprintf(&g_bf1564, 0x44, v22, 1, 1) /* arguments inferred */;
        tx2_internal_logg___Logger__Info(*(uint64_t*)v10, v24) /* arguments inferred */;
        uint64_t *v25 = *(uint64_t **)v9;
        main_askWorldClock(*v25, *(uint64_t*)v10, v25) /* arguments inferred */;
        v4 = *(uint8_t*)v7;
        v8 = *(uint64_t*)v9;
        v6 = unknown_xmm15_af1a9a;
    }
    if (*(uint8_t*)v11 != 7 || v4 == 0) return;
    uint64_t v26 = v1 - 0x48;
    *(uint128_t*)v26 = v6;
    uint64_t v27 = runtime_convTstring(*(uint64_t*)(v1 + 0x10), *(uint64_t*)(v1 + 0x18), v8) /* arguments inferred */;
    *(uint64_t*)v26 = (uint64_t)&g_b2b340;
    *(uint64_t*)(v1 - 0x40) = v27;
    uint64_t v28 = fmt_Sprintf(&g_beee6c, 0x3e, v26, 1, 1) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v10, v28) /* arguments inferred */;
    uint64_t *v29 = *(uint64_t **)v9;
    main_askTeamRoster(*v29, *(uint64_t*)v10, v29) /* arguments inferred */;
}
