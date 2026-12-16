// assumes: go_internal_amd64 at 9 calls with inferred arguments
uint64_t main___gmServer__mux_func9(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint32_t g_e0ff30;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rdi;
    uint64_t v7 = rbx;
    uint64_t v8 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c65b5 + 8);
        v7 = *(uint64_t*)(unknown_rsp_8c65b5 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_8c65b5 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_8c65b5 + 0x20);
        v1 = unknown_rsp_8c65b5;
        v2 = unknown_r14_8c65b5;
        v3 = unknown_rbp_8c65b5;
        v8 = unknown_rdx_8c65b5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 0x20;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 0x10;
    *(uint64_t*)v12 = v7;
    uint64_t v13 = v1 - 0x20;
    *(uint64_t*)v13 = *(uint64_t*)(v8 + 8);
    uint64_t v14 = runtime_makemap_small(v4, v7, v5, v6) /* arguments inferred */;
    uint64_t v15 = v1 - 0x10;
    *(uint64_t*)v15 = v14;
    uint64_t *v16 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, v14, &g_94c153, 2) /* arguments inferred */;
    *v16 = (uint64_t)&g_8ea1c0;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierCX(v16) /* arguments inferred */;
    } else {
        v16[1] = (uint64_t)&g_d81120;
    }
    uint64_t v17 = ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v10 + 0x18))(*(uint64_t*)v11) /* arguments inferred */;
    uint64_t v18 = runtime_convTstring(v17) /* arguments inferred */;
    uint64_t v19 = v1 - 0x18;
    *(uint64_t*)v19 = v18;
    uint64_t *v20 = (uint64_t *)runtime_mapassign_faststr(&g_8fd7e0, *(uint64_t*)v15, &g_94c540, 3) /* arguments inferred */;
    *v20 = (uint64_t)&g_8ec380;
    if (g_e0ff30 != 0) {
        runtime_gcWriteBarrierDX(v20) /* arguments inferred */;
    } else {
        v20[1] = *(uint64_t*)v19;
    }
    return main___gmServer__writeJSON(*(uint64_t*)v13, *(uint64_t*)v9, *(uint64_t*)v12, 0x190, &g_8fd7e0, *(uint64_t*)v15) /* arguments inferred */;
}
