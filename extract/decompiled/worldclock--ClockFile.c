// assumes: go_internal_amd64 at 4 calls with inferred arguments
uint64_t tx2_internal_worldclock_ClockFile() {
    extern uint64_t g_197f5e0, g_197f5e8;
    uint64_t v1 = rsp;
    uint64_t v2 = r14;
    uint64_t v3 = rbp;
    while (v1 <= *(uint64_t*)(v2 + 0x10)) {
        runtime_morestack_noctxt(/* unknown arguments */);
        v1 = unknown_rsp_820bd2;
        v2 = unknown_r14_820bd2;
        v3 = unknown_rbp_820bd2;
    }
    *(uint64_t*)(v1 - 8) = v3;
    uint64_t v5;
    uint64_t v4 = os_Getenv(&g_ce6545, 0x14, &rbx=v5) /* arguments inferred */;
    uint64_t v7;
    uint64_t v6 = strings_TrimSpace(v4, /*?*/ v5, &rbx=v7) /* arguments inferred */;
    if (v7 != 0) return v6;
    uint64_t v8 = v1 - 0x28;
    *(uint128_t*)v8 = unknown_xmm15_820b69;
    uint64_t v9 = v1 - 0x18;
    *(uint128_t*)v9 = unknown_xmm15_820b69;
    uint64_t v10 = g_197f5e8;
    *(uint64_t*)v8 = g_197f5e0;
    *(uint64_t*)(v1 - 0x20) = v10;
    *(uint64_t*)v9 = (uint64_t)&g_cddb00;
    *(uint64_t*)(v1 - 0x10) = 0xf;
    return path_filepath_Join(v8, 2, 2) /* arguments inferred */;
}
