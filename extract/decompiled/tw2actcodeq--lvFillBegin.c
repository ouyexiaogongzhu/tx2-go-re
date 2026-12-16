// assumes: go_internal_amd64 at 5 calls with inferred arguments; the return value is not shown: every call in the image (2 sites) overwrites the result registers before reading them
void main_lvFillBegin(uint64_t rax) {
    extern uint64_t g_b9f1b0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_630243 + 8);
        v1 = unknown_rsp_630243;
        v2 = unknown_r14_630243;
        v3 = unknown_rbp_630243;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5 = v1 + 8;
    *(uint64_t*)v5 = v4;
    uint64_t *v6 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    *v6 = *(uint64_t*)v5;
    v6[1] = 0xb;
    *(uint128_t*)(v6 + 2 /* 0x10 bytes */) = unknown_xmm15_6301c4;
    syscall___LazyProc__Call(g_b9f1b0, v6, 4, 4) /* arguments inferred */;
    uint64_t *v7 = (uint64_t *)runtime_newobject(&g_64faa0) /* arguments inferred */;
    *v7 = *(uint64_t*)v5;
    v7[1] = 0x1009;
    *(uint128_t*)(v7 + 2 /* 0x10 bytes */) = unknown_xmm15_630200;
    syscall___LazyProc__Call(g_b9f1b0, v7, 4, 4) /* arguments inferred */;
}
