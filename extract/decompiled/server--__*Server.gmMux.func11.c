// assumes: go_internal_amd64 at 22 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func11(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint8_t g_1981858;
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1981870, g_1981860, g_1974400;
    uint64_t v16, v17;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    uint128_t v8 = xmm15;
    uint64_t v9 = mxcsr;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_a0e855 + 8);
        v4 = *(uint64_t*)(unknown_rsp_a0e855 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0e855 + 0x18);
        v1 = unknown_rsp_a0e855;
        v2 = unknown_r14_a0e855;
        v3 = unknown_rbp_a0e855;
        v6 = unknown_rdx_a0e855;
        v8 = unknown_xmm15_a0e855;
        v9 = unknown_mxcsr_a0e855;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v4;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v5;
    uint64_t v12 = *(uint64_t*)(v6 + 8);
    uint64_t v13 = v1 - 0x38;
    *(uint64_t*)v13 = v12;
    if ((int64_t)g_1981870 > 0) {
        uint64_t v14 = v1 - 0x18;
        *(uint128_t*)v14 = v8;
        uint64_t v15 = runtime_convT64(g_1981870, v4, v12) /* arguments inferred */;
        *(uint64_t*)v14 = (uint64_t)&g_c42360;
        *(uint64_t*)(v1 - 0x10) = v15;
        v5 = fmt_Sprintf(&g_cd0742, 2, v14, 1, 1, &rbx=v16) /* arguments inferred */;
        v17 = v5;
    } else {
        v16 = 6;
        v17 = (uint64_t)&g_cd2dcb;
    }
    uint64_t v18 = v1 - 0x30;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = v1 - 0x48;
    *(uint64_t*)v19 = v16;
    uint64_t v20 = runtime_makemap_small(v5) /* arguments inferred */;
    uint64_t v21 = v1 - 0x20;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = runtime_mapassign_faststr(&g_c5a920, v20, &g_cd08cc, 2) /* arguments inferred */;
    *(uint64_t*)v22 = (uint64_t)&g_c40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrier((uint64_t)&g_1401908) /* arguments inferred */;
        v22 = (uint64_t)&g_1401908;
    } else {
        *(uint64_t*)(v22 + 8) = (uint64_t)&g_1401908;
    }
    uint64_t v23 = tx2_internal_server_gmSceneList(v22) /* arguments inferred */;
    uint64_t v24 = runtime_convTslice(v23) /* arguments inferred */;
    uint64_t v25 = v1 - 0x28;
    *(uint64_t*)v25 = v24;
    uint64_t *v26 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v21, &g_cd2b85, 6) /* arguments inferred */;
    *v26 = (uint64_t)&g_c3f740;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
    } else {
        v26[1] = *(uint64_t*)v25;
    }
    uint64_t v27 = v1 - 0x40;
    *(uint64_t*)v27 = g_1981858;
    uint64_t *v28 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v21, &g_cd902b, 0xc) /* arguments inferred */;
    *v28 = (uint64_t)&g_c40d60;
    uint64_t v29 = *(uint64_t*)v27 * 8 + 0x1401900;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v28) /* arguments inferred */;
    } else {
        v28[1] = v29;
    }
    uint128_t v30 = (uint128_t)g_1981860;
    flags_t v31 = __x86_float_bits64_compare_unordered__flags(mxcsr=v9, xmm0=v30, src=(uint64_t)0);
    if (!__x86_cond_a(v31)) v30 = (uint128_t)g_1974400;
    *(uint64_t*)v25 = runtime_convT64(v30) /* arguments inferred */;
    uint64_t *v32 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v21, &g_cd2b1f, 6) /* arguments inferred */;
    *v32 = (uint64_t)&g_c415a0;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v32) /* arguments inferred */;
    } else {
        v32[1] = *(uint64_t*)v25;
    }
    *(uint64_t*)v25 = runtime_convT64(g_1981870) /* arguments inferred */;
    uint64_t *v33 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v21, &g_cd4b3e, 8) /* arguments inferred */;
    *v33 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v33) /* arguments inferred */;
    } else {
        v33[1] = *(uint64_t*)v25;
    }
    *(uint64_t*)v25 = runtime_convTstring(*(uint64_t*)v18, *(uint64_t*)v19) /* arguments inferred */;
    uint64_t *v34 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v21, &g_cd8e9f, 0xc) /* arguments inferred */;
    *v34 = (uint64_t)&g_c42c20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierR8(v34) /* arguments inferred */;
    } else {
        v34[1] = *(uint64_t*)v25;
    }
    uint64_t v35 = *(uint64_t*)(*(uint64_t*)v13);
    return ((uint64_t (*)())v35)(*(uint64_t*)v11, *(uint64_t*)v10, 0xc8, &g_c5a920, *(uint64_t*)v21, v35) /* arguments inferred */;
}
