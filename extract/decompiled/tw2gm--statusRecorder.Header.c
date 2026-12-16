// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main_statusRecorder_Header(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    uint64_t v6 = rcx;
    uint64_t v7 = rdi;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint8_t*)(v1 + 0x20) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c9d8e + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c9d8e + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8c9d8e + 0x18);
        v7 = *(uint8_t*)(unknown_rsp_8c9d8e + 0x20);
        v1 = unknown_rsp_8c9d8e;
        v2 = unknown_r14_8c9d8e;
        v3 = unknown_rbp_8c9d8e;
    }
    uint64_t v8 = v1 - 0x10;
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t *v9 = *(uint64_t **)(v2 + 0x20);
    if (v9 != 0 && *v9 == v1 + 8) *v9 = v8;
    *(uint64_t*)(v1 + 8) = v4;
    *(uint64_t*)(v1 + 0x10) = v5;
    uint64_t v10 = *(uint64_t*)(v4 + 0x18);
    return ((uint64_t (*)())v10)(v5, v5, v10, v7) /* arguments inferred */;
}
