// assumes: go_internal_amd64 at 11 calls with inferred arguments
uint64_t main_startFetch_func1() {
    extern uint32_t g_bf6518, g_bf69a0;
    extern uint64_t g_b9f0b0, g_b9ffb8, g_b9ffb0, g_b9f198;
    uint64_t v13, v14, v20;
    flags_t v22;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_627834;
        v2 = unknown_r14_627834;
        v3 = unknown_rbp_627834;
        v4 = unknown_rdx_627834;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = *(uint64_t*)(v4 + 0x28);
    uint64_t v6 = v1 - 0x28;
    *(uint64_t*)v6 = v5;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v7 = main_fetch(*(uint64_t*)(v4 + 8), *(uint64_t*)(v4 + 0x10), *(uint64_t*)(v4 + 0x18), *(uint64_t*)(v4 + 0x20), v5, &rbx=v8, &rcx=v9, &rdi=v10) /* arguments inferred */;
    uint64_t v11 = v1 - 0x18;
    *(uint64_t*)v11 = v7;
    uint64_t v12 = v1 - 0x20;
    *(uint64_t*)v12 = v8;
    if (v8 != 0) {
        v13 = ((uint64_t (*)())*(uint64_t*)(v8 + 0x18))(/*?*/ v9, /*?*/ v8, /*?*/ v9, /*?*/ v10, &rbx=v14) /* arguments inferred */;
        v7 = *(uint64_t*)v11;
        v8 = *(uint64_t*)v12;
    } else {
        v14 = 0;
        v13 = 0;
    }
    uint32_t v15 = g_bf6518;
    bool v16 = v15 == 0;
    uint64_t v17 = v16 ? 0 : (uint64_t)v15;
    g_bf6518 = v16 ? 1 : v15;
    if (!v16) {
        uint64_t v18 = v1 - 0x10;
        *(uint64_t*)v18 = v13;
        uint64_t v19 = v1 - 0x30;
        *(uint64_t*)v19 = v14;
        v17 = sync___Mutex__lockSlow(&g_bf6518) /* arguments inferred */;
        v13 = *(uint64_t*)v18;
        v14 = *(uint64_t*)v19;
        v8 = *(uint64_t*)v12;
        v7 = *(uint64_t*)v11;
    }
    if (g_bf69a0 != 0) {
        v17 = runtime_gcWriteBarrierSI(v17, &rbx=v8, &rcx=v13, &r8=v20) /* arguments inferred */;
        v14 = unknown_rdx_62774f;
    } else {
        g_b9f0b0 = v7;
        v20 = 0xbf6518;
    }
    g_b9ffb8 = v14;
    if (g_bf69a0 != 0) {
        runtime_gcWriteBarrierCX(v17, &rbx=v8, &r8=v20) /* arguments inferred */;
    } else {
        g_b9ffb0 = v13;
    }
    uint32_t v21 = *(uint32_t*)v20;
    *(uint32_t*)v20 = v21 - 1;
    if (v21 != 1) {
        sync___Mutex__unlockSlow(&g_bf6518, v21 - 1, v21 - 1) /* arguments inferred */;
        v22 = __flags_x86_logic_and64(*(uint64_t*)v12, *(uint64_t*)v12);
    } else {
        v22 = __flags_x86_logic_and64(v8, v8);
    }
    if (__x86_cond_e(v22)) {
        uint64_t *v23 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
        *v23 = *(uint64_t*)v6;
        v23[1] = 0x8001;
        *(uint128_t*)(v23 + 2 /* 0x10 bytes */) = unknown_xmm15_6277f6;
        return syscall___LazyProc__Call(g_b9f198, v23, 4, 4) /* arguments inferred */;
    }
    uint64_t *v24 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    *v24 = *(uint64_t*)v6;
    v24[1] = 0x8002;
    *(uint128_t*)(v24 + 2 /* 0x10 bytes */) = unknown_xmm15_6277ae;
    return syscall___LazyProc__Call(g_b9f198, v24, 4, 4) /* arguments inferred */;
}
