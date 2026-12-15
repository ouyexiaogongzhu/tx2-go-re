// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmKickLocked_fm(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rdx;
    uint64_t v6 = rcx;
    uint64_t v7 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v7;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        runtime_morestack(/* unknown arguments */);
        v7 = *(uint64_t*)(unknown_rsp_b648d0 + 8);
        v4 = *(uint64_t*)(unknown_rsp_b648d0 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_b648d0 + 0x18);
        v1 = unknown_rsp_b648d0;
        v2 = unknown_r14_b648d0;
        v3 = unknown_rbp_b648d0;
        v5 = unknown_rdx_b648d0;
    }
    uint64_t v8 = v1 - 0x28;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t *v9 = *(uint64_t **)(v2 + 0x20);
    if (v9 != 0 && *v9 == v1 + 8) *v9 = v8;
    *(uint64_t*)(v1 + 0x10) = v4;
    return tx2_internal_server___Server__gmKickLocked(*(uint64_t*)(v5 + 8), v7, v4, v6) /* arguments inferred */;
}
