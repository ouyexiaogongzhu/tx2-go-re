struct s_5287e0_1 {
    uint8_t pad_0[8];
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
};
// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main___svcState__running(struct s_5287e0_1 *rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    struct s_5287e0_1 *v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = (struct s_5287e0_1 *)*(uint64_t*)(unknown_rsp_52883a + 8);
        v1 = unknown_rsp_52883a;
        v2 = unknown_r14_52883a;
        v3 = unknown_rbp_52883a;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (v4->field_8 != 0 && v4->field_10 != 0) return 1;
    uint64_t v5 = v4->field_18;
    if (v5 == 0) return 0;
    return main_procAlive(v5) /* arguments inferred */;
}
