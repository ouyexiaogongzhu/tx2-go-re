struct s_79abc0_1 {
    uint64_t field_0;
    uint64_t field_8;
};
// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main_evF(uint64_t rax, uint64_t rbx, uint64_t rcx) {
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
        v6 = *(uint64_t*)(unknown_rsp_79ac2d + 8);
        v4 = *(uint64_t*)(unknown_rsp_79ac2d + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_79ac2d + 0x18);
        v1 = unknown_rsp_79ac2d;
        v2 = unknown_r14_79ac2d;
        v3 = unknown_rbp_79ac2d;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint8_t v7;
    struct s_79abc0_1 *v8 = (struct s_79abc0_1 *)runtime_mapaccess2_faststr(&g_7d1840, v6, v4, v5, &rbx=v7) /* arguments inferred */;
    if (v7 == 0) return 0;
    return main_numOf(v8->field_0, v8->field_8) /* arguments inferred */;
}
