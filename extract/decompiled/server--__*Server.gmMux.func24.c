// assumes: go_internal_amd64 at 37 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func24(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint8_t g_19d6b66;
    extern uint32_t g_19d7cc0;
    extern uint64_t g_19d7178, g_19d71b0, g_19d7180, g_19d7158, g_19d7160;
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
        v5 = *(uint64_t*)(unknown_rsp_a09834 + 8);
        v4 = *(uint64_t*)(unknown_rsp_a09834 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a09834 + 0x18);
        v1 = unknown_rsp_a09834;
        v2 = unknown_r14_a09834;
        v3 = unknown_rbp_a09834;
        v6 = unknown_rdx_a09834;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = *(uint64_t*)(v6 + 0x10);
    uint64_t v11 = v1 - 0x28;
    *(uint64_t*)v11 = v10;
    uint64_t v12;
    uint64_t v14;
    uint64_t v13 = tx2_internal_server___Server__gmBotRows(*(uint64_t*)(v6 + 8), v4, v10, &rbx=v12, &rcx=v14) /* arguments inferred */;
    uint64_t v15 = v1 - 0x10;
    *(uint64_t*)v15 = v13;
    uint64_t v16 = v1 - 0x40;
    *(uint64_t*)v16 = v12;
    uint64_t v17 = v1 - 0x38;
    *(uint64_t*)v17 = v14;
    uint64_t v18 = runtime_makemap_small(v13) /* arguments inferred */;
    uint64_t v19 = v1 - 0x18;
    *(uint64_t*)v19 = v18;
    uint64_t *v20 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v18, &g_cd08cc, 2) /* arguments inferred */;
    *v20 = (uint64_t)&g_c40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v20) /* arguments inferred */;
    } else {
        v20[1] = (uint64_t)&g_1401908;
    }
    uint64_t v21 = runtime_convT64(*(uint64_t*)v16) /* arguments inferred */;
    uint64_t v22 = v1 - 0x20;
    *(uint64_t*)v22 = v21;
    uint64_t *v23 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd1db0, 5) /* arguments inferred */;
    *v23 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v23) /* arguments inferred */;
    } else {
        v23[1] = *(uint64_t*)v22;
    }
    *(uint64_t*)v22 = runtime_convTslice(*(uint64_t*)v15, *(uint64_t*)v16, *(uint64_t*)v17) /* arguments inferred */;
    uint64_t *v24 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd147e, 4) /* arguments inferred */;
    *v24 = (uint64_t)&g_c3f640;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v24) /* arguments inferred */;
    } else {
        v24[1] = *(uint64_t*)v22;
    }
    uint64_t v25 = v1 - 0x30;
    *(uint64_t*)v25 = g_19d6b66;
    uint64_t *v26 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd3d15, 7) /* arguments inferred */;
    *v26 = (uint64_t)&g_c40d60;
    uint64_t v27 = *(uint64_t*)v25 * 8 + 0x1401900;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
    } else {
        v26[1] = v27;
    }
    *(uint64_t*)v22 = runtime_convT64(g_19d7178) /* arguments inferred */;
    uint64_t v28 = runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd0d39, 3) /* arguments inferred */;
    *(uint64_t*)v28 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        v28 = *(uint64_t*)v22;
        runtime_gcWriteBarrier(v28) /* arguments inferred */;
    } else {
        *(uint64_t*)(v28 + 8) = *(uint64_t*)v22;
    }
    uint64_t v29 = tx2_internal_server_gmBotSchools(v28) /* arguments inferred */;
    *(uint64_t*)v22 = runtime_convTslice(v29) /* arguments inferred */;
    uint64_t *v30 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd3fe6, 7) /* arguments inferred */;
    *v30 = (uint64_t)&g_c3d980;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v30) /* arguments inferred */;
    } else {
        v30[1] = *(uint64_t*)v22;
    }
    *(uint64_t*)v22 = runtime_convT64(g_19d71b0) /* arguments inferred */;
    uint64_t *v31 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd2cdb, 6) /* arguments inferred */;
    *v31 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v31) /* arguments inferred */;
    } else {
        v31[1] = *(uint64_t*)v22;
    }
    *(uint64_t*)v22 = runtime_convT64(g_19d7180) /* arguments inferred */;
    uint64_t *v32 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd3f14, 7) /* arguments inferred */;
    *v32 = (uint64_t)&g_c415a0;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v32) /* arguments inferred */;
    } else {
        v32[1] = *(uint64_t*)v22;
    }
    *(uint64_t*)v22 = runtime_convT64(g_19d7158) /* arguments inferred */;
    uint64_t *v33 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd27d7, 6) /* arguments inferred */;
    *v33 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v33) /* arguments inferred */;
    } else {
        v33[1] = *(uint64_t*)v22;
    }
    *(uint64_t*)v22 = runtime_convT64(g_19d7160) /* arguments inferred */;
    uint64_t *v34 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd3d1c, 7) /* arguments inferred */;
    *v34 = (uint64_t)&g_c415a0;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v34) /* arguments inferred */;
    } else {
        v34[1] = *(uint64_t*)v22;
    }
    uint64_t *v35 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd4b56, 8) /* arguments inferred */;
    *v35 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierSI(v35) /* arguments inferred */;
    } else {
        v35[1] = (uint64_t)&g_100fc98;
    }
    uint64_t *v36 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd4b36, 8) /* arguments inferred */;
    *v36 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierR8(v36) /* arguments inferred */;
    } else {
        v36[1] = (uint64_t)&g_100fd08;
    }
    uint64_t v37 = *(uint64_t*)(*(uint64_t*)v11);
    return ((uint64_t (*)())v37)(*(uint64_t*)v9, *(uint64_t*)v8, 0xc8, &g_c5a920, *(uint64_t*)v19, v37) /* arguments inferred */;
}
