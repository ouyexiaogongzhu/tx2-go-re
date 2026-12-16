// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main___statusRecorder__Write(uint64_t *rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t *v5 = rax;
    uint64_t v6 = rcx;
    uint64_t v7 = rdi;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = (uint64_t)v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t **)(unknown_rsp_8c7e15 + 8);
        v4 = *(uint64_t*)(unknown_rsp_8c7e15 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_8c7e15 + 0x18);
        v7 = *(uint64_t*)(unknown_rsp_8c7e15 + 0x20);
        v1 = unknown_rsp_8c7e15;
        v2 = unknown_r14_8c7e15;
        v3 = unknown_rbp_8c7e15;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t *v8 = v5 + 2 /* 0x10 bytes */;
    if (*v8 == 0) *v8 = 0xc8;
    return ((uint64_t (*)())*(uint64_t*)(*v5 + 0x20))(v5[1], v4, v6, v7) /* arguments inferred */;
}
