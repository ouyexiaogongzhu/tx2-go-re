// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func32_1(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rcx;
    uint64_t v6 = rdx;
    uint64_t v7 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v5;
        runtime_morestack(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_a03e18 + 8);
        v4 = *(uint64_t*)(unknown_rsp_a03e18 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_a03e18 + 0x18);
        v1 = unknown_rsp_a03e18;
        v2 = unknown_r14_a03e18;
        v3 = unknown_rbp_a03e18;
        v6 = unknown_rdx_a03e18;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    *(uint64_t*)(v1 + 0x18) = v5;
    uint64_t v8 = *(uint64_t*)(v6 + 0x10);
    uint64_t v9 = *(uint64_t*)(v6 + 0x18);
    uint64_t v10 = *(uint64_t*)(*(uint64_t*)(v6 + 8));
    return ((uint64_t (*)())v10)(v8, v9, v7, v4, v5, v8, v9, v10) /* arguments inferred */;
}
