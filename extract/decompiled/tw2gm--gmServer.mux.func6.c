struct s_8c69c0_1 {
    uint8_t pad_0[0x60];
    uint64_t field_60;
    uint64_t field_68;
};
// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main___gmServer__mux_func6(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v8, v19;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    uint64_t v7 = rdx;
    while (true) {
        v8 = v1 - 8;
        if (v8 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c6a9a + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c6a9a + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8c6a9a + 0x18);
        v1 = unknown_rsp_8c6a9a;
        v2 = unknown_r14_8c6a9a;
        v3 = unknown_rbp_8c6a9a;
        v7 = unknown_rdx_8c6a9a;
    }
    *(uint64_t*)v8 = v3;
    uint64_t v9 = v1 + 8;
    *(uint64_t*)v9 = v4;
    uint64_t v10 = v1 + 0x10;
    *(uint64_t*)v10 = v5;
    struct s_8c69c0_1 *v11 = (struct s_8c69c0_1 *)*(uint64_t*)(v6 + 0x10);
    uint64_t v12 = *(uint64_t*)(v7 + 0x10);
    uint64_t v13 = *(uint64_t*)(v7 + 0x18);
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = *(uint64_t*)(v7 + 8);
    uint64_t v15 = v11->field_68;
    uint64_t v16 = v11->field_60;
    if (v15 != 0) {
        uint64_t v17 = v1 - 0x60;
        *(uint64_t*)v17 = v13;
        uint64_t v18 = v1 - 0x18;
        *(uint64_t*)v18 = v12;
        v19 = runtime_concatstring2(v1 - 0x38, &g_94c00f, 1, v16, v15, v11, v12) /* arguments inferred */;
        v13 = *(uint64_t*)v17;
        v12 = *(uint64_t*)v18;
    } else {
        v19 = 0;
    }
    uint64_t v20 = runtime_concatstring2(v1 - 0x58, v12, v13, v19) /* arguments inferred */;
    return main___gmServer__firstLive(*(uint64_t*)v14, *(uint64_t*)v9, *(uint64_t*)v10, v20) /* arguments inferred */;
}
