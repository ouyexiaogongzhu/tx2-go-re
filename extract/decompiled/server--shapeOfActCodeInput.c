// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t tx2_internal_server_shapeOfActCodeInput(uint64_t rax, uint64_t rbx) {
    extern uint64_t g_13e2a48;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_93fa10 + 8);
        v5 = *(uint64_t*)(unknown_rsp_93fa10 + 0x10);
        v1 = unknown_rsp_93fa10;
        v2 = unknown_r14_93fa10;
        v3 = unknown_rbp_93fa10;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v7;
    uint64_t v6 = tx2_internal_actcode_Normalize(v4, v5, &rbx=v7) /* arguments inferred */;
    if (v7 == 0) return (uint64_t)&g_ce5985;
    uint64_t v8 = v1 - 0x30;
    *(uint64_t*)v8 = v7;
    if ((uint8_t)tx2_internal_actcode_LooksLikeCode(v6) /* arguments inferred */ != 0) return (uint64_t)&g_d085ea;
    uint64_t v9 = v1 - 0x38;
    *(uint64_t*)v9 = g_13e2a48;
    uint64_t v10 = v1 - 0x28;
    *(uint128_t*)v10 = unknown_xmm15_93f95a;
    uint64_t v11 = v1 - 0x18;
    *(uint128_t*)v11 = unknown_xmm15_93f95a;
    uint64_t v12 = runtime_convT64(*(uint64_t*)v8) /* arguments inferred */;
    *(uint64_t*)v10 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x20) = v12;
    uint64_t v13 = runtime_convT64(*(uint64_t*)v9) /* arguments inferred */;
    *(uint64_t*)v11 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x10) = v13;
    return fmt_Sprintf(&g_d0ff01, 0x31, v10, 2, 2) /* arguments inferred */;
}
