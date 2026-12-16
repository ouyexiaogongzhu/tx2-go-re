// assumes: go_internal_amd64 at 17 calls with inferred arguments
uint64_t main_readAdminBody(uint64_t rax, uint64_t rbx, uint64_t *rcx) {
    extern uint32_t g_de8f20;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t *v6 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = (uint64_t)v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8bfb00 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8bfb00 + 0x10);
        v6 = *(uint64_t **)(unknown_rsp_8bfb00 + 0x18);
        v1 = unknown_rsp_8bfb00;
        v2 = unknown_r14_8bfb00;
        v3 = unknown_rbp_8bfb00;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = v1 - 0x28;
    *(uint64_t*)v9 = v6[9];
    uint64_t v10 = v6[8];
    uint64_t v12;
    uint64_t v13;
    uint64_t v11 = runtime_convI2I(&g_902940, v10, v10, &rbx=v12, &rcx=v13) /* arguments inferred */;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = v11;
    uint64_t *v15 = (uint64_t *)runtime_newobject(&g_910b20, /*?*/ v12, /*?*/ v13) /* arguments inferred */;
    *v15 = *(uint64_t*)v14;
    if (g_de8f20 != 0) {
        v15 = (uint64_t *)runtime_gcWriteBarrierCX(v15) /* arguments inferred */;
    } else {
        v15[1] = *(uint64_t*)v9;
    }
    v15[2] = 0x4001;
    uint64_t v17;
    uint64_t v18;
    uint64_t v16 = io_ReadAll(&g_a7e0e0, v15, &rbx=v17, &rdi=v18) /* arguments inferred */;
    if (v18 != 0) {
        uint64_t v19 = runtime_makemap_small(v16) /* arguments inferred */;
        uint64_t v20 = v1 - 0x20;
        *(uint64_t*)v20 = v19;
        uint64_t *v21 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v19, &g_9491a7, 2) /* arguments inferred */;
        *v21 = (uint64_t)&g_8e7280;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierDX(v21) /* arguments inferred */;
        } else {
            v21[1] = (uint64_t)&g_d53d60;
        }
        uint64_t *v22 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v20, &g_949572, 3) /* arguments inferred */;
        *v22 = (uint64_t)&g_8e9340;
        if (g_de8f20 != 0) {
            runtime_gcWriteBarrierDX(v22) /* arguments inferred */;
        } else {
            v22[1] = (uint64_t)&g_a7cf60;
        }
        main_writeQueryJSON(*(uint64_t*)v7, *(uint64_t*)v8, 0x190, &g_8fa040, *(uint64_t*)v20) /* arguments inferred */;
        return 0;
    }
    if ((int64_t)v17 <= 0x4000) return v16;
    uint64_t v23 = runtime_makemap_small(v16) /* arguments inferred */;
    uint64_t v24 = v1 - 0x18;
    *(uint64_t*)v24 = v23;
    uint64_t *v25 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v23, &g_9491a7, 2) /* arguments inferred */;
    *v25 = (uint64_t)&g_8e7280;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v25) /* arguments inferred */;
    } else {
        v25[1] = (uint64_t)&g_d53d60;
    }
    uint64_t *v26 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v24, &g_949572, 3) /* arguments inferred */;
    *v26 = (uint64_t)&g_8e9340;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
    } else {
        v26[1] = (uint64_t)&g_a7cf70;
    }
    main_writeQueryJSON(*(uint64_t*)v7, *(uint64_t*)v8, 0x19d, &g_8fa040, *(uint64_t*)v24) /* arguments inferred */;
    return 0;
}
