// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_buildMux_func1(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_de8f20;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c3d60 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c3d60 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8c3d60 + 0x18);
        v1 = unknown_rsp_8c3d60;
        v2 = unknown_r14_8c3d60;
        v3 = unknown_rbp_8c3d60;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = runtime_makemap_small(v4, v5, v6) /* arguments inferred */;
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = v9;
    uint64_t *v11 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, v9, &g_9491a7, 2) /* arguments inferred */;
    *v11 = (uint64_t)&g_8e7280;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v11) /* arguments inferred */;
    } else {
        v11[1] = (uint64_t)&g_d53d60;
    }
    uint64_t *v12 = (uint64_t *)runtime_mapassign_faststr(&g_8fa040, *(uint64_t*)v10, &g_949572, 3) /* arguments inferred */;
    *v12 = (uint64_t)&g_8e9340;
    if (g_de8f20 != 0) {
        runtime_gcWriteBarrierDX(v12) /* arguments inferred */;
    } else {
        v12[1] = (uint64_t)&g_a7d0b0;
    }
    return main_writeQueryJSON(*(uint64_t*)v7, *(uint64_t*)v8, 0x194, &g_8fa040, *(uint64_t*)v10) /* arguments inferred */;
}
