// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t tx2_internal_server___Server__diagSessionsCount_func1() {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack(/* unknown arguments */);
        v1 = unknown_rsp_9d5230;
        v2 = unknown_r14_9d5230;
        v3 = unknown_rbp_9d5230;
        v4 = unknown_rdx_9d5230;
    }
    uint64_t v5 = v1 - 0x10;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t *v6 = *(uint64_t **)(v2 + 0x20);
    if (v6 != 0 && *v6 == v1 + 8) *v6 = v5;
    return tx2_internal_server___tracedMutex__Unlock(*(uint64_t*)(v4 + 8)) /* arguments inferred */;
}
