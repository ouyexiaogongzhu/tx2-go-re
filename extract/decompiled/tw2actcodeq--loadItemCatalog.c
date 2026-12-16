// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main_loadItemCatalog(uint64_t rax) {
    extern uint32_t g_bf68e8, g_bf68d8;
    extern uint64_t g_b9f198;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_62b414 + 8);
        v1 = unknown_rsp_62b414;
        v2 = unknown_r14_62b414;
        v3 = unknown_rbp_62b414;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint32_t v6 = g_bf68e8;
    if (v6 == 0) sync___Once__doSlow(&g_bf68e8, &g_6c72d0, v6) /* arguments inferred */;
    uint32_t v7 = g_bf68d8;
    if (v7 == 0) sync___Once__doSlow(&g_bf68d8, &g_6c72c0, v7) /* arguments inferred */;
    uint32_t v8 = g_bf68d8;
    if (v8 == 0) sync___Once__doSlow(&g_bf68d8, &g_6c72c0, v8) /* arguments inferred */;
    uint64_t *v9 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    *v9 = *(uint64_t*)v5;
    v9[1] = 0x800f;
    *(uint128_t*)(v9 + 2 /* 0x10 bytes */) = unknown_xmm15_62b3cc;
    return syscall___LazyProc__Call(g_b9f198, v9, 4, 4) /* arguments inferred */;
}
