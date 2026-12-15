// assumes: go_internal_amd64 at 9 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func5(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_19d7cc0;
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
        v5 = *(uint64_t*)(unknown_rsp_a101c5 + 8);
        v4 = *(uint64_t*)(unknown_rsp_a101c5 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_a101c5 + 0x18);
        v1 = unknown_rsp_a101c5;
        v2 = unknown_r14_a101c5;
        v3 = unknown_rbp_a101c5;
        v6 = unknown_rdx_a101c5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = *(uint64_t*)(v6 + 0x10);
    uint64_t v11 = v1 - 0x20;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = v1 - 0x28;
    *(uint64_t*)v12 = *(uint64_t*)(v6 + 8);
    uint64_t v13 = runtime_makemap_small(v5, v4, v10) /* arguments inferred */;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = v13;
    uint64_t *v15 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, v13, &g_cd08cc, 2) /* arguments inferred */;
    *v15 = (uint64_t)&g_c40d60;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierCX(v15) /* arguments inferred */;
    } else {
        v15[1] = (uint64_t)&g_1401908;
    }
    uint64_t v16 = tx2_internal_server___Server__gmOnlineChars(*(uint64_t*)v11) /* arguments inferred */;
    uint64_t v17 = runtime_convTslice(v16) /* arguments inferred */;
    uint64_t v18 = v1 - 0x18;
    *(uint64_t*)v18 = v17;
    uint64_t *v19 = (uint64_t *)runtime_mapassign_faststr(&g_c5a920, *(uint64_t*)v14, &g_cd1d8d, 5) /* arguments inferred */;
    *v19 = (uint64_t)&g_c3f680;
    if (g_19d7cc0 != 0) {
        runtime_gcWriteBarrierR8(v19) /* arguments inferred */;
    } else {
        v19[1] = *(uint64_t*)v18;
    }
    uint64_t v20 = *(uint64_t*)(*(uint64_t*)v12);
    return ((uint64_t (*)())v20)(*(uint64_t*)v9, *(uint64_t*)v8, 0xc8, &g_c5a920, *(uint64_t*)v14, v20) /* arguments inferred */;
}
