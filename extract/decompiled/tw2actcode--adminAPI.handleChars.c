struct s_8bc820_1 {
    uint16_t field_0;
    uint8_t field_2;
};
// assumes: go_internal_amd64 at 9 calls with inferred arguments
uint64_t main___adminAPI__handleChars(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_de8f20;
    uint64_t v9;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rcx;
    uint64_t v5 = rbx;
    uint64_t v6 = rdi;
    uint64_t v7 = rax;
    uint128_t v8 = xmm15;
    while (true) {
        v9 = v1 - 8;
        if (v9 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v4;
        *(uint64_t*)(v1 + 0x20) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_8bca01 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8bca01 + 0x10);
        v4 = *(uint64_t*)(unknown_rsp_8bca01 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_8bca01 + 0x20);
        v1 = unknown_rsp_8bca01;
        v2 = unknown_r14_8bca01;
        v3 = unknown_rbp_8bca01;
        v8 = unknown_xmm15_8bca01;
    }
    uint64_t v10 = v1 - 0x88;
    *(uint64_t*)v9 = v3;
    uint64_t v11 = v1 + 0x18;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v5;
    struct s_8bc820_1 *v13 = (struct s_8bc820_1 *)*(uint64_t*)v6;
    if (*(uint64_t*)(v6 + 8) == 3 && v13->field_0 == 0x4547 && v13->field_2 == 0x54) {
        uint64_t v14 = v1 + 0x20;
        *(uint64_t*)v14 = v6;
        uint64_t v15 = v1 - 0x18;
        *(uint64_t*)v15 = v7;
        *(uint128_t*)v10 = v8;
        uint64_t v16 = main___adminAPI__passPassword(v7, v5, v4, v6, 0, 0, 0, 0) /* arguments inferred */;
        if ((uint8_t)v16 == 0) return v16;
        *(uint128_t*)v10 = unknown_xmm15_8bc968;
        *(uint64_t*)(v1 - 0x78) = (uint64_t)&g_951b98;
        *(uint64_t*)(v1 - 0x70) = 0xf;
        *(uint128_t*)(v1 - 0x68) = unknown_xmm15_8bc968;
        return main___adminAPI__forward(*(uint64_t*)v15, *(uint64_t*)v12, *(uint64_t*)v11, *(uint64_t*)v14, &g_949401, 3, &g_94ee4f, 0xd) /* arguments inferred */;
    }
    uint64_t v17 = runtime_makemap_small(v7, v5, v4, v6) /* arguments inferred */;
    uint64_t v18 = v1 - 0x10;
    *(uint64_t*)v18 = v17;
    uint64_t *v19 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v17, &g_9491a7, 2) /* arguments inferred */;
    *v19 = (uint64_t)&g_8e7280;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v19) /* arguments inferred */;
    } else {
        v19[1] = (uint64_t)&g_d53d60;
    }
    uint64_t *v20 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v18, &g_949572, 3) /* arguments inferred */;
    *v20 = (uint64_t)&g_8e9340;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v20) /* arguments inferred */;
    } else {
        v20[1] = (uint64_t)&g_a7cef0;
    }
    return main_writeQueryJSON(*(uint64_t*)v12, *(uint64_t*)v11, 0x195, &g_8fa040, *(uint64_t*)v18) /* arguments inferred */;
}
