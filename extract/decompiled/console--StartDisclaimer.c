// assumes: go_internal_amd64 at 2 calls with inferred arguments
void tx2_internal_console_StartDisclaimer() {
    extern uint32_t g_19d7998;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_4e40e0;
        v2 = unknown_r14_4e40e0;
        v3 = unknown_rbp_4e40e0;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint32_t v4 = g_19d7998;
    if (v4 == 0) sync___Once__doSlow(&g_19d7998, &g_dc0b40, v4) /* arguments inferred */;
}
