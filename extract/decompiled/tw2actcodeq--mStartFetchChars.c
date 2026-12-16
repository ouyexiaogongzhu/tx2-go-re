// assumes: go_internal_amd64 at 7 calls with inferred arguments; the return value is not shown: every call in the image (1 site) overwrites the result registers before reading them
void main_mStartFetchChars(uint64_t rax) {
    extern uint32_t g_bf69a0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_62c898 + 8);
        v1 = unknown_rsp_62c898;
        v2 = unknown_r14_62c898;
        v3 = unknown_rbp_62c898;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint64_t v10;
    uint64_t v8;
    uint64_t v9;
    uint8_t v7;
    uint64_t v6 = main_sharedTarget(v4, &rbx=v10, &rcx=v8, &rdi=v9, &rsi=v7) /* arguments inferred */;
    if (v7 == 0) return;
    uint64_t v11 = v1 - 0x18;
    *(uint64_t*)v11 = v8;
    uint64_t v12 = v1 - 0x28;
    *(uint64_t*)v12 = v9;
    uint64_t v13 = v1 - 0x10;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 - 0x20;
    *(uint64_t*)v14 = v10;
    uint64_t v16;
    uint8_t v15 = main_mTakeBusy(&g_69e23d, 0x18, &rbx=v16) /* arguments inferred */;
    if (v15 == 0) return;
    uint64_t *v17 = (uint64_t *)runtime_newobject(&g_677b60, /*?*/ v16) /* arguments inferred */;
    *v17 = (uint64_t)main_mStartFetchChars_func1 /* 0x62c8c0 */;
    v17[2] = *(uint64_t*)v14;
    if (g_bf69a0 != 0) {
        v17 = (uint64_t *)runtime_gcWriteBarrierCX(v17) /* arguments inferred */;
    } else {
        v17[1] = *(uint64_t*)v13;
    }
    v17[4] = *(uint64_t*)v12;
    if (g_bf69a0 != 0) {
        v17 = (uint64_t *)runtime_gcWriteBarrierCX(v17) /* arguments inferred */;
    } else {
        v17[3] = *(uint64_t*)v11;
    }
    v17[5] = *(uint64_t*)v5;
    runtime_newproc(v17) /* arguments inferred */;
}
