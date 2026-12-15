struct s_a14820_1 {
    uint8_t pad_0[0x48];
    uint64_t field_48;
    uint64_t field_50;
    uint8_t pad_58[0x78];
    uint64_t field_d0;
};
// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmKickHandler_func1(struct s_a14820_1 *rax) {
    uint8_t v11;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    struct s_a14820_1 *v5 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v5;
        runtime_morestack(/* unknown arguments */);
        v5 = (struct s_a14820_1 *)*(uint64_t*)(unknown_rsp_a148a6 + 8);
        v1 = unknown_rsp_a148a6;
        v2 = unknown_r14_a148a6;
        v3 = unknown_rbp_a148a6;
        v4 = unknown_rdx_a148a6;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = *(uint64_t*)(v4 + 0x18);
    uint64_t v7 = *(uint64_t*)(v4 + 0x10);
    uint64_t v8 = *(uint64_t*)(*(uint64_t*)(v4 + 8) + 0x10);
    if ((int64_t)v8 > 0 && v5->field_d0 != v8) return 0;
    if (v6 == 0) return 1;
    uint64_t v9 = v5->field_50;
    uint64_t v10 = v5->field_48;
    if (v9 == v6) {
        v11 = runtime_memequal(v10, v7, v9) /* arguments inferred */ ^ 1;
    } else {
        v11 = 1;
    }
    if (v11 == 0) return 1;
    return 0;
}
