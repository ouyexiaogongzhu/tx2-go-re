// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main___adminAPI__passWithPassword(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9, uint64_t r10) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rsi;
    uint64_t v5 = r10;
    uint64_t v6 = r9;
    uint64_t v7 = rdi;
    uint64_t v8 = rcx;
    uint64_t v9 = rbx;
    uint64_t v10 = rax;
    uint64_t v11 = r8;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 0x18) = v10;
        *(uint64_t*)(v1 + 0x20) = v9;
        *(uint64_t*)(v1 + 0x28) = v8;
        *(uint64_t*)(v1 + 0x30) = v7;
        *(uint64_t*)(v1 + 0x38) = v4;
        *(uint64_t*)(v1 + 0x40) = v11;
        *(uint64_t*)(v1 + 0x48) = v6;
        *(uint64_t*)(v1 + 0x50) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v10 = *(uint64_t*)(unknown_rsp_8bd963 + 0x18);
        v9 = *(uint64_t*)(unknown_rsp_8bd963 + 0x20);
        v8 = *(uint64_t*)(unknown_rsp_8bd963 + 0x28);
        v7 = *(uint64_t*)(unknown_rsp_8bd963 + 0x30);
        v4 = *(uint64_t*)(unknown_rsp_8bd963 + 0x38);
        v11 = *(uint64_t*)(unknown_rsp_8bd963 + 0x40);
        v6 = *(uint64_t*)(unknown_rsp_8bd963 + 0x48);
        v5 = *(uint64_t*)(unknown_rsp_8bd963 + 0x50);
        v1 = unknown_rsp_8bd963;
        v2 = unknown_r14_8bd963;
        v3 = unknown_rbp_8bd963;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x38) = v4;
    uint64_t v12 = v1 + 0x50;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x48;
    *(uint64_t*)v13 = v6;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = v7;
    uint64_t v15 = v1 + 0x28;
    *(uint64_t*)v15 = v8;
    uint64_t v16 = v1 + 0x20;
    *(uint64_t*)v16 = v9;
    uint64_t v17 = v1 - 0x18;
    *(uint64_t*)v17 = v10;
    uint64_t v18 = v1 + 8;
    *(uint64_t*)(v1 - 0x68) = *(uint64_t*)v18;
    uint64_t v19 = v1 + 0x10;
    *(uint64_t*)(v1 - 0x60) = *(uint64_t*)v19;
    if ((uint8_t)main___adminAPI__passPassword(v10, v9, v8, v7, v4, v11, v6, v5, *(uint64_t*)v19) /* arguments inferred */ == 0) return 0;
    return main___adminAPI__passWrite(*(uint64_t*)v17, *(uint64_t*)v16, *(uint64_t*)v15, *(uint64_t*)v14, *(uint64_t*)v13, *(uint64_t*)v12, *(uint64_t*)v18, *(uint64_t*)v19) /* arguments inferred */;
}
