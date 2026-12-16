// assumes: go_internal_amd64 at 7 calls with inferred arguments
uint64_t main_loopbackListenAddr(uint64_t rax, uint64_t rbx) {
    extern uint64_t g_d399c8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c1f26 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c1f26 + 0x10);
        v1 = unknown_rsp_8c1f26;
        v2 = unknown_r14_8c1f26;
        v3 = unknown_rbp_8c1f26;
    }
    uint64_t v6 = v1 - 0x60;
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v8;
    uint64_t v7 = strings_TrimSpace(v4, v5, &rbx=v8) /* arguments inferred */;
    uint64_t v11;
    uint64_t v10;
    uint64_t v9;
    net_SplitHostPort(v7, /*?*/ v8, &rcx=v11, &rdi=v10, &rsi=v9) /* arguments inferred */;
    if (v9 != 0 || v10 == 0) v11 = strconv_FormatInt(g_d399c8, 0xa, &rbx=v10) /* arguments inferred */;
    uint64_t v12 = v1 - 0x18;
    *(uint64_t*)v12 = v10;
    uint64_t v13 = v1 - 0x10;
    *(uint64_t*)v13 = v11;
    *(uint64_t*)v6 = (uint64_t)&g_94c07a;
    *(uint64_t*)(v1 - 0x58) = 9;
    *(uint8_t*)(v1 - 0x50) = 0x3a;
    internal_bytealg_IndexByteString(/* unknown arguments */);
    if ((int64_t)*(uint64_t*)(v1 - 0x48) < 0) {
        return runtime_concatstring3(0, &g_94c07a, 9, &g_949093, 1, *(uint64_t*)v13, *(uint64_t*)v12) /* arguments inferred */;
    }
    return runtime_concatstring4(0, &g_a7c360, 1, &g_94c07a, 9, &g_949177, 2, *(uint64_t*)v13, *(uint64_t*)v12) /* arguments inferred */;
}
