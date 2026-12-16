// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_pidFile(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rdi;
    uint64_t v6 = rcx;
    uint128_t v7 = xmm15;
    uint64_t v8 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v8;
        *(uint64_t*)(v1 + 0x18) = v6;
        *(uint64_t*)(v1 + 0x20) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_523d92 + 8);
        v8 = *(uint64_t*)(unknown_rsp_523d92 + 0x10);
        v6 = *(uint64_t*)(unknown_rsp_523d92 + 0x18);
        v5 = *(uint64_t*)(unknown_rsp_523d92 + 0x20);
        v1 = unknown_rsp_523d92;
        v2 = unknown_r14_523d92;
        v3 = unknown_rbp_523d92;
        v7 = unknown_xmm15_523d92;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v9 = v1 + 0x20;
    *(uint64_t*)v9 = v5;
    uint64_t v10 = v1 + 0x18;
    *(uint64_t*)v10 = v6;
    uint64_t v11 = v1 - 0x28;
    *(uint128_t*)v11 = v7;
    uint64_t v12 = v1 - 0x18;
    *(uint128_t*)v12 = v7;
    *(uint64_t*)v11 = v4;
    uint64_t v13 = v1 - 0x20;
    *(uint64_t*)v13 = v8;
    *(uint64_t*)v12 = (uint64_t)&g_55dbac;
    uint64_t v14 = v1 - 0x10;
    *(uint64_t*)v14 = 3;
    uint64_t v16;
    uint64_t v15 = path_filepath_Join(v11, 2, 2, v5, &rbx=v16) /* arguments inferred */;
    *(uint128_t*)v11 = unknown_xmm15_523d20;
    *(uint128_t*)v12 = unknown_xmm15_523d20;
    *(uint64_t*)v11 = v15;
    *(uint64_t*)v13 = v16;
    uint64_t v18;
    uint64_t v17 = runtime_concatstring2(0, *(uint64_t*)v10, *(uint64_t*)v9, &g_55dd38, 4, &rbx=v18) /* arguments inferred */;
    *(uint64_t*)v12 = v17;
    *(uint64_t*)v14 = v18;
    return path_filepath_Join(v11, 2, 2) /* arguments inferred */;
}
