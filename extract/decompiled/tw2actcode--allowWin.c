// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_allowWin(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rbx;
    uint64_t v5 = rdi;
    uint64_t v6 = rax;
    uint64_t v7 = rcx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v6;
        *(uint64_t*)(v1 + 0x10) = v4;
        *(uint64_t*)(v1 + 0x18) = v7;
        *(uint64_t*)(v1 + 0x20) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v6 = *(uint64_t*)(unknown_rsp_8be3af + 8);
        v4 = *(uint64_t*)(unknown_rsp_8be3af + 0x10);
        v7 = *(uint64_t*)(unknown_rsp_8be3af + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_8be3af + 0x20);
        v1 = unknown_rsp_8be3af;
        v2 = unknown_r14_8be3af;
        v3 = unknown_rbp_8be3af;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 0x10) = v4;
    uint64_t v8 = v1 + 0x20;
    *(uint64_t*)v8 = v5;
    uint64_t v9 = runtime_mapaccess1_faststr(&g_8f98c0, v6, v4, v7, v4, v7) /* arguments inferred */;
    if (*(uint64_t*)v9 == 0) return 1;
    uint64_t v10 = v1 - 0x10;
    *(uint64_t*)v10 = *(uint64_t*)v9;
    uint64_t v11 = time_Now(v9) /* arguments inferred */;
    uint64_t v12 = time_Time_After(v11) /* arguments inferred */;
    if ((uint8_t)v12 != 0) return 1;
    return (v12 & 0xffffffffffffff00) | ((int64_t)*(uint64_t*)(*(uint64_t*)v10) < (int64_t)*(uint64_t*)v8);
}
