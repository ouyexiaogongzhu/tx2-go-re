// assumes: go_internal_amd64 at 34 calls with inferred arguments
uint64_t main___gmServer__mux_func5(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    uint64_t v8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (true) {
        v8 = v1 - 0x30;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8c6fa5 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8c6fa5 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8c6fa5 + 0x18);
        v1 = unknown_rsp_8c6fa5;
        v2 = unknown_r14_8c6fa5;
        v3 = unknown_rbp_8c6fa5;
        v6 = unknown_rdx_8c6fa5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 0x10;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = *(uint64_t*)(v6 + 8);
    uint64_t v12 = v1 - 0x48;
    *(uint64_t*)v12 = v11;
    uint64_t v13;
    uint64_t v15;
    uint64_t v16;
    uint64_t v17;
    uint64_t v18;
    uint64_t v19;
    uint64_t v14 = main___gmServer__mergedSpawned(v11, v4, v11, &rbx=v13, &rcx=v15, &rdi=v16, &rsi=v17, &r8=v18, &r9=v19) /* arguments inferred */;
    *(uint64_t*)v8 = v14;
    uint64_t v20 = v1 - 0x80;
    *(uint64_t*)v20 = v13;
    uint64_t v21 = v1 - 0x78;
    *(uint64_t*)v21 = v15;
    uint64_t v22 = v1 - 0x70;
    *(uint64_t*)v22 = v16;
    uint64_t v23 = v1 - 0x38;
    *(uint64_t*)v23 = v17;
    uint64_t v24 = v1 - 0x68;
    *(uint64_t*)v24 = v18;
    uint64_t v25 = v1 - 0x60;
    *(uint64_t*)v25 = v19;
    uint64_t v26 = runtime_makemap_small(v14) /* arguments inferred */;
    uint64_t v27 = v1 - 0x50;
    *(uint64_t*)v27 = v26;
    uint64_t *v28 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v26, &g_94c153, 2) /* arguments inferred */;
    *v28 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v28) /* arguments inferred */;
    } else {
        v28[1] = (uint64_t)&g_d81128;
    }
    uint64_t v29 = runtime_convT64(*(uint64_t*)v20) /* arguments inferred */;
    uint64_t v30 = v1 - 0x40;
    *(uint64_t*)v30 = v29;
    uint64_t *v31 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v27, &g_94cf51, 5) /* arguments inferred */;
    *v31 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v31) /* arguments inferred */;
    } else {
        v31[1] = *(uint64_t*)v30;
    }
    *(uint64_t*)v30 = runtime_convTslice(*(uint64_t*)v8, *(uint64_t*)v20, *(uint64_t*)v21) /* arguments inferred */;
    uint64_t *v32 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v27, &g_94e46b, 7) /* arguments inferred */;
    *v32 = (uint64_t)&g_8e84c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v32) /* arguments inferred */;
    } else {
        v32[1] = *(uint64_t*)v30;
    }
    uint64_t *v33 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v27, &g_950139, 0xa) /* arguments inferred */;
    *v33 = (uint64_t)&g_8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierSI(v33) /* arguments inferred */;
    } else {
        v33[1] = (uint64_t)&g_aaace0;
    }
    uint64_t *v34 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v27, &g_952f88, 0xe) /* arguments inferred */;
    *v34 = (uint64_t)&g_8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierSI(v34) /* arguments inferred */;
    } else {
        v34[1] = (uint64_t)&g_aaacf0;
    }
    uint64_t *v35 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v27, &g_94fecd, 0xa) /* arguments inferred */;
    *v35 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v35) /* arguments inferred */;
    } else {
        v35[1] = (uint64_t)&g_d81128;
    }
    *(uint64_t*)v30 = runtime_convT64(*(uint64_t*)v22) /* arguments inferred */;
    uint64_t *v36 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v27, &g_94ecff, 8) /* arguments inferred */;
    *v36 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v36) /* arguments inferred */;
    } else {
        v36[1] = *(uint64_t*)v30;
    }
    *(uint64_t*)v30 = runtime_convT64(*(uint64_t*)(*(uint64_t*)v12 + 0x18)) /* arguments inferred */;
    uint64_t *v37 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v27, &g_94f665, 9) /* arguments inferred */;
    *v37 = (uint64_t)&g_8eba80;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v37) /* arguments inferred */;
    } else {
        v37[1] = *(uint64_t*)v30;
    }
    if (*(uint64_t*)v24 != 0) {
        *(uint64_t*)v30 = runtime_convTslice(*(uint64_t*)v23, *(uint64_t*)v24, *(uint64_t*)v25) /* arguments inferred */;
        uint64_t *v38 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v27, &g_94ecf7, 8) /* arguments inferred */;
        *v38 = (uint64_t)&g_8e91c0;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v38) /* arguments inferred */;
        } else {
            v38[1] = *(uint64_t*)v30;
        }
        uint64_t v39;
        uint64_t v40 = strings_Join(*(uint64_t*)v23, *(uint64_t*)v24, *(uint64_t*)v25, &g_94c2cd, 3, &rbx=v39) /* arguments inferred */;
        *(uint64_t*)v8 = v40;
        uint64_t v41 = v1 - 0x58;
        *(uint64_t*)v41 = v39;
        uint64_t v42 = v1 - 0x28;
        *(uint128_t*)v42 = unknown_xmm15_8c6e77;
        uint64_t v43 = v1 - 0x18;
        *(uint128_t*)v43 = unknown_xmm15_8c6e77;
        uint64_t v44 = runtime_convT64(*(uint64_t*)v24) /* arguments inferred */;
        *(uint64_t*)v42 = (uint64_t)&g_8eba80;
        *(uint64_t*)(v1 - 0x20) = v44;
        uint64_t v45 = runtime_convTstring(*(uint64_t*)v8, *(uint64_t*)v41) /* arguments inferred */;
        *(uint64_t*)v43 = (uint64_t)&g_8ec380;
        *(uint64_t*)(v1 - 0x10) = v45;
        uint64_t v46 = fmt_Sprintf(&g_9746a7, 0x8e, v42, 2, 2) /* arguments inferred */;
        *(uint64_t*)v30 = runtime_convTstring(v46) /* arguments inferred */;
        uint64_t *v47 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v27, &g_950bc9, 0xb) /* arguments inferred */;
        *v47 = (uint64_t)&g_8ec380;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierDX(v47) /* arguments inferred */;
        } else {
            v47[1] = *(uint64_t*)v30;
        }
    }
    return main___gmServer__writeJSON(*(uint64_t*)v12, *(uint64_t*)v10, *(uint64_t*)v9, 0xc8, &g_8fd7e0, *(uint64_t*)v27) /* arguments inferred */;
}
