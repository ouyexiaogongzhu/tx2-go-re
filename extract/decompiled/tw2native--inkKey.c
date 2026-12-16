// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_inkKey(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi, uint64_t rsi, uint64_t r8, uint64_t r9) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rax;
    uint64_t v6 = r8;
    uint64_t v7 = r9;
    uint64_t v8 = rdi;
    uint64_t v9 = rsi;
    uint64_t v10 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v5;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v10;
        *(uint64_t*)(v1 + 0x20) = v8;
        *(uint64_t*)(v1 + 0x28) = v9;
        *(uint8_t*)(v1 + 0x30) = v6;
        *(uint8_t*)(v1 + 0x31) = v7;
        runtime_morestack_noctxt(/* unknown arguments */);
        v5 = *(uint64_t*)(unknown_rsp_79faea + 8);
        v4 = *(uint64_t*)(unknown_rsp_79faea + 0x10);
        v10 = *(uint64_t*)(unknown_rsp_79faea + 0x18);
        v8 = *(uint64_t*)(unknown_rsp_79faea + 0x20);
        v9 = *(uint64_t*)(unknown_rsp_79faea + 0x28);
        v6 = *(uint8_t*)(unknown_rsp_79faea + 0x30);
        v7 = *(uint8_t*)(unknown_rsp_79faea + 0x31);
        v1 = unknown_rsp_79faea;
        v2 = unknown_r14_79faea;
        v3 = unknown_rbp_79faea;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v11 = v1 + 0x10;
    *(uint64_t*)v11 = v4;
    uint64_t v12 = v1 + 8;
    *(uint64_t*)v12 = v5;
    uint64_t v13 = v1 + 0x30;
    *(uint8_t*)v13 = v6;
    uint64_t v14 = v1 + 0x31;
    *(uint8_t*)v14 = v7;
    uint64_t v15 = v1 + 0x20;
    *(uint64_t*)v15 = v8;
    uint64_t v16 = v1 + 0x28;
    *(uint64_t*)v16 = v9;
    uint64_t v17 = strconv_FormatInt(v10, 0xa, v10, v8, v9, v6, v7) /* arguments inferred */;
    *(uint64_t*)(v1 - 0x60) = *(uint64_t*)v15;
    *(uint64_t*)(v1 - 0x58) = *(uint64_t*)v16;
    uint64_t v18 = runtime_concatstring5(0, *(uint64_t*)v12, *(uint64_t*)v11, &g_7fab89, 1, v17) /* arguments inferred */;
    if (*(uint8_t*)v13 != 0) v18 = runtime_concatstring2(0, v18) /* arguments inferred */;
    if (*(uint8_t*)v14 == 0) return v18;
    return runtime_concatstring2(0, v18) /* arguments inferred */;
}
