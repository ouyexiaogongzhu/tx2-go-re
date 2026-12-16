// assumes: go_internal_amd64 at 19 calls with inferred arguments
uint64_t main_buildMux(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_de8f20;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_8c3fc3 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8c3fc3 + 0x10);
        v1 = unknown_rsp_8c3fc3;
        v2 = unknown_r14_8c3fc3;
        v3 = unknown_rbp_8c3fc3;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 0x10;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = v1 + 8;
    *(uint64_t*)v7 = v5;
    uint64_t v8;
    uint64_t v9 = runtime_newobject(&g_9260c0, v4, &rbx=v8) /* arguments inferred */;
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = runtime_newobject(&g_909880, /*?*/ v8) /* arguments inferred */;
    *(uint64_t*)v11 = (uint64_t)main___queryServer__handle_fm /* 0x8c5820 */;
    if (g_de8f20 != 0) {
        v11 = runtime_gcWriteBarrierDX(v11) /* arguments inferred */;
    } else {
        *(uint64_t*)(v11 + 8) = *(uint64_t*)v7;
    }
    if (v11 == 0) {
        runtime_gopanic(&g_8e9340, &g_a7d0c0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v12;
    uint64_t v13;
    uint64_t v14;
    uint64_t v15;
    net_http___ServeMux__Handle(*(uint64_t*)v10, &g_94b5cc, 8, &g_a7ea40, v11, &rbx=v12, &rcx=v13, &rdi=v14, &rsi=v15) /* arguments inferred */;
    uint64_t v16 = runtime_newobject(&g_909800, /*?*/ v12, /*?*/ v13, /*?*/ v14, /*?*/ v15) /* arguments inferred */;
    *(uint64_t*)v16 = (uint64_t)main___adminAPI__handleChars_fm /* 0x8c58a0 */;
    if (g_de8f20 != 0) {
        v16 = runtime_gcWriteBarrierDX(v16) /* arguments inferred */;
    } else {
        *(uint64_t*)(v16 + 8) = *(uint64_t*)v6;
    }
    if (v16 == 0) {
        runtime_gopanic(&g_8e9340, &g_a7d0c0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v17;
    uint64_t v18;
    uint64_t v19;
    uint64_t v20;
    net_http___ServeMux__Handle(*(uint64_t*)v10, &g_94a3d5, 6, &g_a7ea40, v16, &rbx=v17, &rcx=v18, &rdi=v19, &rsi=v20) /* arguments inferred */;
    uint64_t v21 = runtime_newobject(&g_909800, /*?*/ v17, /*?*/ v18, /*?*/ v19, /*?*/ v20) /* arguments inferred */;
    *(uint64_t*)v21 = (uint64_t)main___adminAPI__handleChar_fm /* 0x8c5920 */;
    if (g_de8f20 != 0) {
        v21 = runtime_gcWriteBarrierDX(v21) /* arguments inferred */;
    } else {
        *(uint64_t*)(v21 + 8) = *(uint64_t*)v6;
    }
    if (v21 == 0) {
        runtime_gopanic(&g_8e9340, &g_a7d0c0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    uint64_t v22;
    uint64_t v23;
    uint64_t v24;
    uint64_t v25;
    net_http___ServeMux__Handle(*(uint64_t*)v10, &g_94ca06, 0xa, &g_a7ea40, v21, &rbx=v22, &rcx=v23, &rdi=v24, &rsi=v25) /* arguments inferred */;
    uint64_t v26 = runtime_newobject(&g_909800, /*?*/ v22, /*?*/ v23, /*?*/ v24, /*?*/ v25) /* arguments inferred */;
    *(uint64_t*)v26 = (uint64_t)main___adminAPI__handleGive_fm /* 0x8c59a0 */;
    if (g_de8f20 != 0) {
        v26 = runtime_gcWriteBarrierDX(v26) /* arguments inferred */;
    } else {
        *(uint64_t*)(v26 + 8) = *(uint64_t*)v6;
    }
    if (v26 == 0) {
        runtime_gopanic(&g_8e9340, &g_a7d0c0) /* arguments inferred */;
        __no_fallthrough(); /* inferred after call */
    }
    net_http___ServeMux__Handle(*(uint64_t*)v10, &g_949d44, 5, &g_a7ea40, v26) /* arguments inferred */;
    net_http___ServeMux__Handle(*(uint64_t*)v10, &g_94908f, 1, &g_a7ea40, &g_999580) /* arguments inferred */;
    return *(uint64_t*)v10;
}
