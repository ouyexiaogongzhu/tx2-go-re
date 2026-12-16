// assumes: go_internal_amd64 at 10 calls with inferred arguments
uint64_t main_mFinishAct(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint8_t g_bf644f;
    extern uint32_t g_bf65c8, g_bf69a0;
    extern uint64_t g_b9ffc8, g_b9ffc0, g_b9f198;
    uint64_t v17, v20;
    flags_t v23;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdi;
    uint64_t v5 = rcx;
    uint64_t v6 = rax;
    uint64_t v7 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_62f337 + 8);
        v7 = *(uint64_t*)(unknown_rsp_62f337 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_62f337 + 0x18);
        v4 = *(uint64_t*)(unknown_rsp_62f337 + 0x20);
        v1 = unknown_rsp_62f337;
        v2 = unknown_r14_62f337;
        v3 = unknown_rbp_62f337;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0x20;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0x18;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 8;
    *(uint64_t*)v10 = v6;
    uint32_t v11 = g_bf65c8;
    bool v12 = v11 == 0;
    uint64_t v13 = v12 ? 0 : (uint64_t)v11;
    g_bf65c8 = v12 ? 1 : v11;
    if (!v12) {
        uint64_t v14 = v1 + 0x10;
        *(uint64_t*)v14 = v7;
        *(uint64_t*)v8 = v4;
        v13 = sync___Mutex__lockSlow(&g_bf65c8, v7, v5, v4, 0xbf65c8, v12) /* arguments inferred */;
        v5 = *(uint64_t*)v9;
        v7 = *(uint64_t*)v14;
        v4 = *(uint64_t*)v8;
    }
    if (v5 != 0) {
        uint64_t v16;
        uint64_t v15 = ((uint64_t (*)())*(uint64_t*)(v5 + 0x18))(v4, v7, v5, v4, 0xbf65c8, &rbx=v16) /* arguments inferred */;
        g_b9ffc8 = v16;
        if (g_bf69a0 != 0) {
            runtime_gcWriteBarrier(v15) /* arguments inferred */;
        } else {
            g_b9ffc0 = v15;
        }
        g_bf644f = 0;
        v5 = *(uint64_t*)v9;
        v17 = 0xbf65c8;
    } else {
        uint64_t v18 = *(uint64_t*)(v7 + 8);
        uint64_t v19 = *(uint64_t*)(v7 + 0x10);
        v20 = *(uint8_t*)v7;
        g_b9ffc8 = v19;
        if (g_bf69a0 != 0) {
            runtime_gcWriteBarrierR8(v13, v7, v5, &g_b9ffc0, 0xbf65c8, v18, v19, v20, &rcx=v5, &rsi=v17, &r10=v20) /* arguments inferred */;
        } else {
            g_b9ffc0 = v18;
            v17 = 0xbf65c8;
        }
        g_bf644f = v20;
    }
    uint32_t v21 = *(uint32_t*)v17;
    *(uint32_t*)v17 = v21 - 1;
    uint32_t v22 = v21 - 1;
    if (v22 != 0) {
        sync___Mutex__unlockSlow(&g_bf65c8, v22) /* arguments inferred */;
        v23 = __flags_x86_logic_and64(*(uint64_t*)v9, *(uint64_t*)v9);
    } else {
        v23 = __flags_x86_logic_and64(v5, v5);
    }
    if (__x86_cond_e(v23)) {
        uint64_t *v24 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
        *v24 = *(uint64_t*)v10;
        v24[1] = 0x800d;
        *(uint128_t*)(v24 + 2 /* 0x10 bytes */) = unknown_xmm15_62f2e5;
        return syscall___LazyProc__Call(g_b9f198, v24, 4, 4) /* arguments inferred */;
    }
    uint64_t *v25 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    *v25 = *(uint64_t*)v10;
    v25[1] = 0x800e;
    *(uint128_t*)(v25 + 2 /* 0x10 bytes */) = unknown_xmm15_62f2a0;
    return syscall___LazyProc__Call(g_b9f198, v25, 4, 4) /* arguments inferred */;
}
