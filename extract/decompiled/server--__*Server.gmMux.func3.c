// assumes: go_internal_amd64 at 29 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func3(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0, g_19d79f8, g_19d7a38, g_19d7a28;
    extern uint64_t g_19d7628, g_19d7630, g_197e328, g_197e308;
    uint64_t v32, v34;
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
        v5 = *(uint64_t*)(unknown_rsp_a1074e + 8);
        v4 = *(uint64_t*)(unknown_rsp_a1074e + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a1074e + 0x18);
        v1 = unknown_rsp_a1074e;
        v2 = unknown_r14_a1074e;
        v3 = unknown_rbp_a1074e;
        v6 = unknown_rdx_a1074e;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = *(uint64_t*)(v6 + 8);
    uint64_t v11 = v1 - 0x30;
    *(uint64_t*)v11 = v10;
    uint64_t v12;
    uint64_t v14;
    uint64_t v13 = tx2_internal_itemdata_Equipments(v5, v4, v10, &rbx=v12, &rcx=v14) /* arguments inferred */;
    uint64_t v15 = v1 - 0x10;
    *(uint64_t*)v15 = v13;
    uint64_t v16 = v1 - 0x40;
    *(uint64_t*)v16 = v12;
    uint64_t v17 = v1 - 0x38;
    *(uint64_t*)v17 = v14;
    uint64_t v18;
    uint64_t v20;
    uint64_t v19 = tx2_internal_itemdata_Props(v13, /*?*/ v12, /*?*/ v14, &rbx=v18, &rcx=v20) /* arguments inferred */;
    uint64_t v21 = v1 - 0x18;
    *(uint64_t*)v21 = v19;
    uint64_t v22 = v1 - 0x50;
    *(uint64_t*)v22 = v18;
    uint64_t v23 = v1 - 0x48;
    *(uint64_t*)v23 = v20;
    uint64_t v24 = runtime_makemap_small(v19) /* arguments inferred */;
    uint64_t v25 = v1 - 0x20;
    *(uint64_t*)v25 = v24;
    uint64_t *v26 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v24, &g_cd08cc, 2) /* arguments inferred */;
    *v26 = (uint64_t)&g_c40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v26) /* arguments inferred */;
    } else {
        v26[1] = (uint64_t)&g_1401908;
    }
    uint32_t v27 = g_19d79f8;
    if (v27 == 0) sync___Once__doSlow(&g_19d79f8, &g_dc0b88, v27) /* arguments inferred */;
    uint64_t v28 = runtime_convT64(g_19d7628) /* arguments inferred */;
    uint64_t v29 = v1 - 0x28;
    *(uint64_t*)v29 = v28;
    uint64_t *v30 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v25, &g_cd6a72, 0xa) /* arguments inferred */;
    *v30 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v30) /* arguments inferred */;
    } else {
        v30[1] = *(uint64_t*)v29;
    }
    if (g_19d79f8 == 0) sync___Once__doSlow(&g_19d79f8, &g_dc0b88) /* arguments inferred */;
    *(uint64_t*)v29 = runtime_convT64(g_19d7630) /* arguments inferred */;
    uint64_t *v31 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v25, &g_cd59b7, 9) /* arguments inferred */;
    *v31 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v31) /* arguments inferred */;
    } else {
        v31[1] = *(uint64_t*)v29;
    }
    if (g_19d7a38 == 0) sync___Once__doSlow(&g_19d7a38, &g_dc0bb8) /* arguments inferred */;
    v32 = (g_197e328 == 0) ? 0 : *(uint64_t*)(g_197e328);
    *(uint64_t*)v29 = runtime_convT64(v32) /* arguments inferred */;
    uint64_t *v33 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v25, &g_cd7fbd, 0xb) /* arguments inferred */;
    *v33 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v33) /* arguments inferred */;
    } else {
        v33[1] = *(uint64_t*)v29;
    }
    if (g_19d7a28 == 0) sync___Once__doSlow(&g_19d7a28, &g_dc0bc8) /* arguments inferred */;
    v34 = (g_197e308 == 0) ? 0 : *(uint64_t*)(g_197e308);
    *(uint64_t*)v29 = runtime_convT64(v34) /* arguments inferred */;
    uint64_t *v35 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v25, &g_cd5861, 9) /* arguments inferred */;
    *v35 = (uint64_t)&g_c42360;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierDX(v35) /* arguments inferred */;
    } else {
        v35[1] = *(uint64_t*)v29;
    }
    *(uint64_t*)v29 = runtime_convTslice(*(uint64_t*)v15, *(uint64_t*)v16, *(uint64_t*)v17) /* arguments inferred */;
    uint64_t *v36 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v25, &g_cd1e0f, 5) /* arguments inferred */;
    *v36 = (uint64_t)&g_c3ed40;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierSI(v36) /* arguments inferred */;
    } else {
        v36[1] = *(uint64_t*)v29;
    }
    *(uint64_t*)v29 = runtime_convTslice(*(uint64_t*)v21, *(uint64_t*)v22, *(uint64_t*)v23) /* arguments inferred */;
    uint64_t *v37 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v25, &g_cd16ba, 4) /* arguments inferred */;
    *v37 = (uint64_t)&g_c3ed40;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierR8(v37) /* arguments inferred */;
    } else {
        v37[1] = *(uint64_t*)v29;
    }
    uint64_t v38 = *(uint64_t*)(*(uint64_t*)v11);
    return ((uint64_t (*)())v38)(*(uint64_t*)v9, *(uint64_t*)v8, 0xc8, &g_c5a920, *(uint64_t*)v25, v38) /* arguments inferred */;
}
