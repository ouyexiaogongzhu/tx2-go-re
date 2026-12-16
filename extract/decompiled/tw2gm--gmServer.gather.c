// assumes: go_internal_amd64 at 13 calls with inferred arguments
uint64_t main___gmServer__gather(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    extern uint32_t g_e0ff30;
    uint64_t *v24;
    uint64_t *v28;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_8b566b + 8);
        v4 = *(uint64_t*)(unknown_rsp_8b566b + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_8b566b + 0x18);
        v1 = unknown_rsp_8b566b;
        v2 = unknown_r14_8b566b;
        v3 = unknown_rbp_8b566b;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v7 = v1 + 0x10;
    *(uint64_t*)v7 = v4;
    uint64_t v8 = v1 + 0x18;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v6;
    uint64_t v10 = *(uint64_t*)(v6 + 0x18);
    uint64_t v11 = v1 - 0x38;
    *(uint64_t*)v11 = v10;
    uint64_t v12;
    uint64_t v13;
    uint64_t v14 = runtime_makeslice(&g_8fd7e0, v10, v10, &rbx=v12, &rcx=v13) /* arguments inferred */;
    uint64_t v15 = v1 - 0x18;
    *(uint64_t*)v15 = v14;
    uint64_t v16 = runtime_newobject(&g_91f980, /*?*/ v12, /*?*/ v13) /* arguments inferred */;
    uint64_t v17 = v1 - 0x10;
    *(uint64_t*)v17 = v16;
    uint64_t v18 = *(uint64_t*)(*(uint64_t*)v9 + 0x18);
    uint64_t v19 = v1 - 0x28;
    *(uint64_t*)v19 = v18;
    uint64_t v20 = 0;
    while ((int64_t)v20 < (int64_t)v18) {
        uint64_t v21 = v1 - 0x30;
        *(uint64_t*)v21 = v20;
        uint64_t v22;
        uint64_t v23;
        sync___WaitGroup__Add(v16, 1, v20, &rbx=v22, &rcx=v23) /* arguments inferred */;
        v24 = (uint64_t *)runtime_newobject(&g_92cfa0, /*?*/ v22, /*?*/ v23) /* arguments inferred */;
        *v24 = (uint64_t)main___gmServer__gather_func1 /* 0x8b5700 */;
        if (g_e0ff30 != 0) {
            uint64_t v25 = runtime_gcWriteBarrierDX(v24) /* arguments inferred */;
            v24 = (uint64_t *)runtime_gcWriteBarrierBX(v25, *(uint64_t*)v9) /* arguments inferred */;
        } else {
            v24[1] = *(uint64_t*)v17;
            v24[2] = *(uint64_t*)v9;
        }
        v24[4] = *(uint64_t*)v8;
        if (g_e0ff30 != 0) {
            v24 = (uint64_t *)runtime_gcWriteBarrierR8(v24) /* arguments inferred */;
        } else {
            v24[3] = *(uint64_t*)v7;
        }
        uint64_t v26 = v1 - 0x20;
        *(uint64_t*)v26 = (uint64_t)v24;
        uint64_t v27 = *(uint64_t*)v11;
        v24[6] = v27;
        v24[7] = v27;
        if (g_e0ff30 != 0) {
            runtime_gcWriteBarrierR8(v24) /* arguments inferred */;
        } else {
            v24[5] = *(uint64_t*)v15;
        }
        v28 = (uint64_t *)runtime_newobject(&g_919920) /* arguments inferred */;
        *v28 = (uint64_t)main___gmServer__gather_func2 /* 0x8b56a0 */;
        if (g_e0ff30 != 0) {
            v28 = (uint64_t *)runtime_gcWriteBarrierDX(v28) /* arguments inferred */;
        } else {
            v28[1] = *(uint64_t*)v26;
        }
        v28[2] = *(uint64_t*)v21;
        runtime_newproc(v28) /* arguments inferred */;
        v20 = *(uint64_t*)v21 + 1;
        v16 = *(uint64_t*)v17;
        v18 = *(uint64_t*)v19;
    }
    sync___WaitGroup__Wait(v16) /* arguments inferred */;
    return *(uint64_t*)v15;
}
