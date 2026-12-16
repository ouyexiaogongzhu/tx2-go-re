// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main_matchKw(uint64_t rax, uint64_t rbx, uint64_t rcx, uint64_t rdi) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rcx;
    uint64_t v6 = rdi;
    uint64_t v7 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 0xb8) = v4;
        *(uint64_t*)(v1 + 0xc0) = v7;
        *(uint64_t*)(v1 + 0xc8) = v5;
        *(uint64_t*)(v1 + 0xd0) = v6;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_62c090 + 0xb8);
        v7 = *(uint64_t*)(unknown_rsp_62c090 + 0xc0);
        v5 = *(uint64_t*)(unknown_rsp_62c090 + 0xc8);
        v6 = *(uint64_t*)(unknown_rsp_62c090 + 0xd0);
        v1 = unknown_rsp_62c090;
        v2 = unknown_r14_62c090;
        v3 = unknown_rbp_62c090;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v8 = v1 + 0xb8;
    *(uint64_t*)v8 = v4;
    uint64_t v9 = v1 + 0xc8;
    *(uint64_t*)v9 = v5;
    if (v6 == 0) return 1;
    uint64_t v10 = v1 + 0xc0;
    *(uint64_t*)v10 = v7;
    *(uint64_t*)v9 = v5;
    *(uint64_t*)(v1 + 0xd0) = v6;
    *(uint64_t*)v8 = v4;
    uint64_t v11 = strings_ToLower(*(uint64_t*)(v1 + 0x10), *(uint64_t*)(v1 + 0x18), v5, v6) /* arguments inferred */;
    if ((int64_t)strings_Index(v11) /* arguments inferred */ >= 0) return 1;
    uint64_t v12 = v1 - 0x18;
    *(uint128_t*)v12 = unknown_xmm15_62bff5;
    uint64_t v13 = runtime_convT64(*(uint64_t*)(v1 + 8)) /* arguments inferred */;
    *(uint64_t*)v12 = (uint64_t)&g_64d180;
    *(uint64_t*)(v1 - 0x10) = v13;
    int64_t v15;
    uint64_t v14 = fmt_Sprint(v12, 1, 1, &rbx=v15) /* arguments inferred */;
    if (v15 >= (int64_t)*(uint64_t*)v10) {
        return runtime_memequal(v14, *(uint64_t*)v8, *(uint64_t*)v10) /* arguments inferred */;
    }
    return 0;
}
