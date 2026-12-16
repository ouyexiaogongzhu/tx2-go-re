// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_mustUTF16(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_7a9be0 + 8);
        v5 = *(uint64_t*)(unknown_rsp_7a9be0 + 0x10);
        v1 = unknown_rsp_7a9be0;
        v2 = unknown_r14_7a9be0;
        v3 = unknown_rbp_7a9be0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v8;
    uint64_t v7;
    uint64_t v6 = syscall_UTF16FromString(v4, v5, &rbx=v8, &rdi=v7) /* arguments inferred */;
    if (v7 != 0) {
        v6 = 0;
    } else {
        if (v8 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        v7 = 0;
    }
    if (v7 == 0) return v6;
    uint64_t v10;
    uint64_t v9;
    v6 = syscall_UTF16FromString(&g_7fab77, 1, &rbx=v10, &rdi=v9) /* arguments inferred */;
    if (v9 == 0) {
        if (v10 == 0) {
            runtime_panicIndex(0) /* arguments inferred */;
            __no_fallthrough(); /* inferred after call */
        }
        return v6;
    }
    return 0;
}
