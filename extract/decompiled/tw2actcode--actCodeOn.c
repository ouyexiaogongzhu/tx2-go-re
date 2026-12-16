// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t main_actCodeOn() {
    extern uint8_t g_de82fe;
    extern uint64_t g_d8ff60;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_8bfbb5;
        v2 = unknown_r14_8bfbb5;
        v3 = unknown_rbp_8bfbb5;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5;
    uint64_t v4 = tx2_internal_config_LoadAccountXML(/* unknown arguments */&rbx=v5);
    bool v6 = v4 == 0;
    if (!v6) {
        uint64_t v7 = v1 - 0x18;
        *(uint128_t*)v7 = unknown_xmm15_8bfb38;
        if (!v6) v4 = *(uint64_t*)(v4 + 8);
        *(uint64_t*)v7 = v4;
        *(uint64_t*)(v1 - 0x10) = v5;
        fmt_Fprintf(&g_a7e520, g_d8ff60, &g_96db04, 0x39, v7, 1, 1) /* arguments inferred */;
        return 0;
    }
    if ((uint8_t)tx2_internal_config_actCodeForceOff(v4) /* arguments inferred */ == 0) return (uint64_t)(uint32_t)((uint64_t)g_de82fe);
    return 0;
}
