// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t tx2_internal_server___Server__gmNpcModelsHandler_fm(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rdx;
    uint64_t v7 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v7;
        runtime_morestack(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_b647d5 + 8);
        v5 = *(uint64_t*)(unknown_rsp_b647d5 + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_b647d5 + 0x18);
        v1 = unknown_rsp_b647d5;
        v2 = unknown_r14_b647d5;
        v3 = unknown_rbp_b647d5;
        v6 = unknown_rdx_b647d5;
    }
    uint64_t v8 = v1 - 0x28;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t *v9 = *(uint64_t **)(v2 + 0x20);
    if (v9 != 0 && *v9 == v1 + 8) *v9 = v8;
    *(uint64_t*)(v1 + 8) = v4;
    *(uint64_t*)(v1 + 0x10) = v5;
    return tx2_internal_server___Server__gmNpcModelsHandler(*(uint64_t*)(v6 + 8), v4, v5, v7) /* arguments inferred */;
}
