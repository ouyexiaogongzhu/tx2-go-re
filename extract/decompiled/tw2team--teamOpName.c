// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main_teamOpName(uint64_t rax) {
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    uint8_t v4 = rax;
    uint128_t v5 = xmm15;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        *(uint8_t*)(v1 + 8) = v4;
        runtime_morestack_noctxt(/* unknown arguments */);
        v4 = *(uint8_t*)(unknown_rsp_50b712 + 8);
        v1 = unknown_rsp_50b712;
        v2 = unknown_r14_50b712;
        v3 = unknown_rbp_50b712;
        v5 = unknown_xmm15_50b712;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint8_t v6 = v4;
    if (v6 <= 5) {
        if (v6 > 2) {
            if (v6 == 3) return (uint64_t)&g_53d5f2;
            if (v6 != 4) return (uint64_t)&g_53ef3e;
            return (uint64_t)&g_53d5fe;
        }
        if (v6 == 0) return (uint64_t)&g_53d5f8;
        if (v6 != 1) return (uint64_t)&g_53d622;
        return (uint64_t)&g_53d5ec;
    }
    if (v6 <= 8) {
        if (v6 == 6) return (uint64_t)&g_53d61c;
        if (v6 != 7) return (uint64_t)&g_53d616;
        return (uint64_t)&g_53d60a;
    }
    if (v6 == 9) return (uint64_t)&g_53d610;
    if (v6 == 0xa) return (uint64_t)&g_53e04c;
    if (v6 == 0xb) return (uint64_t)&g_53e043;
    uint64_t v7 = v1 - 0x18;
    *(uint128_t*)v7 = v5;
    *(uint64_t*)v7 = (uint64_t)&g_519b40;
    *(uint64_t*)(v1 - 0x10) = (uint64_t)v6 * 8 + 0x622f80;
    return fmt_Sprintf(&g_53e3fe, 0xa, v7, 1, 1, 0x622f80) /* arguments inferred */;
}
