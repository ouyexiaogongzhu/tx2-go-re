// assumes: go_internal_amd64 at 16 calls with inferred arguments
uint64_t main_mStartGive_func1() {
    extern uint32_t g_bf69a0;
    extern uint64_t g_bf6608;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_62e874;
        v2 = unknown_r14_62e874;
        v3 = unknown_rbp_62e874;
        v4 = unknown_rdx_62e874;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = *(uint64_t*)(v4 + 0x40);
    uint64_t v6 = v1 - 0x40;
    *(uint64_t*)v6 = v5;
    uint64_t v7 = *(uint64_t*)(v4 + 8);
    uint64_t v8 = v1 - 0x20;
    *(uint64_t*)v8 = v7;
    uint64_t v9 = *(uint64_t*)(v4 + 0x10);
    uint64_t v10 = v1 - 0x38;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = *(uint64_t*)(v4 + 0x18);
    uint64_t v12 = v1 - 0x30;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = *(uint64_t*)(v4 + 0x20);
    uint64_t v14 = v1 - 0x58;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = *(uint64_t*)(v4 + 0x28);
    uint64_t v16 = v1 - 0x28;
    *(uint64_t*)v16 = v15;
    uint64_t v17 = *(uint64_t*)(v4 + 0x30);
    uint64_t v18 = v1 - 0x50;
    *(uint64_t*)v18 = v17;
    uint64_t v19 = v1 - 0x48;
    *(uint64_t*)v19 = *(uint64_t*)(v4 + 0x38);
    uint64_t v20 = runtime_makemap_small(v5, v9, v7, v13, v11, v15, v17) /* arguments inferred */;
    uint64_t v21 = v1 - 0x10;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = runtime_convTstring(*(uint64_t*)v12, *(uint64_t*)v14) /* arguments inferred */;
    uint64_t v23 = v1 - 0x18;
    *(uint64_t*)v23 = v22;
    uint64_t *v24 = (uint64_t *)runtime_mapassign_faststr(&g_659de0, *(uint64_t*)v21, &g_697b18, 8) /* arguments inferred */;
    *v24 = (uint64_t)&g_64d980;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrierDX(v24) /* arguments inferred */;
    } else {
        v24[1] = *(uint64_t*)v23;
    }
    *(uint64_t*)v23 = runtime_convTstring(*(uint64_t*)v16, *(uint64_t*)v18) /* arguments inferred */;
    uint64_t *v25 = (uint64_t *)runtime_mapassign_faststr(&g_659de0, *(uint64_t*)v21, &g_696dc1, 4) /* arguments inferred */;
    *v25 = (uint64_t)&g_64d980;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrierCX(v25) /* arguments inferred */;
    } else {
        v25[1] = *(uint64_t*)v23;
    }
    *(uint64_t*)v23 = runtime_convT64(g_bf6608) /* arguments inferred */;
    uint64_t *v26 = (uint64_t *)runtime_mapassign_faststr(&g_659de0, *(uint64_t*)v21, &g_6972a4, 6) /* arguments inferred */;
    *v26 = (uint64_t)&g_64d180;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
    } else {
        v26[1] = *(uint64_t*)v23;
    }
    *(uint64_t*)v23 = runtime_convT64(*(uint64_t*)v19) /* arguments inferred */;
    uint64_t *v27 = (uint64_t *)runtime_mapassign_faststr(&g_659de0, *(uint64_t*)v21, &g_696f91, 5) /* arguments inferred */;
    *v27 = (uint64_t)&g_64d180;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrierDX(v27) /* arguments inferred */;
    } else {
        v27[1] = *(uint64_t*)v23;
    }
    uint64_t v28 = main_postJSON(*(uint64_t*)v8, *(uint64_t*)v10, &g_696eb5, 5, *(uint64_t*)v21) /* arguments inferred */;
    return main_mFinishAct(*(uint64_t*)v6, v28) /* arguments inferred */;
}
