// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t main_gmHost() {
    extern uint64_t g_da9460, g_da9468;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_8b4ae3;
        v2 = unknown_r14_8b4ae3;
        v3 = unknown_rbp_8b4ae3;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5;
    uint64_t v4 = strings_TrimSpace(g_da9460, g_da9468, &rbx=v5) /* arguments inferred */;
    if (v5 == 0) return (uint64_t)&g_94f06b;
    if (v5 == 7 && *(uint32_t*)v4 == 0x2e302e30 && *(uint16_t*)(v4 + 4) == 0x2e30 && *(uint8_t*)(v4 + 6) == 0x30) return (uint64_t)&g_94f06b;
    if (v5 == 2 && *(uint16_t*)v4 == 0x3a3a) return (uint64_t)&g_94f06b;
    if (v5 != 4 || *(uint32_t*)v4 != 0x5d3a3a5b) return v4;
    return (uint64_t)&g_94f06b;
}
