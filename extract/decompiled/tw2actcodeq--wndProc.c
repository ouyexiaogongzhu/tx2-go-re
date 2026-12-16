struct s_6265c0_1 {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 14 calls with inferred arguments
uint64_t main_wndProc(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    extern uint64_t g_b9f1a0, g_bf6560, g_bf6548, g_b9f0f0;
    struct s_6265c0_1 *v14;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rdi;
    uint64_t v6 = rax;
    uint64_t v7 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint32_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_6267a5 + 8);
        v4 = *(uint32_t*)(unknown_rsp_6267a5 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_6267a5 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_6267a5 + 0x20);
        v1 = unknown_rsp_6267a5;
        v2 = unknown_r14_6267a5;
        v3 = unknown_rbp_6267a5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint32_t v8 = v4;
    uint64_t v9 = v1 + 0x10;
    *(uint32_t*)v9 = v8;
    uint64_t v10 = v1 + 0x20;
    *(uint64_t*)v10 = v5;
    uint64_t v11 = v1 + 8;
    *(uint64_t*)v11 = v6;
    uint64_t v12 = v1 + 0x18;
    *(uint64_t*)v12 = v7;
    if (v8 <= 5) {
        if (v8 == 1) {
            main_buildControls(v6, v4, v7, v5) /* arguments inferred */;
            main_layout(*(uint64_t*)v11) /* arguments inferred */;
            if (g_bf6560 != 0) main_setText(g_bf6560, &g_6a962a, 0x3d) /* arguments inferred */;
            return 0;
        }
        if (v8 == 2) {
            uint64_t v13 = runtime_newobject(&g_64ee40, v4, v7, v5) /* arguments inferred */;
            syscall___LazyProc__Call(g_b9f1a0, v13, 1, 1) /* arguments inferred */;
            return 0;
        }
        if (v8 != 5) {
            v14 = (struct s_6265c0_1 *)runtime_newobject(&g_64faa0, v4, v7, v5) /* arguments inferred */;
            v14->field_0 = *(uint64_t*)v11;
            v14->field_8 = *(uint32_t*)v9;
            v14->field_10 = *(uint64_t*)v12;
            v14->field_18 = *(uint64_t*)v10;
            return syscall___LazyProc__Call(g_b9f0f0, v14, 4, 4) /* arguments inferred */;
        }
        main_layout(v6, v4, v7, v5) /* arguments inferred */;
        return 0;
    }
    if (v8 > 0x111) {
        if (v8 == 0x8001) {
            main_applyResult(v6, v4, v7, v5) /* arguments inferred */;
            return 0;
        }
        if (v8 != 0x8002) {
            v14 = (struct s_6265c0_1 *)runtime_newobject(&g_64faa0, v4, v7, v5) /* arguments inferred */;
            v14->field_0 = *(uint64_t*)v11;
            v14->field_8 = *(uint32_t*)v9;
            v14->field_10 = *(uint64_t*)v12;
            v14->field_18 = *(uint64_t*)v10;
            return syscall___LazyProc__Call(g_b9f0f0, v14, 4, 4) /* arguments inferred */;
        }
        main_applyError(v6, v4, v7, v5) /* arguments inferred */;
        return 0;
    }
    if (v8 == 0x4e) {
        if (v5 == 0) return 0;
        uint64_t v15 = *(uint64_t*)v5;
        if (g_bf6548 != v15 || *(uint32_t*)(v5 + 0x10) != 0xfffffffe) return 0;
        main_copySelected(v6, v4, v15, v5) /* arguments inferred */;
        return 0;
    }
    if (v8 != 0x111) {
        v14 = (struct s_6265c0_1 *)runtime_newobject(&g_64faa0, v4, v7, v5) /* arguments inferred */;
        v14->field_0 = *(uint64_t*)v11;
        v14->field_8 = *(uint32_t*)v9;
        v14->field_10 = *(uint64_t*)v12;
        v14->field_18 = *(uint64_t*)v10;
        return syscall___LazyProc__Call(g_b9f0f0, v14, 4, 4) /* arguments inferred */;
    }
    uint64_t v16 = (uint16_t)v7;
    if (v16 != 0x3eb) {
        if (v16 != 0x3f0) return 0;
        main_openManage(v6, v4, v7, v5) /* arguments inferred */;
        return 0;
    }
    uint64_t v17 = v7 >> 0x10;
    if ((uint16_t)v17 != 0) return 0;
    main_startFetch(v6, v4, v17, v5) /* arguments inferred */;
    return 0;
}
