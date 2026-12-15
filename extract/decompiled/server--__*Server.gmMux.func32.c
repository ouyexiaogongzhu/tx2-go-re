// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmMux_func32(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint128_t v7 = xmm15;
    uint64_t v8 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v8;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_a03da4 + 8);
        v5 = *(uint64_t*)(unknown_rsp_a03da4 + 0x10);
        v8 = *(uint64_t*)(unknown_rsp_a03da4 + 0x18);
        v1 = unknown_rsp_a03da4;
        v2 = unknown_r14_a03da4;
        v3 = unknown_rbp_a03da4;
        v6 = unknown_rdx_a03da4;
        v7 = unknown_xmm15_a03da4;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    *(uint64_t*)(v1 + 0x10) = v5;
    uint64_t v9 = *(uint64_t*)(v6 + 0x20);
    uint64_t v10 = v1 - 0x28;
    uint64_t v11 = *(uint64_t*)(v6 + 0x10);
    uint64_t v12 = *(uint64_t*)(v6 + 0x18);
    uint64_t v13 = *(uint64_t*)(v6 + 8);
    *(uint128_t*)v10 = v7;
    uint64_t v14 = v1 - 0x18;
    *(uint128_t*)v14 = v7;
    *(uint64_t*)v10 = (uint64_t)tx2_internal_server___Server__gmMux_func32_1 /* 0xa03dc0 */;
    *(uint64_t*)(v1 - 0x20) = v9;
    *(uint64_t*)v14 = v4;
    *(uint64_t*)(v1 - 0x10) = v5;
    return tx2_internal_server___Server__gmKickHandler(v13, v4, v5, v8, v11, v12, v10, v9, (uint64_t)tx2_internal_server___Server__gmMux_func32_1 /* 0xa03dc0 */) /* arguments inferred */;
}
