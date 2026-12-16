struct s_77ef40_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main_main_func2(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rdx;
    uint64_t v6 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_77f063 + 8);
        v6 = *(uint64_t*)(unknown_rsp_77f063 + 0x10);
        v1 = unknown_rsp_77f063;
        v2 = unknown_r14_77f063;
        v3 = unknown_rbp_77f063;
        v5 = unknown_rdx_77f063;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v7 = *(uint64_t*)(v5 + 0x20);
    uint64_t v8 = *(uint64_t*)(v5 + 0x10);
    uint64_t v9 = *(uint64_t*)(v5 + 0x18);
    uint64_t v10 = *(uint64_t*)(v5 + 0x28);
    uint32_t *v11 = *(uint32_t **)(v5 + 8);
    uint32_t v12 = *v11;
    bool v13 = v12 == 0;
    *v11 = v13 ? 1 : v12;
    if (v12 != 0) return v13 ? 0 : (uint64_t)v12;
    uint64_t v14 = v1 - 0x30;
    *(uint64_t*)v14 = v8;
    uint64_t v15 = v1 - 0x38;
    *(uint64_t*)v15 = v9;
    uint64_t v16 = v1 - 0x20;
    *(uint64_t*)v16 = v7;
    uint64_t v17 = v1 - 0x28;
    *(uint64_t*)v17 = v10;
    uint64_t v18 = runtime_concatstring2(v1 - 0x58, &g_7d95e6, 0x15, v4, v6, v7, v8, v9, v10) /* arguments inferred */;
    uint64_t v19;
    tx2_internal_logg___Logger__Info(*(uint64_t*)v14, v18, &rbx=v19) /* arguments inferred */;
    tx2_internal_remotedb___Server__Close(*(uint64_t*)v15, /*?*/ v19) /* arguments inferred */;
    uint64_t v20 = v1 - 0x18;
    *(uint128_t*)v20 = unknown_xmm15_77efd4;
    struct s_77ef40_1 *v21 = (struct s_77ef40_1 *)*(uint64_t*)v16;
    if (v21->field_0 == 0 || v21->field_0 == (uint64_t)&g_b51803) {
        *(uint128_t*)v20 = unknown_xmm15_77efd4;
    } else {
        uint64_t v22 = v21->field_8;
        *(uint64_t*)v20 = v21->field_0;
        *(uint64_t*)(v1 - 0x10) = v22;
    }
    uint64_t v23 = *(uint64_t*)(v1 - 0x10);
    uint64_t v24 = *(uint64_t*)v20;
    if (v24 != (uint64_t)&g_7bcd20) v23 = 0;
    if (v24 == (uint64_t)&g_7bcd20 && v23 != 0) tx2_internal_cluster___Node__Close(v23) /* arguments inferred */;
    return runtime_closechan(*(uint64_t*)v17) /* arguments inferred */;
}
