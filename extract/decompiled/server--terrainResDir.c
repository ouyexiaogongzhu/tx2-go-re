// assumes: go_internal_amd64 at 2 calls with inferred arguments
uint64_t tx2_internal_server_terrainResDir() {
    extern uint32_t g_19d7b48;
    extern uint64_t g_197f9f0;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_b505c9;
        v2 = unknown_r14_b505c9;
        v3 = unknown_rbp_b505c9;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint32_t v4 = g_19d7b48;
    if (v4 == 0) sync___Once__doSlow(&g_19d7b48, &g_dc0e88, v4) /* arguments inferred */;
    return g_197f9f0;
}
