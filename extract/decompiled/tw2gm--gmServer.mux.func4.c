// assumes: go_internal_amd64 at 9 calls with inferred arguments
uint64_t main___gmServer__mux_func4(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8c7100 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8c7100 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8c7100 + 0x18);
        v1 = unknown_rsp_8c7100;
        v2 = unknown_r14_8c7100;
        v3 = unknown_rbp_8c7100;
        v6 = unknown_rdx_8c7100;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = *(uint64_t*)(v6 + 8);
    uint64_t v11 = v1 - 0x28;
    *(uint64_t*)v11 = v10;
    uint64_t v12;
    uint64_t v14;
    uint64_t v13 = main___gmServer__mergedChars(v10, v4, v10, &rbx=v12, &rcx=v14) /* arguments inferred */;
    uint64_t v15 = v1 - 0x10;
    *(uint64_t*)v15 = v13;
    uint64_t v16 = v1 - 0x38;
    *(uint64_t*)v16 = v12;
    uint64_t v17 = v1 - 0x30;
    *(uint64_t*)v17 = v14;
    uint64_t v18 = runtime_makemap_small(v13) /* arguments inferred */;
    uint64_t v19 = v1 - 0x18;
    *(uint64_t*)v19 = v18;
    uint64_t *v20 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v18, &g_94c153, 2) /* arguments inferred */;
    *v20 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v20) /* arguments inferred */;
    } else {
        v20[1] = (uint64_t)&g_d81128;
    }
    uint64_t v21 = runtime_convTslice(*(uint64_t*)v15, *(uint64_t*)v16, *(uint64_t*)v17) /* arguments inferred */;
    uint64_t v22 = v1 - 0x20;
    *(uint64_t*)v22 = v21;
    uint64_t *v23 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v19, &g_94cf33, 5) /* arguments inferred */;
    *v23 = (uint64_t)&g_8e84c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v23) /* arguments inferred */;
    } else {
        v23[1] = *(uint64_t*)v22;
    }
    return main___gmServer__writeJSON(*(uint64_t*)v11, *(uint64_t*)v9, *(uint64_t*)v8, 0xc8, &g_8fd7e0, *(uint64_t*)v19) /* arguments inferred */;
}
