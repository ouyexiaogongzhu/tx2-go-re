// assumes: go_internal_amd64 at 3 calls with inferred arguments
uint64_t main_mTakeBusy(uint64_t rax, uint64_t rbx) {
    extern uint32_t g_bf6488;
    extern uint64_t g_bf6618;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint64_t v4 = rax;
    uint64_t v5 = rbx;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint64_t*)(v1 + 8) = v4;
        *(uint64_t*)(v1 + 0x10) = v5;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint64_t*)(unknown_rsp_62f6a0 + 8);
        v5 = *(uint64_t*)(unknown_rsp_62f6a0 + 0x10);
        v1 = unknown_rsp_62f6a0;
        v2 = unknown_r14_62f6a0;
        v3 = unknown_rbp_62f6a0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    *(uint64_t*)(v1 + 8) = v4;
    uint32_t v6 = g_bf6488;
    g_bf6488 = v6 == 0 ? 1 : v6;
    if (v6 != 0) {
        if (g_bf6618 != 0) main_setText(g_bf6618, &g_6a38eb, 0x24) /* arguments inferred */;
        return 0;
    }
    if (g_bf6618 != 0) main_setText(g_bf6618, v4, v5) /* arguments inferred */;
    return 1;
}
