// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main___gmServer__mux_func8(uint64_t *rax) {
    extern uint32_t g_e0ff30;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t *v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t **)(unknown_rsp_8b81d3 + 8);
        v1 = unknown_rsp_8b81d3;
        v2 = unknown_r14_8b81d3;
        v3 = unknown_rbp_8b81d3;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v4[9];
    uint64_t v6 = v1 - 0x18;
    *(uint64_t*)v6 = v5;
    uint64_t v9;
    uint64_t v8;
    uint64_t v7 = runtime_convI2I(&g_905540, v4[8], v5, &rbx=v9, &rcx=v8) /* arguments inferred */;
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = v7;
    uint64_t *v11 = (uint64_t *)runtime_newobject(&g_9141c0, /*?*/ v9, /*?*/ v8) /* arguments inferred */;
    *v11 = *(uint64_t*)v10;
    if (g_e0ff30 != 0) {
        v11 = (uint64_t *)runtime_gcWriteBarrierCX(v11) /* arguments inferred */;
    } else {
        v11[1] = *(uint64_t*)v6;
    }
    v11[2] = 0x10000;
    uint64_t v13;
    uint64_t v12 = io_ReadAll(&g_aabd20, v11, &rdi=v13) /* arguments inferred */;
    if (v13 == 0) return v12;
    return 0;
}
