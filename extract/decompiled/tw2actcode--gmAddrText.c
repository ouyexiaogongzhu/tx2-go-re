// assumes: go_internal_amd64 at 6 calls with inferred arguments
uint64_t main_gmAddrText() {
    extern uint64_t g_de8998;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_8bfc80;
        v2 = unknown_r14_8bfc80;
        v3 = unknown_rbp_8bfc80;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v4;
    tx2_internal_config_LoadPorts(/* unknown arguments */&rbx=v4);
    if (v4 == 0) {
        uint64_t v5 = v1 - 0x18;
        *(uint128_t*)v5 = unknown_xmm15_8bfbd8;
        uint64_t v6 = runtime_convT64(g_de8998) /* arguments inferred */;
        *(uint64_t*)v5 = (uint64_t)&g_8e8a80;
        *(uint64_t*)(v1 - 0x10) = v6;
        return fmt_Sprintf(&g_9564d3, 0x13, v5, 1, 1) /* arguments inferred */;
    }
    uint64_t v7 = v1 - 0x18;
    *(uint128_t*)v7 = unknown_xmm15_8bfbd8;
    uint64_t v8 = runtime_convT64(g_de8998) /* arguments inferred */;
    *(uint64_t*)v7 = (uint64_t)&g_8e8a80;
    *(uint64_t*)(v1 - 0x10) = v8;
    return fmt_Sprintf(&g_96d69c, 0x38, v7, 1, 1) /* arguments inferred */;
}
