// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_probeTCP(uint64_t rax, uint64_t rbx, uint64_t rcx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v6;
        *(uint64_t*)(v1 + 0x18) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_51dca0 + 8);
        v6 = *(uint64_t*)(unknown_rsp_51dca0 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_51dca0 + 0x18);
        v1 = unknown_rsp_51dca0;
        v2 = unknown_r14_51dca0;
        v3 = unknown_rbp_51dca0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v7 = v1 - 0x18;
    *(uint64_t*)v7 = v5;
    uint64_t v9;
    uint64_t v8 = strings_TrimSpace(v4, v6, v5, &rbx=v9) /* arguments inferred */;
    if (v9 == 0) return 0;
    uint64_t v10 = v1 - 0x20;
    *(uint64_t*)v10 = v9;
    uint64_t v11 = v1 - 0x10;
    *(uint64_t*)v11 = v8;
    if ((int64_t)strings_Index(v8) /* arguments inferred */ < 0) return 0;
    uint64_t v13;
    uint64_t v12 = net_DialTimeout(&g_5631df, 3, *(uint64_t*)v11, *(uint64_t*)v10, *(uint64_t*)v7, &rcx=v13) /* arguments inferred */;
    if (v13 != 0) return 0;
    ((uint64_t (*)())*(uint64_t*)(v12 + 0x18))(/* unknown arguments */);
    return 1;
}
