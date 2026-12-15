// assumes: go_internal_amd64 at 9 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void tx2_internal_server___Server__ensureGrid(uint64_t rax) {
    extern uint8_t g_1974431, g_1974320;
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1974400, g_1974428, g_1974448, g_1974438;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_944f20 + 8);
        v1 = unknown_rsp_944f20;
        v2 = unknown_r14_944f20;
        v3 = unknown_rbp_944f20;
        v5 = unknown_mxcsr_944f20;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (*(uint64_t*)(v4 + 0x188) != 0 || g_1974431 == 0 || g_1974320 == 0) return;
    flags_t v6 = __x86_float_bits64_compare_unordered__flags(mxcsr=v5, xmm1=0, src=(uint64_t)g_1974400);
    if (__x86_cond_ae(v6)) return;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = tx2_internal_server_newPlayerGrid(v4) /* arguments inferred */;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrier(v8) /* arguments inferred */;
    } else {
        *(uint64_t*)(*(uint64_t*)v7 + 0x188) = v8;
    }
    uint64_t v9 = v1 - 0x48;
    *(uint128_t*)v9 = unknown_xmm15_944e00;
    uint64_t v10 = v1 - 0x38;
    *(uint128_t*)v10 = unknown_xmm15_944e00;
    uint64_t v11 = v1 - 0x28;
    *(uint128_t*)v11 = unknown_xmm15_944e00;
    uint64_t v12 = v1 - 0x18;
    *(uint128_t*)v12 = unknown_xmm15_944e00;
    uint64_t v13 = runtime_convT64(g_1974400) /* arguments inferred */;
    *(uint64_t*)v9 = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x40) = v13;
    uint64_t v14 = runtime_convT64(g_1974428) /* arguments inferred */;
    *(uint64_t*)v10 = (uint64_t)&g_c415a0;
    *(uint64_t*)(v1 - 0x30) = v14;
    uint64_t v15 = runtime_convT64(g_1974448) /* arguments inferred */;
    *(uint64_t*)v11 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x20) = v15;
    uint64_t v16 = runtime_convT64(g_1974438) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_c42360;
    *(uint64_t*)(v1 - 0x10) = v16;
    uint64_t v17 = fmt_Sprintf(&g_d56e42, 0xa8, v9, 4, 4) /* arguments inferred */;
    tx2_internal_logg___Logger__Info(*(uint64_t*)(*(uint64_t*)v7), v17) /* arguments inferred */;
}
