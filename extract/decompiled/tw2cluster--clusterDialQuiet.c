// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main_clusterDialQuiet(uint64_t rax, uint64_t rbx) {
    uint64_t v6;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (true) {
        v6 = v1 - 8;
        if (v6 > *(uint64_t*)(v2 + 0x10)) break;
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_529b11 + 8);
        v5 = *(uint64_t*)(unknown_rsp_529b11 + 0x10);
        v1 = unknown_rsp_529b11;
        v2 = unknown_r14_529b11;
        v3 = unknown_rbp_529b11;
    }
    *(uint64_t*)v6 = v3;
    *(uint64_t*)(v1 + 8) = v4;
    *(uint128_t*)(v1 - 0x88) = *(uint128_t*)&g_59dcd8;
    *(uint128_t*)(v1 - 0x78) = *(uint128_t*)&g_59dce8;
    *(uint128_t*)(v1 - 0x68) = *(uint128_t*)&g_59dcf8;
    *(uint128_t*)(v1 - 0x58) = *(uint128_t*)&g_59dd08;
    return tx2_internal_cluster_Dial(0, 0, v4, v5, 0, &g_5725a0, 0, 0) /* arguments inferred */;
}
