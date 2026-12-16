// assumes: go_internal_amd64 at 5 calls with inferred arguments
uint64_t main_main_func3(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rdx;
    uint8_t v5 = rax;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint8_t*)(v1 + 0x58) = v5;
        runtime_morestack(/* unknown arguments */);
        v5 = *(uint8_t*)(unknown_rsp_aef3b6 + 0x58);
        v1 = unknown_rsp_aef3b6;
        v2 = unknown_r14_aef3b6;
        v3 = unknown_rbp_aef3b6;
        v4 = unknown_rdx_aef3b6;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v6 = *(uint64_t*)(v4 + 8);
    if (*(uint8_t*)(v1 + 0xc) != 2) return;
    uint64_t v7 = v1 - 0x10;
    *(uint64_t*)v7 = v6;
    if (v5 == 0) {
        uint64_t v8 = runtime_concatstring2(0, *(uint64_t*)(v1 + 0x10), *(uint64_t*)(v1 + 0x18), &g_bb5b11, 7) /* arguments inferred */;
        return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v8) /* arguments inferred */;
    }
    uint64_t v9 = runtime_concatstring2(0, *(uint64_t*)(v1 + 0x10), *(uint64_t*)(v1 + 0x18), &g_bb5b0a, 7) /* arguments inferred */;
    return ((uint64_t (*)())*(uint64_t*)(*(uint64_t*)v7))(v9) /* arguments inferred */;
}
