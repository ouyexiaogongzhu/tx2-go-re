// assumes: go_internal_amd64 at 10 calls with inferred arguments
uint64_t main_mStartFetchChars_func1() {
    extern uint32_t g_bf65c8, g_bf69a0;
    extern uint64_t g_ba0a08, g_ba0a10, g_ba0a00, g_b9ffc8, g_b9ffc0, g_b9f198;
    uint64_t v19;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_62ca68;
        v2 = unknown_r14_62ca68;
        v3 = unknown_rbp_62ca68;
        v4 = unknown_rdx_62ca68;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = *(uint64_t*)(v4 + 0x28);
    uint64_t v6 = v1 - 0x20;
    *(uint64_t*)v6 = v5;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
    uint64_t v7;
    uint64_t v8 = main_fetchChars(*(uint64_t*)(v4 + 8), *(uint64_t*)(v4 + 0x10), *(uint64_t*)(v4 + 0x18), *(uint64_t*)(v4 + 0x20), v5, &rbx=v9, &rcx=v10, &rdi=v11, &rsi=v7) /* arguments inferred */;
    uint64_t v12 = v1 - 0x28;
    *(uint64_t*)v12 = v7;
    uint32_t v13 = g_bf65c8;
    bool v14 = v13 == 0;
    g_bf65c8 = v14 ? 1 : v13;
    if (!v14) {
        uint64_t v15 = v1 - 0x10;
        *(uint64_t*)v15 = v8;
        uint64_t v16 = v1 - 0x30;
        *(uint64_t*)v16 = v10;
        uint64_t v17 = v1 - 0x38;
        *(uint64_t*)v17 = v9;
        uint64_t v18 = v1 - 0x18;
        *(uint64_t*)v18 = v11;
        sync___Mutex__lockSlow(&g_bf65c8) /* arguments inferred */;
        v10 = *(uint64_t*)v16;
        v8 = *(uint64_t*)v15;
        v9 = *(uint64_t*)v17;
        v7 = *(uint64_t*)v12;
        v11 = *(uint64_t*)v18;
    }
    g_ba0a08 = v9;
    g_ba0a10 = v10;
    if (g_bf69a0 != 0) {
        v11 = runtime_gcWriteBarrierDX(/* unknown arguments */&rsi=v7, &r8=v19);
    } else {
        g_ba0a00 = v8;
        v19 = 0xbf65c8;
    }
    g_b9ffc8 = v7;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrier(/* unknown arguments */);
    } else {
        g_b9ffc0 = v11;
    }
    uint32_t v20 = *(uint32_t*)v19;
    *(uint32_t*)v19 = v20 - 1;
    uint32_t v21 = v20 - 1;
    if (v21 != 0) {
        sync___Mutex__unlockSlow(&g_bf65c8, v21, v20) /* arguments inferred */;
        v7 = *(uint64_t*)v12;
    }
    if (v7 == 0) {
        uint64_t *v22 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
        *v22 = *(uint64_t*)v6;
        v22[1] = 0x800b;
        *(uint128_t*)(v22 + 2 /* 0x10 bytes */) = unknown_xmm15_62ca2a;
        return syscall___LazyProc__Call(g_b9f198, v22, 4, 4) /* arguments inferred */;
    }
    uint64_t *v23 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    *v23 = *(uint64_t*)v6;
    v23[1] = 0x800c;
    *(uint128_t*)(v23 + 2 /* 0x10 bytes */) = unknown_xmm15_62c9e5;
    return syscall___LazyProc__Call(g_b9f198, v23, 4, 4) /* arguments inferred */;
}
