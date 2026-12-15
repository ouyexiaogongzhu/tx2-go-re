// assumes: go_internal_amd64 at 2 calls with inferred arguments
void tx2_internal_server_terrainInit() {
    extern uint32_t g_19d7b38;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_b4f760;
        v2 = unknown_r14_b4f760;
        v3 = unknown_rbp_b4f760;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint32_t v4 = g_19d7b38;
    if (v4 == 0) sync___Once__doSlow(&g_19d7b38, &g_dc0e80, v4) /* arguments inferred */;
}
