struct s_87f980_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_main_func2(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_87fa26 + 8);
        v5 = *(uint64_t*)(unknown_rsp_87fa26 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_87fa26 + 0x18);
        v1 = unknown_rsp_87fa26;
        v2 = unknown_r14_87fa26;
        v3 = unknown_rbp_87fa26;
        v6 = unknown_rdx_87fa26;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v8 = v1 + 0x10;
    *(uint64_t*)v8 = v5;
    struct s_87f980_1 *v9 = (struct s_87f980_1 *)*(uint64_t*)(v6 + 8);
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = v9->field_0;
    uint64_t v11 = v9->field_8;
    uint64_t v12 = v1 - 0x20;
    *(uint64_t*)v12 = v11;
    uint64_t v13 = runtime_convI2I(&g_8b6660, v4, v11) /* arguments inferred */;
    uint64_t v14 = v1 - 0x18;
    *(uint64_t*)v14 = v13;
    uint64_t v15 = runtime_concatstring3(0, &g_903f6b, 0x15, *(uint64_t*)v10, *(uint64_t*)v12, &g_8f3c17, 2) /* arguments inferred */;
    return io_WriteString(*(uint64_t*)v14, *(uint64_t*)v8, v15) /* arguments inferred */;
}
