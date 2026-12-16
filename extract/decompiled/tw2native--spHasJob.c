// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main_spHasJob(uint64_t rax, uint64_t rbx) {
    uint64_t v6;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    int64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_795b60 + 8);
        v5 = *(uint64_t*)(unknown_rsp_795b60 + 0x10);
        v1 = unknown_rsp_795b60;
        v2 = unknown_r14_795b60;
        v3 = unknown_rbp_795b60;
    }
    *(uint64_t*)(v1 - 8) = v3;
    if (v4 <= 0 || v4 == 9) return 0;
    if (v4 != 8) {
        v6 = (v5 == 1) ? (uint64_t)&g_7fb5e1 : (uint64_t)&g_7fb5e5;
    } else if (v5 == 1) {
        v6 = (uint64_t)&g_7fb5e1;
    } else {
        v6 = (uint64_t)&g_7fb6e5;
    }
    uint64_t v7 = main_spLoadTag(v6, 4) /* arguments inferred */;
    return (v7 & 0xffffffffffffff00) | (v7 != 0);
}
