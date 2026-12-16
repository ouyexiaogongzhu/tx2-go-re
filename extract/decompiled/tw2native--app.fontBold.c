// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main___app__fontBold(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_778d4f + 8);
        v5 = *(uint64_t*)(unknown_rsp_778d4f + 0x10);
        v1 = unknown_rsp_778d4f;
        v2 = unknown_r14_778d4f;
        v3 = unknown_rbp_778d4f;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = v1 + 8;
    *(uint64_t*)v6 = v4;
    uint64_t v7 = v1 + 0x10;
    *(uint64_t*)v7 = v5;
    uint64_t v8 = 0 - v5;
    uint64_t v9 = v1 - 0x18;
    *(uint64_t*)v9 = v8;
    uint8_t v11;
    uint64_t v10 = runtime_mapaccess2_fast64(&g_7ccf40, *(uint64_t*)(v4 + 0x48), v8, &rbx=v11) /* arguments inferred */;
    if (v11 != 0) return *(uint64_t*)v10;
    uint64_t v12 = main_createFont(*(uint64_t*)v7, 1, &g_8016f6, 0xf) /* arguments inferred */;
    uint64_t v13 = v1 - 0x10;
    *(uint64_t*)v13 = v12;
    uint64_t v14 = runtime_mapassign_fast64(&g_7ccf40, *(uint64_t*)(*(uint64_t*)v6 + 0x48), *(uint64_t*)v9) /* arguments inferred */;
    uint64_t v15 = *(uint64_t*)v13;
    *(uint64_t*)v14 = v15;
    return v15;
}
