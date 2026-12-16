// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t main_mStartSetChar_func1() {
    extern uint32_t g_bf69a0;
    uint64_t v5;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (true) {
        v5 = v1 - 8;
        if (v5 > *(uint64_t*)(v2 + 0x10)) break;
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_62e215;
        v2 = unknown_r14_62e215;
        v3 = unknown_rbp_62e215;
        v4 = unknown_rdx_62e215;
    }
    *(uint64_t*)v5 = v3;
    uint64_t v6 = *(uint64_t*)(v4 + 0x40);
    uint64_t v7 = v1 - 0x20;
    *(uint64_t*)v7 = v6;
    uint64_t v8 = *(uint64_t*)(v4 + 0x48);
    uint64_t v9 = v1 - 0x50;
    *(uint64_t*)v9 = v8;
    uint64_t v10 = *(uint64_t*)(v4 + 0x38);
    uint64_t v11 = v1 - 0x30;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = *(uint64_t*)(v4 + 8);
    uint64_t v13 = v1 - 0x28;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = *(uint64_t*)(v4 + 0x10);
    uint64_t v15 = v1 - 0x48;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = *(uint64_t*)(v4 + 0x18);
    uint64_t v17 = v1 - 0x40;
    *(uint64_t*)v17 = v16;
    uint64_t v18 = *(uint64_t*)(v4 + 0x20);
    uint64_t v19 = v1 - 0x60;
    *(uint64_t*)v19 = v18;
    uint64_t v20 = *(uint64_t*)(v4 + 0x28);
    uint64_t v21 = v1 - 0x38;
    *(uint64_t*)v21 = v20;
    uint64_t v22 = v1 - 0x58;
    *(uint64_t*)v22 = *(uint64_t*)(v4 + 0x30);
    uint64_t v23 = runtime_makemap_small(v6, v10, v8, v14, v12, v16, v18, v20) /* arguments inferred */;
    uint64_t v24 = v1 - 0x10;
    *(uint64_t*)v24 = v23;
    uint64_t v25 = runtime_convTstring(*(uint64_t*)v17, *(uint64_t*)v19) /* arguments inferred */;
    uint64_t v26 = v1 - 0x18;
    *(uint64_t*)v26 = v25;
    uint64_t *v27 = (uint64_t *)runtime_mapassign_faststr(&g_659de0, *(uint64_t*)v24, &g_697b18, 8) /* arguments inferred */;
    *v27 = (uint64_t)&g_64d980;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrierDX(v27) /* arguments inferred */;
    } else {
        v27[1] = *(uint64_t*)v26;
    }
    *(uint64_t*)v26 = runtime_convTstring(*(uint64_t*)v21, *(uint64_t*)v22) /* arguments inferred */;
    uint64_t *v28 = (uint64_t *)runtime_mapassign_faststr(&g_659de0, *(uint64_t*)v24, &g_696dc1, 4) /* arguments inferred */;
    *v28 = (uint64_t)&g_64d980;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrierDX(v28) /* arguments inferred */;
    } else {
        v28[1] = *(uint64_t*)v26;
    }
    uint64_t *v29 = (uint64_t *)runtime_mapassign_faststr(&g_659de0, *(uint64_t*)v24, &g_696fe1, 5) /* arguments inferred */;
    *v29 = (uint64_t)&g_6460e0;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrierSI(v29) /* arguments inferred */;
    } else {
        v29[1] = *(uint64_t*)v11;
    }
    uint64_t *v30 = (uint64_t *)runtime_mapassign_faststr(&g_659de0, *(uint64_t*)v24, &g_696d61, 4) /* arguments inferred */;
    *v30 = (uint64_t)&g_6460e0;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrierDX(v30) /* arguments inferred */;
    } else {
        v30[1] = *(uint64_t*)v7;
    }
    uint64_t v31 = main_postJSON(*(uint64_t*)v13, *(uint64_t*)v15, &g_698135, 0xa, *(uint64_t*)v24) /* arguments inferred */;
    return main_mFinishAct(*(uint64_t*)v9, v31) /* arguments inferred */;
}
