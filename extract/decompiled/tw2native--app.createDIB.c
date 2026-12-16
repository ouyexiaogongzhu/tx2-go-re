struct s_778440_1 {
    uint8_t pad_0[0x38];
    uint64_t field_38;
    uint64_t field_40;
};
struct s_778440_2 {
    uint64_t field_0;
    uint64_t field_8;
};
struct s_778440_3 {
    uint8_t pad_0[0x18];
    uint64_t field_18;
    uint64_t field_20;
};
// assumes: go_internal_amd64 at 15 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main___app__createDIB(uint64_t rax) {
    extern uint32_t g_193bc50;
    extern uint64_t g_18e3d90, g_18e3d88, g_18e3d50, g_18e3d58, g_18e3e88;
    uint64_t *v23;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7786a1 + 8);
        v1 = unknown_rsp_7786a1;
        v2 = unknown_r14_7786a1;
        v3 = unknown_rbp_7786a1;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    if (*(uint64_t*)(v4 + 0x20) != 0) {
        uint64_t v6 = runtime_newobject(&g_7c4960) /* arguments inferred */;
        *(uint64_t*)v6 = *(uint64_t*)(*(uint64_t*)v5 + 0x20);
        syscall___LazyProc__Call(g_18e3d90, v6, 1, 1) /* arguments inferred */;
        uint64_t v7 = runtime_newobject(&g_7c4960) /* arguments inferred */;
        *(uint64_t*)v7 = *(uint64_t*)(*(uint64_t*)v5 + 0x18);
        syscall___LazyProc__Call(g_18e3d88, v7, 1, 1) /* arguments inferred */;
    }
    uint64_t v8 = runtime_newobject(&g_7c4960) /* arguments inferred */;
    *(uint64_t*)v8 = *(uint64_t*)(*(uint64_t*)v5 + 0x10);
    uint64_t v9 = syscall___LazyProc__Call(g_18e3d50, v8, 1, 1) /* arguments inferred */;
    *(uint64_t*)(*(uint64_t*)v5 + 0x18) = v9;
    uint64_t v10 = runtime_newobject(&g_7ef060) /* arguments inferred */;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = v10;
    uint64_t v12 = v1 - 0x50;
    *(uint64_t*)v12 = 0x28;
    uint64_t v13 = v1 - 0x48;
    *(uint64_t*)v13 = 0x20000100000000;
    *(uint64_t*)(v1 - 0x40) = 0;
    uint64_t v14 = v1 - 0x38;
    *(uint128_t*)v14 = unknown_xmm15_77850d;
    struct s_778440_1 *v15 = (struct s_778440_1 *)*(uint64_t*)v5;
    *(uint32_t*)(v1 - 0x4c) = v15->field_38;
    *(uint32_t*)v13 = 0 - v15->field_40;
    *(uint64_t*)v10 = *(uint64_t*)v12;
    *(uint128_t*)(v10 + 8) = *(uint128_t*)v13;
    *(uint128_t*)(v10 + 0x18) = *(uint128_t*)v14;
    uint64_t v16 = runtime_newobject(&g_7c3640) /* arguments inferred */;
    uint64_t v17 = v1 - 0x18;
    *(uint64_t*)v17 = v16;
    uint64_t v18 = v1 - 0x20;
    *(uint64_t*)v18 = *(uint64_t*)v11;
    uint64_t v19 = v1 - 0x28;
    *(uint64_t*)v19 = v16;
    uint64_t *v20 = (uint64_t *)runtime_newobject(&g_7c6220) /* arguments inferred */;
    *v20 = *(uint64_t*)(*(uint64_t*)v5 + 0x18);
    v20[1] = *(uint64_t*)v18;
    v20[2] = 0;
    v20[3] = *(uint64_t*)v19;
    *(uint128_t*)(v20 + 4 /* 0x20 bytes */) = unknown_xmm15_778597;
    uint64_t v21 = syscall___LazyProc__Call(g_18e3d58, v20, 6, 6) /* arguments inferred */;
    uint64_t *v22 = *(uint64_t **)v5;
    v22[4] = v21;
    if (v21 == 0) {
        v23 = *(uint64_t **)v22;
        v23[9] = 0x18;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier((uint64_t)&g_80db39) /* arguments inferred */;
        } else {
            v23[8] = (uint64_t)&g_80db39;
        }
        return;
    }
    uint64_t v24 = *(uint64_t*)(*(uint64_t*)v17);
    if (v24 == 0) {
        v23 = *(uint64_t **)v22;
        v23[9] = 0x18;
        if (g_193bc50 != 0) {
            runtime_gcWriteBarrier((uint64_t)&g_80db39) /* arguments inferred */;
            return;
        }
        v23[8] = (uint64_t)&g_80db39;
        return;
    }
    if (g_193bc50 != 0) {
        runtime_gcWriteBarrierDX(v21) /* arguments inferred */;
    } else {
        v22[5] = v24;
    }
    struct s_778440_2 *v25 = (struct s_778440_2 *)runtime_newobject(&g_7c5260) /* arguments inferred */;
    struct s_778440_3 *v26 = (struct s_778440_3 *)*(uint64_t*)v5;
    v25->field_0 = v26->field_18;
    v25->field_8 = v26->field_20;
    syscall___LazyProc__Call(g_18e3e88, v25, 2, 2) /* arguments inferred */;
}
