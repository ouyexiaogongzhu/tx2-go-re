// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main_readPID(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rdi;
    uint64_t v7 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v7;
        *(uint64_t*)(v1 + 0x18) = v5;
        *(uint64_t*)(v1 + 0x20) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_523fb3 + 8);
        v7 = *(uint64_t*)(unknown_rsp_523fb3 + 0x10);
        v5 = *(uint64_t*)(unknown_rsp_523fb3 + 0x18);
        v6 = *(uint64_t*)(unknown_rsp_523fb3 + 0x20);
        v1 = unknown_rsp_523fb3;
        v2 = unknown_r14_523fb3;
        v3 = unknown_rbp_523fb3;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    *(uint64_t*)(v1 + 0x18) = v5;
    uint64_t v11;
    uint64_t v9;
    uint64_t v10;
    uint64_t v8 = main_pidFile(v4, v7, v5, v6, &rbx=v11, &rcx=v9, &rdi=v10) /* arguments inferred */;
    uint64_t v13;
    uint64_t v12 = os_ReadFile(v8, /*?*/ v11, /*?*/ v9, /*?*/ v10, &rdi=v13) /* arguments inferred */;
    if (v13 != 0) return 0;
    uint64_t v14 = runtime_slicebytetostring(0, v12) /* arguments inferred */;
    uint64_t v15 = strings_TrimSpace(v14) /* arguments inferred */;
    uint64_t v17;
    int64_t v16 = strconv_Atoi(v15, &rbx=v17) /* arguments inferred */;
    if (v17 != 0 || v16 <= 0) return 0;
    return v16;
}
