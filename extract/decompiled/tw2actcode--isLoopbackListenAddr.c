// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main_isLoopbackListenAddr(uint64_t rax, uint64_t rbx) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_8c1e01 + 8);
        v5 = *(uint64_t*)(unknown_rsp_8c1e01 + 0x10);
        v1 = unknown_rsp_8c1e01;
        v2 = unknown_r14_8c1e01;
        v3 = unknown_rbp_8c1e01;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint64_t v7;
    uint64_t v6 = strings_TrimSpace(v4, v5, &rbx=v7) /* arguments inferred */;
    uint64_t v10;
    uint64_t v9;
    uint8_t *v8 = (uint8_t *)net_SplitHostPort(v6, /*?*/ v7, &rbx=v10, &rsi=v9) /* arguments inferred */;
    if (v9 != 0) return 0;
    if (v10 == 3) {
        if (*(uint16_t*)v8 != 0x3a3a) return 0;
        if (v8[2] == 0x31) return 1;
        return 0;
    }
    if (v10 == 5) {
        if (*(uint32_t*)v8 != 0x313a3a5b) return 0;
        if (v8[4] == 0x5d) return 1;
        return 0;
    }
    if (v10 != 9) return 0;
    if (*(uint64_t*)v8 == 0x2e302e302e373231 && v8[8] == 0x31) return 1;
    if (*(uint64_t*)v8 != 0x736f686c61636f6c || v8[8] != 0x74) return 0;
    return 1;
}
