// assumes: go_internal_amd64 at 22 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func13(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
    extern uint64_t g_1981878, g_1981880;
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
        v5 = *(uint64_t*)(unknown_rsp_a0e140 + 8);
        v4 = *(uint64_t*)(unknown_rsp_a0e140 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a0e140 + 0x18);
        v1 = unknown_rsp_a0e140;
        v2 = unknown_r14_a0e140;
        v3 = unknown_rbp_a0e140;
        v6 = unknown_rdx_a0e140;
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
    uint64_t v13 = tx2_internal_server_gmSpawnedRows(v5, v4, v10, &rbx=v12, &rcx=v14) /* arguments inferred */;
    uint64_t v15 = v1 - 0x10;
    *(uint64_t*)v15 = v13;
    uint64_t v16 = v1 - 0x38;
    *(uint64_t*)v16 = v12;
    uint64_t v17 = v1 - 0x30;
    *(uint64_t*)v17 = v14;
    uint64_t v18 = runtime_makemap_small(v13) /* arguments inferred */;
    uint64_t v19 = v1 - 0x18;
    *(uint64_t*)v19 = v18;
    uint64_t *v20 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v18, &g_cd08cc, 2) /* arguments inferred */;
    *v20 = (uint64_t)&g_c40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v20) /* arguments inferred */;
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
    uint64_t *v24 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd403a, 7) /* arguments inferred */;
    *v24 = (uint64_t)&g_c3f800;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v24) /* arguments inferred */;
    } else {
        v24[1] = *(uint64_t*)v22;
    }
    *(uint64_t*)v22 = runtime_convTstring(g_1981878, g_1981880) /* arguments inferred */;
    uint64_t *v25 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd7cb0, 0xb) /* arguments inferred */;
    *v25 = (uint64_t)&g_c42c20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v25) /* arguments inferred */;
    } else {
        v25[1] = *(uint64_t*)v22;
    }
    uint64_t v26 = path_filepath_Dir(g_1981878, g_1981880) /* arguments inferred */;
    *(uint64_t*)v22 = runtime_convTstring(v26) /* arguments inferred */;
    uint64_t *v27 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cd6c98, 0xa) /* arguments inferred */;
    *v27 = (uint64_t)&g_c42c20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v27) /* arguments inferred */;
    } else {
        v27[1] = *(uint64_t*)v22;
    }
    *(uint64_t*)v22 = runtime_convTstring(&g_cf87df, 0x1e) /* arguments inferred */;
    uint64_t *v28 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v19, &g_cdbbfc, 0xe) /* arguments inferred */;
    *v28 = (uint64_t)&g_c42c20;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierR8(v28) /* arguments inferred */;
    } else {
        v28[1] = *(uint64_t*)v22;
    }
    uint64_t v29 = *(uint64_t*)(*(uint64_t*)v11);
    return ((uint64_t (*)())v29)(*(uint64_t*)v9, *(uint64_t*)v8, 0xc8, &g_c5a920, *(uint64_t*)v19, v29) /* arguments inferred */;
}
