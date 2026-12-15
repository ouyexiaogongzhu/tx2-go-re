// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t tx2_internal_server___Server__startDiagTimer_func1() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_9d4147;
        v2 = unknown_r14_9d4147;
        v3 = unknown_rbp_9d4147;
        v4 = unknown_rdx_9d4147;
    }
    *(uint64_t*)(v1 - 8) = v3;
    return tx2_internal_server___Server__diagTick(*(uint64_t*)(v4 + 8)) /* arguments inferred */;
}
